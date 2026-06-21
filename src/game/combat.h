/*
 * Iron Harvest: Advance — Combat System
 * Handles all damage resolution, death, and attack coordination
 */

#ifndef COMBAT_H
#define COMBAT_H

#include "gba_types.h"

/* Initialize combat system */
void combat_init(void);

/* Main combat update — handles all unit-unit and turret-unit combat */
void combat_update_all(void);

/* Resolve a single attack: attacker unit -> defender unit */
void combat_resolve_attack(s8 attacker_id, s8 defender_id);

/* Check win/lose conditions: returns 0=ongoing, 1=player wins, 2=enemy wins */
u8 combat_check_victory(void);

#endif /* COMBAT_H */