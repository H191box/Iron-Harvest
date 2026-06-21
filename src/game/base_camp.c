/*
 * Iron Harvest: Tactics — Base Camp Implementation (Stub)
 * Actual camp UI is in game_state.c for now
 */

#include "base_camp.h"

void base_camp_init(void) {
    /* Heal all player units */
    for (int i = 0; i < MAX_UNITS; i++) {
        extern Unit units[MAX_UNITS];
        if (units[i].active && units[i].faction == FACTION_PLAYER && units[i].state != USTATE_DEAD) {
            units[i].hp = units[i].max_hp;
            units[i].status = STATUS_NONE;
            units[i].status_timer = 0;
        }
    }
}

void base_camp_update(void) {
    /* Stub — handled in game_state */
}

void base_camp_render(void) {
    /* Stub — handled in game_state */
}