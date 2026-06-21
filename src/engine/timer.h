/*
 * Iron Harvest: Advance — Timer Utilities
 * Hardware timers for game tick counting and time tracking
 */

#ifndef TIMER_H
#define TIMER_H

#include "gba_types.h"

/* Initialize game timer (cascade TMR0+TMR1 for milliseconds) */
void timer_init(void);

/* Get game time in seconds (approximate) */
u16 timer_get_seconds(void);

/* Get raw tick counter */
u32 timer_get_ticks(void);

/* Simple frame-based game tick (used instead of hardware timer for simplicity) */
void timer_tick_update(void);
u32 timer_get_game_ticks(void);

#endif /* TIMER_H */