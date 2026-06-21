/*
 * Iron Harvest: Tactics — Unit System Implementation
 * Named characters with classes, levels, stats, and status effects
 */

#include "unit.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "terrain.h"
#include "support.h"
#include "co_power.h"
#include "level_up.h"
#include "class_data.h"

/* Unit pool */
static Unit units[MAX_UNITS] ALIGN4;

/* RNG seed for combat */
static u16 unit_rng ALIGN4 = 54321;

void unit_init(void) {
    for (int i = 0; i < MAX_UNITS; i++) {
        units[i].active = FALSE;
        units[i].sprite_id = -1;
        units[i].hp_bar_id = -1;
    }
}

s8 unit_create(const char *name, ClassID cls, u8 x, u8 y, u8 faction, u8 level) {
    s8 id = -1;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active) { id = (s8)i; break; }
    }
    if (id < 0) return -1;

    Unit *u = &units[id];
    const ClassDef *cd = class_get(cls);

    /* Zero everything */
    for (int i = 0; i < (int)sizeof(Unit); i++) ((u8 *)u)[i] = 0;

    u->active = TRUE;
    u->state = USTATE_READY;
    u->faction = faction;

    /* Name */
    for (int i = 0; i < UNIT_NAME_MAX - 1 && name[i]; i++) {
        u->name[i] = name[i];
    }
    u->name[UNIT_NAME_MAX - 1] = '\0';

    /* Class & level */
    u->class_id = cls;
    u->level = level;
    u->weapon = cd->weapon;

    /* Calculate stats from class + level */
    u->max_hp = cd->base_hp + (u16)(level - 1) * (u16)(cd->grow_hp / 3);
    u->hp = u->max_hp;
    u->atk = cd->base_atk + (u8)((level - 1) * (cd->grow_atk / 4));
    u->def = cd->base_def + (u8)((level - 1) * (cd->grow_def / 4));
    u->mov = cd->base_mov;
    u->rng = cd->base_rng;

    /* Position */
    u->x = x;
    u->y = y;
    u->anim_x = (s16)TILE_TO_PX(x);
    u->anim_y = (s16)TILE_TO_PX(y);
    u->facing = (faction == FACTION_PLAYER) ? 1 : 0; /* face down for player */

    /* Equipment */
    u->item_id = -1;
    u->special_cooldown = 0;

    /* Support */
    u->support_count = 0;

    /* XP */
    u->xp = 0;

    /* Allocate sprite */
    u->sprite_id = spr_alloc();
    u->hp_bar_id = spr_alloc();

    return id;
}

void unit_destroy(s8 id) {
    if (id < 0 || id >= MAX_UNITS || !units[id].active) return;
    Unit *u = &units[id];

    if (u->sprite_id >= 0) spr_free(u->sprite_id);
    if (u->hp_bar_id >= 0) spr_free(u->hp_bar_id);

    u->active = FALSE;
    u->sprite_id = -1;
    u->hp_bar_id = -1;
    u->state = USTATE_DEAD;
}

Unit *unit_get(s8 id) {
    if (id < 0 || id >= MAX_UNITS || !units[id].active) return (Unit *)0;
    return &units[id];
}

bool unit_take_damage(s8 id, s16 damage) {
    Unit *u = unit_get(id);
    if (!u) return TRUE;
    if (damage <= 0) return FALSE;

    if ((s16)u->hp <= damage) {
        u->hp = 0;
        u->state = USTATE_DEAD;
        return TRUE;
    }
    u->hp -= (u16)damage;
    return FALSE;
}

void unit_heal(s8 id, u16 amount) {
    Unit *u = unit_get(id);
    if (!u) return;
    u->hp = MIN(u->hp + amount, u->max_hp);
}

void unit_reset_turn(u8 faction) {
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (!u->active || u->faction != faction) continue;
        if (u->state == USTATE_DEAD) continue;

        u->state = USTATE_READY;
        u->has_acted = FALSE;
        u->has_moved = FALSE;

        if (u->special_cooldown > 0) u->special_cooldown--;

        /* Process start-of-turn effects */
        unit_process_turn_start((s8)i);
    }
}

