/*
 * Iron Harvest: Advance — AI Controller
 * Simple state machine AI for Solar Empire (enemy faction)
 */

#ifndef AI_CONTROLLER_H
#define AI_CONTROLLER_H

#include "gba_types.h"

typedef enum {
    AI_EASY = 0,
    AI_NORMAL,
    AI_HARD
} AIDifficulty;

/* AI phases */
typedef enum {
    AI_PHASE_EARLY = 0,     /* Build workers, harvest */
    AI_PHASE_MID,           /* Build barracks, train army */
    AI_PHASE_LATE,          /* Attack player base */
    AI_PHASE_DEFEND         /* Under attack, defend */
} AIPhase;

void ai_init(AIDifficulty diff);
void ai_update(void);

/* Get AI decision timer (for difficulty tuning) */
u16 ai_get_timer(void);

#endif /* AI_CONTROLLER_H */