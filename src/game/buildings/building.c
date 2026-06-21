/*
 * Iron Harvest: Advance — Building System Implementation
 */

#include "building.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "pathfinding.h"
#include "unit.h"
#include "resource.h"

Building buildings[MAX_BUILDINGS] ALIGN4;
static u16 bldg_rng ALIGN4 = 54321;

void building_init(void) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        buildings[i].active = FALSE;
        buildings[i].sprite_count = 0;
        for (int s = 0; s < 4; s++) buildings[i].sprite_ids[s] = -1;
    }
}

s8 building_create(BuildingTypeID type, u8 x, u8 y, u8 faction) {
    s8 id = -1;
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (!buildings[i].active) { id = (s8)i; break; }
    }
    if (id < 0) return -1;

    const BuildingTypeDef *def = bldg_type_get(type);
    Building *b = &buildings[id];

    b->active = TRUE;
    b->type = type;
    b->faction = faction;
    b->tile_x = x;
    b->tile_y = y;
    b->x = TILE_TO_PX(x);
    b->y = TILE_TO_PX(y);
    b->hp = def->hp;
    b->max_hp = def->hp;
    b->is_complete = (def->build_time == 0); /* HQ is complete instantly */
    b->build_progress = 0;
    b->build_time = def->build_time;
    b->training = 0xFF;
    b->train_progress = 0;
    b->train_time_total = 0;
    b->attack_target = -1;
    b->cooldown_timer = 0;
    b->rally_x = x;
    b->rally_y = y + 3;
    b->builder_id = -1;

    /* Block tiles for pathfinding */
    for (u8 dy = 0; dy < def->size_h; dy++) {
        for (u8 dx = 0; dx < def->size_w; dx++) {
            path_set_blocked(x + dx, y + dy, TRUE);
        }
    }

    /* Mark terrain as concrete under building */
    for (u8 dy = 0; dy < def->size_h; dy++) {
        for (u8 dx = 0; dx < def->size_w; dx++) {
            if (x + dx < MAP_WIDTH && y + dy < MAP_HEIGHT) {
                tilemap_set_tile(x + dx, y + dy, TILE_CONCRETE);
            }
        }
    }

    /* Allocate sprites */
    b->sprite_count = 0;
    u8 palette = (faction == 0) ? 0 : 4;

    if (def->size_w == 2 && def->size_h == 2) {
        /* 2x2 building = 4 sprites of 16x16, or 1 sprite of 32x32 */
        /* Use 4x 16x16 sprites for simplicity */
        for (int sy = 0; sy < 2; sy++) {
            for (int sx = 0; sx < 2; sx++) {
                s8 spr = spr_alloc();
                if (spr >= 0) {
                    b->sprite_ids[b->sprite_count] = spr;
                    spr_set_tile(spr, def->sprite_tile + sy * 2 + sx, palette, 2);
                    spr_set_size(spr, OBJ_SIZE_16x16);
                    spr_show(spr);
                    b->sprite_count++;
                }
            }
        }
    } else {
        /* 1x1 building */
        s8 spr = spr_alloc();
        if (spr >= 0) {
            b->sprite_ids[0] = spr;
            spr_set_tile(spr, def->sprite_tile, palette, 2);
            spr_set_size(spr, OBJ_SIZE_16x16);
            spr_show(spr);
            b->sprite_count = 1;
        }
    }

    return id;
}

void building_destroy(s8 id) {
    if (id < 0 || id >= MAX_BUILDINGS || !buildings[id].active) return;
    Building *b = &buildings[id];
    const BuildingTypeDef *def = bldg_type_get(b->type);

    /* Unblock tiles */
    for (u8 dy = 0; dy < def->size_h; dy++) {
        for (u8 dx = 0; dx < def->size_w; dx++) {
            path_set_blocked(b->tile_x + dx, b->tile_y + dy, FALSE);
        }
    }

    /* Free sprites */
    for (u8 s = 0; s < b->sprite_count; s++) {
        if (b->sprite_ids[s] >= 0) spr_free(b->sprite_ids[s]);
    }

    b->active = FALSE;
    b->sprite_count = 0;
}

Building *building_get(s8 id) {
    if (id < 0 || id >= MAX_BUILDINGS || !buildings[id].active) return (Building *)0;
    return &buildings[id];
}