u8 unit_count_faction(u8 faction) {
    u8 count = 0;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active && units[i].faction == faction && units[i].state != USTATE_DEAD)
            count++;
    }
    return count;
}

u8 unit_count_ready(u8 faction) {
    u8 count = 0;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active && units[i].faction == faction && units[i].state == USTATE_READY)
            count++;
    }
    return count;
}

s8 unit_at(u8 x, u8 y) {
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active && units[i].state != USTATE_DEAD && units[i].x == x && units[i].y == y)
            return (s8)i;
    }
    return -1;
}

s8 unit_find_nearest_enemy(s8 id) {
    Unit *src = unit_get(id);
    if (!src) return -1;

    s8 best = -1;
    s32 best_d = 9999;
    u8 target_faction = (src->faction == FACTION_PLAYER) ? FACTION_ENEMY : FACTION_PLAYER;

    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active || units[i].faction != target_faction || units[i].state == USTATE_DEAD)
            continue;
        s32 d = MANHATTAN(src->x, src->y, units[i].x, units[i].y);
        if (d < best_d) { best_d = d; best = (s8)i; }
    }
    return best;
}

void unit_apply_status(s8 id, u8 status, u8 duration) {
    Unit *u = unit_get(id);
    if (!u) return;
    u->status |= status;
    u->status_timer = duration;
}

void unit_process_turn_start(s8 id) {
    Unit *u = unit_get(id);
    if (!u || u->state == USTATE_DEAD) return;

    /* Poison: 3 damage per turn */
    if (u->status & STATUS_POISON) {
        unit_take_damage(id, 3);
        if (u->status_timer > 0) u->status_timer--;
        if (u->status_timer == 0) u->status &= ~STATUS_POISON;
    }

    /* Sleep: skip turn */
    if (u->status & STATUS_SLEEP) {
        u->state = USTATE_DONE;
        if (u->status_timer > 0) u->status_timer--;
        if (u->status_timer == 0) u->status &= ~STATUS_SLEEP;
        return;
    }

    /* Fort healing */
    u8 tile = tilemap_get_tile(u->x, u->y);
    if (tile == TERRAIN_FORT) {
        unit_heal(id, 5);
    }

    /* Geo panel effects */
    GeoEffect geo = terrain_get_geo_effect(u->x, u->y);
    if (geo == GEO_HEAL) {
        unit_heal(id, 5);
    } else if (geo == GEO_BURN) {
        unit_take_damage(id, 3);
    } else if (geo == GEO_BOOST) {
        u->status |= STATUS_BOOST;
    } else if (geo == GEO_WEAKEN) {
        u->status |= STATUS_BURN; /* reuse as weaken marker */
    }

    /* Clear turn-based statuses */
    if (u->status & STATUS_SHIELD) {
        u->status &= ~STATUS_SHIELD;
    }
    if (u->status & STATUS_BOOST) {
        /* Handled by effective stat calculation */
    }
}

/* Effective ATK with all modifiers */
s16 unit_eff_atk(s8 id) {
    Unit *u = unit_get(id);
    if (!u) return 0;

    s16 atk = (s16)u->atk;

    /* Boost status */
    if (u->status & STATUS_BOOST) atk += 3;

    /* CO Power */
    if (u->faction == FACTION_PLAYER) {
        atk += co_power_atk_bonus();
    }

    /* Support bonus at A rank */
    for (int i = 0; i < u->support_count; i++) {
        s8 sid = (s8)u->support_ids[i];
        Unit *partner = unit_get(sid);
        if (!partner) continue;
        /* Check if adjacent */
        if (MANHATTAN(u->x, u->y, partner->x, partner->y) <= 1) {
            u8 level = support_get_level(u->support_points[i]);
            if (level >= 2) atk += 1; /* B rank: +1 */
            if (level >= 3) atk += 1; /* A rank: +2 total */
        }
    }

    return atk;
}

