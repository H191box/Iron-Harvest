/*
 * Iron Harvest: Tactics — Battle System
 * Main battle flow manager: init, phases, turn management
 */

#ifndef BATTLE_SYSTEM_H
#define BATTLE_SYSTEM_H

#include "gba_types.h"

/* Battle states */
typedef enum {
    BATTLE_INIT = 0,
    BATTLE_PLAYER_PHASE,
    BATTLE_SELECT_UNIT,
    BATTLE_SHOW_MOVE_RANGE,
    BATTLE_UNIT_MOVING,
    BATTLE_SHOW_ATTACK_RANGE,
    BATTLE_SELECT_TARGET,
    BATTLE_SHOW_ACTION_MENU,
    BATTLE_COMBAT_ANIM,
    BATTLE_ENEMY_PHASE,
    BATTLE_ENEMY_STEP,
    BATTLE_CO_POWER,
    BATTLE_TURN_START,
    BATTLE_VICTORY,
    BATTLE_DEFEAT,
    BATTLE_FORECAST
} BattleState;

/* Action menu items */
typedef enum {
    ACTION_ATTACK = 0,
    ACTION_WAIT,
    ACTION_ITEM,
    ACTION_SPECIAL,
    ACTION_CO_POWER,
    ACTION_END_TURN,
    ACTION_CANCEL,
    ACTION_COUNT
} ActionID;

/* Initialize battle system */
void battle_init(u8 chapter_id);

/* Main battle update */
void battle_update(void);

/* Main battle render */
void battle_render(void);

/* Get current battle state */
BattleState battle_get_state(void);

/* Get/set selected unit */
s8 battle_get_selected(void);
void battle_set_selected(s8 id);

/* Handle combat animation completion */
void battle_combat_done(void);

/* Get turn number */
u8 battle_get_turn(void);

/* End player turn manually */
void battle_end_player_turn(void);

#endif /* BATTLE_SYSTEM_H