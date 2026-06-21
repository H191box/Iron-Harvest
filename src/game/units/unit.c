/*
 * Iron Harvest: Advance — Unit System Implementation
 */

#include "unit.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "resource.h"
#include "building.h"

/* Unit pool */
Unit units[MAX_UNITS] ALIGN4;

/* Random seed for combat variance */
static u16 unit_rng ALIGN4 = 12345;

void unit_init(void) {
    for (int i = 0; i < MAX_UNITS; i++) {
        units[i].active = FALSE;
        units[i].sprite_id = -1;
    }
}

s8 unit_create(UnitTypeID type, u8 x, u8 y, u8 faction) {
    /* Find free slot */
    s8 id = -1;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active) {
            id = (s8)i;
            break;
        }
    }
    if (id < 0) return -1;

    Unit *u = &units[id];
    const UnitTypeDef *def = unit_type_get(type);

    u->active = TRUE;
    u->type = type;
    u->faction = faction;
    u->state = UNIT_IDLE;

    u->x = TILE_TO_PX(x);
    u->y = TILE_TO_PX(y);
    u->tile_x = x;
    u->tile_y = y;

    u->target_x = u->x;
    u->target_y = u->y;
    u->target_tile_x = x;
    u->target_tile_y = y;

    u->path_len = 0;
    u->path_index = 0;

    u->hp = def->hp;
    u->max_hp = def->hp;
    u->atk = def->atk;
    u->def = def->def;
    u->speed = def->speed;
    u->range = def->range;
    u->cooldown_max = def->cooldown;
    u->cooldown_timer = 0;

    u->attack_target = -1;
    u->carry_amount = 0;
    u->harvest_timer = 0;
    u->death_timer = 0;

    /* Allocate sprite */
    u->sprite_id = spr_alloc();
    if (u->sprite_id >= 0) {
        u8 palette = (faction == 0) ? 0 : 4; /* player=0, enemy=4 */
        spr_set_tile(u->sprite_id, def->sprite_tile, palette, 1);
        if (def->size == 1) {
            spr_set_size(u->sprite_id, OBJ_SIZE_32x32);
        } else {
            spr_set_size(u->sprite_id, OBJ_SIZE_16x16);
        }
        spr_show(u->sprite_id);
    }

    return id;
}

void unit_destroy(s8 id) {
    if (id < 0 || id >= MAX_UNITS || !units[id].active) return;
    Unit *u = &units[id];

    if (u->sprite_id >= 0) {
        spr_free(u->sprite_id);
    }

    u->active = FALSE;
    u->sprite_id = -1;
}

Unit *unit_get(s8 id) {
    if (id < 0 || id >= MAX_UNITS || !units[id].active) return (Unit *)0;
    return &units[id];
}

s8 unit_find_nearest(s8 unit_id, u8 target_faction, u8 range) {
    Unit *src = unit_get(unit_id);
    if (!src) return -1;

    s8 best_id = -1;
    s32 best_dist = range * range * TILE_SIZE * TILE_SIZE;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active) continue;
        if (units[i].faction != target_faction) continue;
        if (i == unit_id) continue;
        if (units[i].state == UNIT_DEAD || units[i].state == UNIT_DYING) continue;

        s32 dx = (s32)src->x - (s32)units[i].x;
        s32 dy = (s32)src->y - (s32)units[i].y;
        s32 d = dx * dx + dy * dy;

        if (d < best_dist) {
            best_dist = d;
            best_id = (s8)i;
        }
    }
    return best_id;
}

void unit_command_move(s8 id, u8 tx, u8 ty) {
    Unit *u = unit_get(id);
    if (!u) return;

    u->target_tile_x = tx;
    u->target_tile_y = ty;
    u->target_x = TILE_TO_PX(tx);
    u->target_y = TILE_TO_PX(ty);

    /* Find path */
    u->path_len = path_find(u->tile_x, u->tile_y, tx, ty, u->path, PATH_MAX_LEN);
    u->path_index = 0;
    u->state = UNIT_MOVING;
    u->attack_target = -1;
}

void unit_command_attack(s8 id, s8 target_id) {
    Unit *u = unit_get(id);
    if (!u) return;

    u->attack_target = target_id;
    u->state = UNIT_ATTACKING;
}

void unit_command_stop(s8 id) {
    Unit *u = unit_get(id);
    if (!u) return;

    u->state = UNIT_IDLE;
    u->attack_target = -1;
    u->path_len = 0;
    u->path_index = 0;
    u->target_x = u->x;
    u->target_y = u->y;
}

