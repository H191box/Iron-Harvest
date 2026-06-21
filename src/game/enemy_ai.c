/*
 * Iron Harvest: Tactics — Enemy AI Implementation
 * Processes each enemy unit: move toward and attack nearest player unit
 */

#include "enemy_ai.h"
#include "unit.h"
#include "movement.h"
#include "combat.h"
#include "tilemap.h"
#include "terrain.h"

static AIDifficulty ai_diff ALIGN4 = AI_NORMAL;
static s8 current_enemy ALIGN4 = -1;
static u8 ai_state ALIGN4 = 0; /* 0=find next, 1=moving, 2=attacking, 3=done */
static u16 ai_timer ALIGN4 = 0;

void enemy_ai_init(AIDifficulty diff) {
    ai_diff = diff;
    current_enemy = -1;
    ai_state = 0;
    ai_timer = 0;
}

void enemy_ai_start_phase(void) {
    current_enemy = -1;
    ai_state = 0;
    ai_timer = 0;
}

bool enemy_ai_active(void) {
    return ai_state != 0 || current_enemy >= 0;
}

/* Find best move for an enemy toward nearest player unit */
static void ai_find_move(s8 id) {
    Unit *u = unit_get(id);
    if (!u) return;

    /* Find nearest player unit */
    s8 target = unit_find_nearest_enemy(id);
    if (target < 0) {
        u->state = USTATE_DONE;
        return;
    }

    Unit *tgt = unit_get(target);
    if (!tgt) return;

    /* Calculate movement range */
    movement_calc_range(id);

    /* Find reachable tile closest to target */
    u8 best_x = u->x, best_y = u->y;
    s32 best_dist = MANHATTAN(u->x, u->y, tgt->x, tgt->y);

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (!movement_in_range((u8)x, (u8)y)) continue;

            s32 dist = MANHATTAN((u8)x, (u8)y, tgt->x, tgt->y);
            /* Prefer tiles with terrain bonus (medium AI) */
            if (ai_diff >= AI_NORMAL) {
                u8 tile = tilemap_get_tile((u8)x, (u8)y);
                dist -= terrain_get_def_bonus((TerrainType)tile) * 2;
            }
            if (dist < best_dist) {
                best_dist = dist;
                best_x = (u8)x;
                best_y = (u8)y;
            }
        }
    }

    /* Move unit */
    if (best_x != u->x || best_y != u->y) {
        u->x = best_x;
        u->y = best_y;
        u->has_moved = TRUE;
    }
    movement_clear();
}

/* Find and execute attack */
static void ai_find_attack(s8 id) {
    Unit *u = unit_get(id);
    if (!u) { ai_state = 0; return; }

    /* Calculate attack range from current position */
    movement_calc_attack_range(id, u->x, u->y);

    /* Find enemy in range with lowest HP */
    s8 best_target = -1;
    u16 lowest_hp = 0xFFFF;

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (!movement_in_attack_range((u8)x, (u8)y)) continue;
            s8 tid = unit_at((u8)x, (u8)y);
            if (tid < 0) continue;
            Unit *t = unit_get(tid);
            if (!t || t->faction == FACTION_ENEMY) continue;

            if (ai_diff >= AI_HARD) {
                /* Target weakest */
                if (t->hp < lowest_hp) {
                    lowest_hp = t->hp;
                    best_target = tid;
                }
            } else {
                best_target = tid; /* Just attack first found */
                break;
            }
        }
        if (best_target >= 0 && ai_diff < AI_HARD) break;
    }

    if (best_target >= 0) {
        /* Check LOS for ranged attacks */
        Unit *tgt = unit_get(best_target);
        s16 dist = MANHATTAN(u->x, u->y, tgt->x, tgt->y);
        if (dist > 1) {
            if (!terrain_los_check(u->x, u->y, tgt->x, tgt->y)) {
                best_target = -1; /* Blocked */
            }
        }

        if (best_target >= 0) {
            combat_resolve(id, best_target);
        }
    }

    u->state = USTATE_DONE;
    movement_clear();
    ai_state = 0;
}

bool enemy_ai_step(void) {
    ai_timer++;

    if (ai_state == 0) {
        /* Find next enemy that hasn't acted */
        current_enemy = -1;
        for (int i = 0; i < MAX_UNITS; i++) {
            Unit *u = unit_get((s8)i);
            if (u && u->faction == FACTION_ENEMY && u->state == USTATE_READY) {
                current_enemy = (s8)i;
                break;
            }
        }
        if (current_enemy < 0) return TRUE; /* All done */

        ai_state = 1; /* Moving */
        ai_timer = 0;
        return FALSE;
    }

    if (ai_state == 1) {
        /* Move phase — add delay for visual feedback */
        if (ai_timer < 10) return FALSE;
        ai_find_move(current_enemy);
        ai_state = 2;
        ai_timer = 0;
        return FALSE;
    }

    if (ai_state == 2) {
        /* Attack phase */
        if (ai_timer < 10) return FALSE;
        ai_find_attack(current_enemy);
        return FALSE;
    }

    return TRUE;
}