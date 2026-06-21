/*
 * Iron Harvest: Tactics — Enemy AI
 * Simple state machine: evaluate each enemy, pick best action
 */

#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "gba_types.h"

/* AI difficulty */
typedef enum {
    AI_EASY = 0,
    AI_NORMAL,
    AI_HARD
} AIDifficulty;

/* Initialize AI */
void enemy_ai_init(AIDifficulty diff);

/* Process one enemy unit's turn.
 * Returns TRUE when all enemies have acted. */
bool enemy_ai_step(void);

/* Check if AI is currently processing */
bool enemy_ai_active(void);

/* Reset AI for new enemy phase */
void enemy_ai_start_phase(void);

#endif /* ENEMY_AI_H */