void unit_command_harvest(s8 id, u8 tx, u8 ty) {
    Unit *u = unit_get(id);
    if (!u) return;
    if (!unit_type_can_harvest(u->type)) return;

    u->target_tile_x = tx;
    u->target_tile_y = ty;
    u->target_x = TILE_TO_PX(tx);
    u->target_y = TILE_TO_PX(ty);

    /* Find path to resource */
    u->path_len = path_find(u->tile_x, u->tile_y, tx, ty, u->path, PATH_MAX_LEN);
    u->path_index = 0;
    u->state = UNIT_MOVING; /* Will transition to HARVESTING on arrival */
    u->carry_amount = 0;
}

bool unit_take_damage(s8 id, u8 amount) {
    Unit *u = unit_get(id);
    if (!u) return TRUE;

    if (amount > u->def) {
        u->hp -= (amount - u->def);
    }

    if (u->hp <= 0) {
        u->hp = 0;
        u->state = UNIT_DYING;
        u->death_timer = 30;
        return TRUE;
    }
    return FALSE;
}

u8 unit_count_faction(u8 faction) {
    u8 count = 0;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active && units[i].faction == faction) count++;
    }
    return count;
}

s8 unit_first_of_faction(u8 faction) {
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active && units[i].faction == faction) return (s8)i;
    }
    return -1;
}

void unit_block_tile(u8 x, u8 y) {
    path_set_blocked(x, y, TRUE);
}

void unit_unblock_tile(u8 x, u8 y) {
    path_set_blocked(x, y, FALSE);
}

/* ---- Internal update helpers ---- */

static void unit_update_movement(Unit *u, s8 id) {
    if (u->path_index >= u->path_len) {
        /* Reached end of path */
        u->state = UNIT_IDLE;
        return;
    }

    PathPoint *wp = &u->path[u->path_index];
    u8 wp_px = TILE_TO_PX(wp->x) + 8; /* center of tile */
    u8 wp_py = TILE_TO_PX(wp->y) + 8;

    s16 dx = wp_px - u->x;
    s16 dy = wp_py - u->y;
    s16 dist = ABS(dx) + ABS(dy);

    if (dist < u->speed + 1) {
        /* Reached waypoint */
        u->x = wp_px;
        u->y = wp_py;
        u->tile_x = wp->x;
        u->tile_y = wp->y;
        u->path_index++;
    } else {
        /* Move toward waypoint */
        if (ABS(dx) > ABS(dy)) {
            u->x += (dx > 0) ? u->speed : -u->speed;
        } else {
            u->y += (dy > 0) ? u->speed : -u->speed;
        }
        /* Update tile position */
        u->tile_x = (u8)(u->x / TILE_SIZE);
        u->tile_y = (u8)(u->y / TILE_SIZE);
    }
}

static void unit_update_combat(Unit *u, s8 id) {
    if (u->attack_target < 0) {
        /* No target — auto-acquire */
        s8 target = unit_find_nearest(id, (u->faction == 0) ? 1 : 0, u->range);
        if (target >= 0) {
            u->attack_target = target;
        } else {
            u->state = UNIT_IDLE;
            return;
        }
    }

    Unit *target = unit_get(u->attack_target);
    if (!target || target->state == UNIT_DEAD) {
        u->attack_target = -1;
        u->state = UNIT_IDLE;
        return;
    }

    /* Check if in range */
    s16 dx = ABS(target->x - u->x);
    s16 dy = ABS(target->y - u->y);
    u16 pixel_range = u->range * TILE_SIZE;

    if (dx > pixel_range || dy > pixel_range) {
        /* Target out of range — move toward it */
        if (u->state != UNIT_MOVING) {
            unit_command_move(id, target->tile_x, target->tile_y);
            u->attack_target = u->attack_target; /* keep target */
            u->state = UNIT_ATTACKING; /* override to attacking so we keep checking */
        }
        unit_update_movement(u, id);
        return;
    }

    /* In range — attack with cooldown */
    if (u->cooldown_timer > 0) {
        u->cooldown_timer--;
        return;
    }

    /* Resolve attack */
    s16 damage = (s16)u->atk - (s16)target->def;
    /* Random variance */
    u16 r = rng_next(&unit_rng);
    damage += (s16)((r & 1) ? 1 : -1);
    if (damage < 1) damage = 1;

    unit_take_damage(u->attack_target, (u8)damage);
    u->cooldown_timer = u->cooldown_max;
}

