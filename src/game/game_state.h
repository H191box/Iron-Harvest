/*
 * Iron Harvest: Tactics — Game State Machine
 */

#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "gba_types.h"

typedef enum {
    STATE_TITLE = 0,
    STATE_BASE_CAMP,
    STATE_BATTLE,
    STATE_CHAPTER_INTRO,
    STATE_SUPPORT_CONVO,
    STATE_SHOP,
    STATE_SAVE_LOAD,
    STATE_GAME_OVER
} GameState;

void game_state_init(void);
GameState game_state_get(void);
void game_state_update(void);
void game_state_render(void);
void game_start_battle(u8 chapter_id);
void game_return_to_camp(void);

#endif /* GAME_STATE_H