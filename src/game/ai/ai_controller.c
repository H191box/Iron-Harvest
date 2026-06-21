/*
 * Iron Harvest: Advance — AI Controller Implementation
 * Simple build-order AI: workers → barracks → soldiers → attack
 */

#include "ai_controller.h"
#include "unit.h"
#include "unit_types.h"
#include "building.h"
#include "building_types.h"
#include "resource.h"
#include "tilemap.h"
#include "pathfinding.h"

typedef struct {
    AIDifficulty difficulty;
    AIPhase phase;
    u16 timer;           /* frames between decisions */
    u16 decision_timer;  /* countdown to next decision */
    u8  worker_target;   /* next worker to assign */
    u8  attack_wave_size;/* units before attacking */
    bool has_barracks;
} AIState;

static AIState ai ALIGN4;
static u16 ai_rng ALIGN4 = 98765;

void ai_init(AIDifficulty diff) {
    ai.difficulty = diff;
    ai.phase = AI_PHASE_EARLY;
    ai.decision_timer = 60; /* 1 second before first decision */
    ai.worker_target = 0;
    ai.attack_wave_size = 5;
    ai.has_barracks = FALSE;

    switch (diff) {
        case AI_EASY:   ai.timer = 180; ai.attack_wave_size = 8; break;
        case AI_NORMAL: ai.timer = 120; ai.attack_wave_size = 6; break;
        case AI_HARD:   ai.timer = 60;  ai.attack_wave_size = 4; break;
    }
}

u16 ai_get_timer(void) {
    return ai.timer;
}