static void unit_update_harvesting(Unit *u, s8 id) {
    /* Check if at resource deposit */
    if (!tilemap_is_resource(u->tile_x, u->tile_y)) {
        /* Move to resource first */
        if (u->path_index < u->path_len) {
            unit_update_movement(u, id);
        } else {
            u->state = UNIT_IDLE;
        }
        return;
    }

    /* At resource — harvest */
    if (u->carry_amount >= 10) {
        /* Full — return to HQ */
        Building *hq = building_get_hq(u->faction);
        if (hq) {
            u->target_tile_x = hq->tile_x;
            u->target_tile_y = hq->tile_y;
            u->path_len = path_find(u->tile_x, u->tile_y, hq->tile_x, hq->tile_y, u->path, PATH_MAX_LEN);
            u->path_index = 0;
            u->state = UNIT_RETURNING;
        }
        return;
    }

    u->harvest_timer++;
    if (u->harvest_timer >= 30) { /* 0.5 second harvest time */
        u->harvest_timer = 0;
        u8 gathered = resource_take(u->tile_x, u->tile_y, 10);
        if (gathered == 0) {
            /* Resource depleted — find another */
            u->state = UNIT_IDLE;
        } else {
            u->carry_amount += gathered;
            if (u->carry_amount > 10) u->carry_amount = 10;
        }
    }
}

static void unit_update_returning(Unit *u, s8 id) {
    Building *hq = building_get_hq(u->faction);
    if (!hq) { u->state = UNIT_IDLE; return; }

    /* Check if at HQ */
    if (u->tile_x == hq->tile_x && u->tile_y == hq->tile_y) {
        /* Deposit resources */
        resource_deposit(u->faction, u->carry_amount);
        u->carry_amount = 0;

        /* Go back to harvesting */
        if (tilemap_is_resource(u->target_tile_x, u->target_tile_y) &&
            resource_deposit_at(u->target_tile_x, u->target_tile_y) > 0) {
            u->path_len = path_find(u->tile_x, u->tile_y, u->target_tile_x, u->target_tile_y,
                                    u->path, PATH_MAX_LEN);
            u->path_index = 0;
            u->state = UNIT_HARVESTING;
        } else {
            u->state = UNIT_IDLE;
        }
        return;
    }

    /* Move to HQ */
    if (u->path_index < u->path_len) {
        unit_update_movement(u, id);
    } else {
        /* Recalculate path */
        u->path_len = path_find(u->tile_x, u->tile_y, hq->tile_x, hq->tile_y, u->path, PATH_MAX_LEN);
        u->path_index = 0;
    }
}

void unit_update_all(void) {
    /* Continue any pending pathfinding */
    if (path_is_computing()) {
        path_update();
    }

    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (!u->active) continue;

        switch (u->state) {
            case UNIT_IDLE:
                /* Auto-attack if enemy nearby */
                {
                    s8 enemy = unit_find_nearest((s8)i, (u->faction == 0) ? 1 : 0, u->range);
                    if (enemy >= 0) {
                        u->attack_target = enemy;
                        u->state = UNIT_ATTACKING;
                    }
                }
                break;

            case UNIT_MOVING:
                unit_update_movement(u, (s8)i);
                break;

            case UNIT_ATTACKING:
                unit_update_combat(u, (s8)i);
                break;

            case UNIT_HARVESTING:
                unit_update_harvesting(u, (s8)i);
                break;

            case UNIT_RETURNING:
                unit_update_returning(u, (s8)i);
                break;

            case UNIT_DYING:
                u->death_timer--;
                if (u->sprite_id >= 0 && u->death_timer < 20) {
                    /* Fade out using mosaic or just hide at end */
                    if (u->death_timer == 0) {
                        unit_destroy((s8)i);
                    }
                }
                break;

            case UNIT_DEAD:
                break;

            case UNIT_BUILDING:
                /* Workers building — handled in building system */
                u->state = UNIT_IDLE;
                break;
        }
    }
}

void unit_render_all(s16 cam_x, s16 cam_y) {
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (!u->active || u->sprite_id < 0) continue;
        if (u->state == UNIT_DEAD) continue;

        /* Convert world position to screen position */
        s16 sx = u->x - cam_x - 8;
        s16 sy = u->y - cam_y - 8;

        /* Culling: skip if off-screen */
        if (sx < -32 || sx > SCREEN_WIDTH + 16 || sy < -32 || sy > SCREEN_HEIGHT + 16) {
            spr_hide(u->sprite_id);
            continue;
        }

        /* Death fade: use semi-transparency */
        if (u->state == UNIT_DYING) {
            spr_show(u->sprite_id);
            spr_set_pos(u->sprite_id, sx, sy);
        } else {
            spr_show(u->sprite_id);
            spr_set_pos(u->sprite_id, sx, sy);
        }
    }
}