Building *building_get_hq(u8 faction) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (!buildings[i].active) continue;
        if (buildings[i].faction == faction && buildings[i].type == BLDG_HQ) {
            return &buildings[i];
        }
    }
    return (Building *)0;
}

bool building_is_place_valid(BuildingTypeID type, u8 x, u8 y, u8 faction) {
    const BuildingTypeDef *def = bldg_type_get(type);
    if (!def) return FALSE;

    /* Check bounds */
    if (x + def->size_w > MAP_WIDTH || y + def->size_h > MAP_HEIGHT) return FALSE;

    /* Check each tile */
    for (u8 dy = 0; dy < def->size_h; dy++) {
        for (u8 dx = 0; dx < def->size_w; dx++) {
            u8 tx = x + dx;
            u8 ty = y + dy;

            /* Must be passable terrain */
            if (!tilemap_is_passable(tx, ty)) return FALSE;

            /* No other buildings here */
            if (building_at_tile(tx, ty) >= 0) return FALSE;

            /* Don't block resource deposits */
            if (tilemap_is_resource(tx, ty)) return FALSE;
        }
    }

    /* For non-HQ: must be adjacent to friendly building */
    if (type != BLDG_HQ) {
        bool adjacent = FALSE;
        /* Check 1-tile border around placement */
        for (s8 dy = -1; dy <= (s8)def->size_h && !adjacent; dy++) {
            for (s8 dx = -1; dx <= (s8)def->size_w && !adjacent; dx++) {
                if (dx == -1 || dx == def->size_w || dy == -1 || dy == def->size_h) {
                    u8 cx = (u8)((s8)x + dx);
                    u8 cy = (u8)((s8)y + dy);
                    if (building_at_tile(cx, cy) >= 0) {
                        Building *nb = building_get(building_at_tile(cx, cy));
                        if (nb && nb->faction == faction) {
                            adjacent = TRUE;
                        }
                    }
                }
            }
        }
        if (!adjacent) return FALSE;
    }

    return TRUE;
}

s8 building_at_tile(u8 x, u8 y) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (!buildings[i].active) continue;
        Building *b = &buildings[i];
        const BuildingTypeDef *def = bldg_type_get(b->type);
        if (x >= b->tile_x && x < b->tile_x + def->size_w &&
            y >= b->tile_y && y < b->tile_y + def->size_h) {
            return (s8)i;
        }
    }
    return -1;
}

bool building_start_train(s8 id, u8 train_index) {
    Building *b = building_get(id);
    if (!b) return FALSE;
    if (!b->is_complete) return FALSE;
    if (b->training != 0xFF) return FALSE; /* already training */

    const BuildingTypeDef *def = bldg_type_get(b->type);
    if (train_index >= def->train_count) return FALSE;

    TrainOption *to = (TrainOption *)&def->trains[train_index];

    /* Check cost */
    const UnitTypeDef *udef = unit_type_get((UnitTypeID)to->unit_type);
    if (resource_get(b->faction) < udef->cost) return FALSE;

    /* Deduct cost */
    resource_spend(b->faction, udef->cost);

    b->training = train_index;
    b->train_progress = 0;
    b->train_time_total = to->train_time;
    return TRUE;
}

u8 building_count_faction(u8 faction) {
    u8 count = 0;
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (buildings[i].active && buildings[i].faction == faction) count++;
    }
    return count;
}

s8 building_find_nearest_enemy(s8 bldg_id, u8 range) {
    Building *b = building_get(bldg_id);
    if (!b) return -1;

    s8 best = -1;
    s32 best_dist = (s32)range * (s32)range * TILE_SIZE * TILE_SIZE;
    s16 cx = b->x + (bldg_type_get(b->type)->size_w * TILE_SIZE) / 2;
    s16 cy = b->y + (bldg_type_get(b->type)->size_h * TILE_SIZE) / 2;

    u8 enemy_faction = (b->faction == 0) ? 1 : 0;

    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get((s8)i);
        if (!u || u->faction != enemy_faction) continue;
        if (u->state == UNIT_DEAD || u->state == UNIT_DYING) continue;

        s32 dx = (s32)cx - (s32)u->x;
        s32 dy = (s32)cy - (s32)u->y;
        s32 d = dx * dx + dy * dy;

        if (d < best_dist) {
            best_dist = d;
            best = (s8)i;
        }
    }
    return best;
}