/* Find a free tile adjacent to a friendly building */
static bool ai_find_build_spot(u8 *out_x, u8 *out_y) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (!buildings[i].active || buildings[i].faction != FACTION_ENEMY) continue;

        Building *b = &buildings[i];
        /* Try all adjacent tiles */
        for (s8 dy = -2; dy <= 3; dy++) {
            for (s8 dx = -2; dx <= 3; dx++) {
                u8 tx = (u8)((s8)b->tile_x + dx);
                u8 ty = (u8)((s8)b->tile_y + dy);
                BuildingTypeID btype = ai.has_barracks ? BLDG_TURRET : BLDG_BARRACKS;
                btype = bldg_type_for_faction(btype, FACTION_ENEMY);
                if (building_is_place_valid(btype, tx, ty, FACTION_ENEMY)) {
                    *out_x = tx;
                    *out_y = ty;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

/* Find nearest resource deposit to a position */
static bool ai_find_nearest_resource(u8 from_x, u8 from_y, u8 *out_x, u8 *out_y) {
    s16 best_dist = 9999;
    bool found = FALSE;
    const u8 *map = tilemap_get_data();

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (map[y * MAP_WIDTH + x] != TILE_IRON_DEPOSIT) continue;
            s16 d = MANHATTAN(from_x, from_y, x, y);
            if (d < best_dist) {
                best_dist = d;
                *out_x = x;
                *out_y = y;
                found = TRUE;
            }
        }
    }
    return found;
}

void ai_update(void) {
    ai.decision_timer--;
    if (ai.decision_timer > 0) return;

    /* Reset timer based on difficulty */
    ai.decision_timer = ai.timer;

    u16 iron = resource_get(FACTION_ENEMY);
    u8 unit_count = unit_count_faction(FACTION_ENEMY);
    u8 worker_count = 0;
    u8 military_count = 0;

    /* Count units by type */
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
        if (units[i].type == UNIT_TYPE_WORKER) worker_count++;
        else military_count++;
    }

    /* Check if under attack */
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (!buildings[i].active || buildings[i].faction != FACTION_ENEMY) continue;
        s8 enemy = unit_find_nearest(-1, FACTION_PLAYER, 6);
        if (enemy >= 0) {
            ai.phase = AI_PHASE_DEFEND;
            break;
        }
    }

    switch (ai.phase) {
        case AI_PHASE_EARLY:
        {
            /* Build workers until we have 3 */
            Building *hq = building_get_hq(FACTION_ENEMY);
            if (hq && worker_count < 3) {
                if (iron >= 100) {
                    building_start_train((s8)(hq - buildings), 0);
                }
            }

            /* Send idle workers to harvest */
            for (int i = 0; i < MAX_UNITS; i++) {
                if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
                if (units[i].type != UNIT_TYPE_WORKER) continue;
                if (units[i].state == UNIT_IDLE && units[i].carry_amount == 0) {
                    u8 rx, ry;
                    if (ai_find_nearest_resource(units[i].tile_x, units[i].tile_y, &rx, &ry)) {
                        unit_command_harvest((s8)i, rx, ry);
                    }
                }
            }

            /* Transition to mid game when we have workers and enough resources */
            if (worker_count >= 2 && iron >= 250) {
                ai.phase = AI_PHASE_MID;
                ai.has_barracks = FALSE;
            }
            break;
        }

        case AI_PHASE_MID:
        {
            /* Build barracks if we don't have one */
            if (!ai.has_barracks) {
                u8 bx, by;
                if (iron >= 300 && ai_find_build_spot(&bx, &by)) {
                    BuildingTypeID btype = bldg_type_for_faction(BLDG_BARRACKS, FACTION_ENEMY);
                    building_create(btype, bx, by, FACTION_ENEMY);
                    ai.has_barracks = TRUE;
                    iron = resource_get(FACTION_ENEMY);
                }
            }

            /* Train military from barracks/academy */
            for (int i = 0; i < MAX_BUILDINGS; i++) {
                if (!buildings[i].active || buildings[i].faction != FACTION_ENEMY) continue;
                Building *b = &buildings[i];
                if (!b->is_complete) continue;
                const BuildingTypeDef *def = bldg_type_get(b->type);
                if (def->train_count == 0) continue;
                if (b->training != 0xFF) continue;

                /* Train first available military unit */
                for (u8 t = 0; t < def->train_count; t++) {
                    TrainOption *to = (TrainOption *)&def->trains[t];
                    const UnitTypeDef *udef = unit_type_get((UnitTypeID)to->unit_type);
                    if (to->unit_type == UNIT_TYPE_WORKER) continue;
                    if (iron >= udef->cost) {
                        building_start_train((s8)i, t);
                        iron = resource_get(FACTION_ENEMY);
                        break;
                    }
                }
            }

            /* Keep building workers if needed */
            if (worker_count < 2) {
                Building *hq = building_get_hq(FACTION_ENEMY);
                if (hq && iron >= 100) {
                    building_start_train((s8)(hq - buildings), 0);
                }
            }

            /* Send idle workers to harvest */
            for (int i = 0; i < MAX_UNITS; i++) {
                if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
                if (units[i].type != UNIT_TYPE_WORKER) continue;
                if (units[i].state == UNIT_IDLE && units[i].carry_amount == 0) {
                    u8 rx, ry;
                    if (ai_find_nearest_resource(units[i].tile_x, units[i].tile_y, &rx, &ry)) {
                        unit_command_harvest((s8)i, rx, ry);
                    }
                }
            }

            /* Transition to attack when we have enough military */
            if (military_count >= ai.attack_wave_size) {
                ai.phase = AI_PHASE_LATE;
            }
            break;
        }

        case AI_PHASE_LATE:
        {
            /* Send all military units to attack player HQ */
            Building *player_hq = building_get_hq(FACTION_PLAYER);
            if (!player_hq) {
                /* Player has no HQ — we won? */
                ai.phase = AI_PHASE_EARLY;
                break;
            }

            for (int i = 0; i < MAX_UNITS; i++) {
                if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
                if (units[i].type == UNIT_TYPE_WORKER) continue;
                if (units[i].state == UNIT_IDLE || units[i].state == UNIT_MOVING) {
                    /* Attack-move to player HQ */
                    unit_command_move((s8)i, player_hq->tile_x, player_hq->tile_y);
                    /* Also set auto-attack on nearest */
                    s8 target = unit_find_nearest((s8)i, FACTION_PLAYER, 6);
                    if (target >= 0) {
                        units[i].attack_target = target;
                        units[i].state = UNIT_ATTACKING;
                    }
                }
            }

            /* Continue training */
            for (int i = 0; i < MAX_BUILDINGS; i++) {
                if (!buildings[i].active || buildings[i].faction != FACTION_ENEMY) continue;
                Building *b = &buildings[i];
                if (!b->is_complete || b->training != 0xFF) continue;
                const BuildingTypeDef *def = bldg_type_get(b->type);
                if (def->train_count == 0) continue;

                for (u8 t = 0; t < def->train_count; t++) {
                    TrainOption *to = (TrainOption *)&def->trains[t];
                    const UnitTypeDef *udef = unit_type_get((UnitTypeID)to->unit_type);
                    if (to->unit_type == UNIT_TYPE_WORKER) continue;
                    if (iron >= udef->cost) {
                        building_start_train((s8)i, t);
                        iron = resource_get(FACTION_ENEMY);
                        break;
                    }
                }
            }

            /* If military is wiped out, go back to building */
            if (military_count < 2) {
                ai.phase = AI_PHASE_MID;
            }
            break;
        }

        case AI_PHASE_DEFEND:
        {
            /* All military units attack nearest enemy */
            for (int i = 0; i < MAX_UNITS; i++) {
                if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
                if (units[i].type == UNIT_TYPE_WORKER) continue;

                s8 enemy = unit_find_nearest((s8)i, FACTION_PLAYER, 10);
                if (enemy >= 0) {
                    unit_command_attack((s8)i, enemy);
                }
            }

            /* Check if threat is gone */
            bool threat = FALSE;
            for (int i = 0; i < MAX_BUILDINGS; i++) {
                if (!buildings[i].active || buildings[i].faction != FACTION_ENEMY) continue;
                s8 enemy = unit_find_nearest(-1, FACTION_PLAYER, 6);
                if (enemy >= 0) { threat = TRUE; break; }
            }
            if (!threat) {
                ai.phase = (military_count >= ai.attack_wave_size) ? AI_PHASE_LATE : AI_PHASE_MID;
            }
            break;
        }
    }

    /* Keep harvesters working regardless of phase */
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active || units[i].faction != FACTION_ENEMY) continue;
        if (units[i].type != UNIT_TYPE_WORKER) continue;
        if (units[i].state == UNIT_IDLE && units[i].carry_amount == 0) {
            u8 rx, ry;
            if (ai_find_nearest_resource(units[i].tile_x, units[i].tile_y, &rx, &ry)) {
                unit_command_harvest((s8)i, rx, ry);
            }
        }
    }
}

/* Expose buildings array for AI */
extern Building buildings[MAX_BUILDINGS];
/* Expose units array for AI */
extern Unit units[MAX_UNITS];