/* Effective DEF with terrain, status, support */
s16 unit_eff_def(s8 id, u8 terrain_type) {
    Unit *u = unit_get(id);
    if (!u) return 0;

    s16 def = (s16)u->def;

    /* Terrain bonus */
    def += terrain_get_def_bonus((TerrainType)terrain_type);

    /* Shield Wall */
    if (u->status & STATUS_SHIELD) def += 5;

    /* CO Power */
    if (u->faction == FACTION_PLAYER) {
        def += co_power_def_bonus();
    }

    /* Support bonus */
    for (int i = 0; i < u->support_count; i++) {
        s8 sid = (s8)u->support_ids[i];
        Unit *partner = unit_get(sid);
        if (!partner) continue;
        if (MANHATTAN(u->x, u->y, partner->x, partner->y) <= 1) {
            u8 level = support_get_level(u->support_points[i]);
            if (level >= 2) def += 1;
            if (level >= 3) def += 1;
        }
    }

    return def;
}

/* Effective MOV with CO Power Rally */
u8 unit_eff_mov(s8 id) {
    Unit *u = unit_get(id);
    if (!u) return 0;

    u8 mov = u->mov;
    if (u->faction == FACTION_PLAYER) {
        mov += co_power_mov_bonus();
    }
    return MIN(mov, 8);
}

/* Render all unit sprites with health bars */
void unit_render_all(s16 cam_x, s16 cam_y) {
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (!u->active || u->state == USTATE_DEAD) continue;
        if (u->sprite_id < 0) continue;

        /* Smooth animation position */
        s16 target_px = (s16)TILE_TO_PX(u->x);
        s16 target_py = (s16)TILE_TO_PX(u->y);

        /* Animate toward target */
        s16 dx = target_px - u->anim_x;
        s16 dy = target_py - u->anim_y;
        if (ABS(dx) > 2) u->anim_x += (dx > 0) ? 2 : -2;
        else u->anim_x = target_px;
        if (ABS(dy) > 2) u->anim_y += (dy > 0) ? 2 : -2;
        else u->anim_y = target_py;

        /* Screen position */
        s16 sx = u->anim_x - cam_x;
        s16 sy = u->anim_y - cam_y;

        /* Offset for HUD */
        sy += HUD_HEIGHT;

        /* Culling */
        if (sx < -16 || sx > SCREEN_W + 16 || sy < -16 || sy > SCREEN_H + 16) {
            spr_hide(u->sprite_id);
            if (u->hp_bar_id >= 0) spr_hide(u->hp_bar_id);
            continue;
        }

        /* Dim done units */
        if (u->state == USTATE_DONE) {
            spr_set_tile(u->sprite_id, class_sprite_tile(u->class_id, u->faction), u->faction, 2);
        } else {
            spr_set_tile(u->sprite_id, class_sprite_tile(u->class_id, u->faction), u->faction, 1);
        }
        spr_set_size(u->sprite_id, OBJ_SIZE_16x16);
        spr_set_pos(u->sprite_id, sx, sy);
        spr_show(u->sprite_id);

        /* Health bar */
        if (u->hp_bar_id >= 0) {
            s16 bar_x = sx + 2;
            s16 bar_y = sy - 2;
            u16 tile_id = 120; /* HP bar tiles */
            if (u->hp == u->max_hp) {
                tile_id = 120; /* green */
            } else if (u->hp > u->max_hp / 2) {
                tile_id = 121; /* yellow */
            } else {
                tile_id = 122; /* red */
            }
            spr_set_tile(u->hp_bar_id, tile_id, 8, 0);
            spr_set_size(u->hp_bar_id, OBJ_SIZE_16x8);
            spr_set_pos(u->hp_bar_id, bar_x, bar_y);
            spr_show(u->hp_bar_id);
        }
    }
}