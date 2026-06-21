/*
 * Iron Harvest: Advance — Combat System Implementation
 */

#include "combat.h"
#include "unit.h"
#include "building.h"

void combat_init(void) {
    /* Nothing to init — combat is stateless per-frame */
}

void combat_update_all(void) {
    /* Combat is handled in unit_update_all and building_update_all.
     * This function coordinates cross-system combat effects. */
    /* For now, just check for units that died and need cleanup */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get((s8)i);
        if (!u) continue;
        if (u->state == UNIT_DYING && u->death_timer == 0) {
            unit_destroy((s8)i);
        }
    }
}

void combat_resolve_attack(s8 attacker_id, s8 defender_id) {
    Unit *attacker = unit_get(attacker_id);
    Unit *defender = unit_get(defender_id);
    if (!attacker || !defender) return;

    s16 damage = (s16)attacker->atk - (s16)defender->def;
    if (damage < 1) damage = 1;

    unit_take_damage(defender_id, (u8)damage);
}

u8 combat_check_victory(void) {
    /* Player loses if HQ destroyed */
    Building *player_hq = building_get_hq(FACTION_PLAYER);
    if (!player_hq || !player_hq->active) return 2;

    /* Enemy loses if HQ destroyed */
    Building *enemy_hq = building_get_hq(FACTION_ENEMY);
    if (!enemy_hq || !enemy_hq->active) return 1;

    return 0; /* game ongoing */
}