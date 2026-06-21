/*
 * Iron Harvest: Tactics — Combat System Implementation
 */

#include "combat.h"
#include "unit.h"
#include "terrain.h"
#include "weapon_triangle.h"
#include "support.h"
#include "co_power.h"
#include "level_up.h"
#include "tilemap.h"
#include "inventory.h"

static u16 combat_rng ALIGN4 = 98765;

/* Simple RNG for combat variance */
static s8 combat_rand_range(s8 lo, s8 hi) {
    combat_rng ^= combat_rng << 7;
    combat_rng ^= combat_rng >> 9;
    combat_rng ^= combat_rng << 8;
    return lo + (s8)((combat_rng & 0xFF) % (u8)(hi - lo + 1));
}

CombatForecast combat_forecast(s8 atk_id, s8 def_id) {
    CombatForecast fc;
    fc.atk_damage = 0;
    fc.def_damage = 0;
    fc.atk_hit = 100;
    fc.def_hit = 100;
    fc.atk_crit = CRIT_BASE_CHANCE;
    fc.weapon_adv = 0;
    fc.can_counter = FALSE;

    Unit *atk = unit_get(atk_id);
    Unit *def = unit_get(def_id);
    if (!atk || !def) return fc;

    /* Terrain */
    u8 def_terrain = tilemap_get_tile(def->x, def->y);
    u8 atk_terrain = tilemap_get_tile(atk->x, atk->y);

    /* Effective stats */
    s16 eff_atk = unit_eff_atk(atk_id);
    s16 eff_def = unit_eff_def(def_id, def_terrain);

    /* Weapon triangle */
    fc.weapon_adv = weapon_triangle_check(atk->weapon, def->weapon);
    eff_atk += (s16)fc.weapon_adv * WEAPON_TRIANGLE_BONUS;

    /* Item ATK bonus */
    if (atk->item_id >= 0) {
        const ItemDef *idef = item_get((ItemID)atk->item_id);
        eff_atk += (s16)idef->atk_bonus;
    }

    /* Cover reduces ranged damage */
    bool ranged = (MANHATTAN(atk->x, atk->y, def->x, def->y) > 1);
    if (ranged && terrain_has_cover((TerrainType)def_terrain)) {
        eff_atk /= 2;
    }

    /* Boost/weaken geo panels */
    if (atk->status & STATUS_BURN) eff_atk /= 2;

    /* Calculate damage: ATK - DEF/2 + random(-2, 2) */
    fc.atk_damage = eff_atk - eff_def / 2 + combat_rand_range(-2, 2);
    if (fc.atk_damage < 1) fc.atk_damage = 1;

    /* Support crit bonus */
    /* (simplified — would check adjacent supports) */

    /* Can defender counter? */
    s16 dist = (s16)MANHATTAN(atk->x, atk->y, def->x, def->y);
    if (dist <= (s16)def->rng && def->state != USTATE_DEAD) {
        fc.can_counter = TRUE;

        /* Counter damage: same formula but 50% */
        s16 cnt_atk = unit_eff_atk(def_id);
        s16 cnt_def = unit_eff_def(atk_id, atk_terrain);
        s8 cnt_tri = weapon_triangle_check(def->weapon, atk->weapon);
        cnt_atk += (s16)cnt_tri * WEAPON_TRIANGLE_BONUS;

        if (ranged && terrain_has_cover((TerrainType)atk_terrain)) {
            cnt_atk /= 2;
        }

        fc.def_damage = (cnt_atk - cnt_def / 2 + combat_rand_range(-2, 2)) * COUNTER_DAMAGE_MULT / 100;
        if (fc.def_damage < 1) fc.def_damage = 1;
    }

    return fc;
}

void combat_resolve(s8 atk_id, s8 def_id) {
    Unit *atk = unit_get(atk_id);
    Unit *def = unit_get(def_id);
    if (!atk || !def) return;

    /* Get forecast */
    CombatForecast fc = combat_forecast(atk_id, def_id);

    /* Apply attacker damage */
    bool killed = unit_take_damage(def_id, fc.atk_damage);

    /* Mark attacker as done */
    atk->has_acted = TRUE;
    atk->state = USTATE_DONE;

    /* Charge CO Power */
    u8 charge = (u8)(fc.atk_damage / 3);
    if (charge > 0 && atk->faction == FACTION_PLAYER) {
        co_power_charge(charge);
    }

    /* Counter-attack */
    if (!killed && fc.can_counter) {
        unit_take_damage(atk_id, fc.def_damage);

        /* Charge from taking damage */
        if (def->faction == FACTION_PLAYER) {
            co_power_charge((u8)(fc.def_damage / 4));
        }
    }

    /* XP for attacker if defender survives or dies */
    if (atk->faction == FACTION_PLAYER) {
        u16 xp = 10 + (u16)def->level * 5;
        if (killed) xp += 20;
        level_up_check(atk_id, xp);
    }

    /* Support points: if any ally is adjacent to attacker, gain 1 point */
    /* (simplified) */
}

/* Access the units pool from unit.c */
extern Unit units[MAX_UNITS];

u8 combat_check_victory(void) {
    /* Player loses if commander (Kira) is dead */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (u->active && u->is_commander && u->state == USTATE_DEAD) {
            return 2; /* Player loses */
        }
    }

    /* Player wins if all enemies dead */
    if (unit_count_faction(FACTION_ENEMY) == 0) {
        return 1; /* Player wins */
    }

    /* Check if player unit is on enemy HQ */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = &units[i];
        if (u->active && u->faction == FACTION_PLAYER && u->state != USTATE_DEAD) {
            u8 tile = tilemap_get_tile(u->x, u->y);
            if (tile == TERRAIN_HQ) {
                /* Check if this is the ENEMY HQ (simplified: top-right area) */
                if (u->x >= MAP_WIDTH - 3 && u->y <= 2) {
                    return 1;
                }
            }
        }
    }

    return 0; /* Ongoing */
}

void combat_init(void) {
    combat_rng = 98765;
}