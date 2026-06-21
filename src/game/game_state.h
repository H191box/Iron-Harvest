/*
 * Iron Harvest: Advance — Game State Machine
 */

#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "gba_types.h"

typedef enum {
    STATE_TITLE = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER_WIN,
    STATE_GAME_OVER_LOSE
} GameState;

void game_state_init(void);

/* Get current state */
GameState game_state_get(void);

/* Main game loop function — call each frame */
void game_state_update(void);

/* Render current state */
void game_state_render(void);

/* Start a new game on the given map (0 = Iron Valley, 1 = Fortress) */
void game_start_new(u8 map_id);

/* Handle all input for current state */
void game_state_handle_input(void);

#endif /* GAME_STATE_H */