void building_update_all(void) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        Building *b = &buildings[i];
        if (!b->active) continue;
        const BuildingTypeDef *def = bldg_type_get(b->type);

        if (!b->is_complete) {
            /* Construction progress */
            if (b->builder_id >= 0) {
                Unit *worker = unit_get(b->builder_id);
                if (worker && worker->active && worker->state == UNIT_BUILDING) {
                    b->build_progress++;
                    if (b->build_progress >= b->build_time) {
                        b->is_complete = TRUE;
                        b->hp = b->max_hp;
                        if (worker->active) {
                            worker->state = UNIT_IDLE;
                            worker->sprite_id = -1; /* will be reallocated */
                        }
                        b->builder_id = -1;
                    }
                } else {
                    b->builder_id = -1; /* builder died or moved */
                }
            }
            continue;
        }

        /* Training progress */
        if (b->training != 0xFF) {
            b->train_progress++;
            if (b->train_progress >= b->train_time_total) {
                /* Spawn unit at rally point */
                TrainOption *to = (TrainOption *)&def->trains[b->training];
                u8 spawn_x = b->tile_x + def->size_w;
                u8 spawn_y = b->tile_y + def->size_h;
                if (spawn_x >= MAP_WIDTH) spawn_x = b->tile_x - 1;
                if (spawn_y >= MAP_HEIGHT) spawn_y = b->tile_y - 1;

                /* Find free adjacent tile */
                bool found_spawn = FALSE;
                for (s8 dy = -1; dy <= (s8)def->size_h + 1 && !found_spawn; dy++) {
                    for (s8 dx = -1; dx <= (s8)def->size_w + 1 && !found_spawn; dx++) {
                        u8 tx = (u8)((s8)b->tile_x + dx);
                        u8 ty = (u8)((s8)b->tile_y + dy);
                        if (tilemap_is_passable(tx, ty) && !path_is_blocked(tx, ty) && building_at_tile(tx, ty) < 0) {
                            unit_create((UnitTypeID)to->unit_type, tx, ty, b->faction);
                            found_spawn = TRUE;
                        }
                    }
                }

                b->training = 0xFF;
                b->train_progress = 0;
            }
        }

        /* Turret auto-attack */
        if (bldg_type_is_turret(b->type)) {
            if (b->cooldown_timer > 0) {
                b->cooldown_timer--;
            }

            if (b->attack_target < 0 || !unit_get(b->attack_target) ||
                unit_get(b->attack_target)->state == UNIT_DEAD) {
                b->attack_target = building_find_nearest_enemy((s8)i, def->range);
            }

            if (b->attack_target >= 0 && b->cooldown_timer == 0) {
                Unit *target = unit_get(b->attack_target);
                if (target && target->state != UNIT_DEAD) {
                    s16 damage = (s16)def->atk - (s16)target->def;
                    u16 r = rng_next(&bldg_rng);
                    damage += (s16)((r & 1) ? 1 : -1);
                    if (damage < 1) damage = 1;
                    unit_take_damage(b->attack_target, (u8)damage);
                    b->cooldown_timer = def->cooldown;
                }
            }
        }
    }
}

void building_render_all(s16 cam_x, s16 cam_y) {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        Building *b = &buildings[i];
        if (!b->active || b->sprite_count == 0) continue;

        const BuildingTypeDef *def = bldg_type_get(b->type);

        for (u8 s = 0; s < b->sprite_count; s++) {
            s8 spr = b->sprite_ids[s];
            if (spr < 0) continue;

            u8 sx_off = (s % def->size_w) * TILE_SIZE;
            u8 sy_off = (s / def->size_w) * TILE_SIZE;

            s16 screen_x = b->x + sx_off - cam_x;
            s16 screen_y = b->y + sy_off - cam_y;

            /* Culling */
            if (screen_x < -32 || screen_x > SCREEN_WIDTH + 16 ||
                screen_y < -32 || screen_y > SCREEN_HEIGHT + 16) {
                spr_hide(spr);
            } else {
                spr_show(spr);
                spr_set_pos(spr, screen_x, screen_y);
            }
        }
    }
}