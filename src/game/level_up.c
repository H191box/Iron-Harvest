/*
 * Iron Harvest: Tactics — Level Up Implementation
 */

#include "level_up.h"
#include "unit.h"
#include "class_data.h"
#include "gba_types.h"

u16 level_xp_needed(u8 level) {
    /* Simple formula: 20 + level * 10 */
    return (u16)(20 + (u16)level * 10);
}

bool level_up_check(s8 unit_id, u16 xp_gained) {
    Unit *u = unit_get(unit_id);
    if (!u || u->state == USTATE_DEAD) return FALSE;

    u->xp += xp_gained;
    bool leveled = FALSE;

    while (u->xp >= level_xp_needed(u->level)) {
        u->xp -= level_xp_needed(u->level);
        u->level++;

        const ClassDef *cd = class_get(u->class_id);

        /* Semi-random growth (Fire Emblem style) */
        u16 rng_val = (u16)(u->level * 17 + unit_id * 31 + u->xp);

        /* HP: always increases by at least 1 */
        u8 hp_gain = 1;
        if ((rng_val & 0xFF) < cd->grow_hp * 10) hp_gain += 2;
        u->max_hp += hp_gain;

        /* ATK */
        rng_val = rng_val * 1103515245 + 12345;
        if ((rng_val & 0xFF) < cd->grow_atk * 10) u->atk++;

        /* DEF */
        rng_val = rng_val * 1103515245 + 12345;
        if ((rng_val & 0xFF) < cd->grow_def * 10) u->def++;

        /* Heal to full on level up */
        u->hp = u->max_hp;

        leveled = TRUE;

        if (u->level >= 20) break; /* Max level */
    }

    return leveled;
}