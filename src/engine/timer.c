/*
 * Iron Harvest: Advance — Timer Implementation
 */

#include "timer.h"
#include "gba_header.h"

/* Simple game tick counter — incremented once per frame */
static u32 game_ticks ALIGN4 = 0;

void timer_init(void) {
    game_ticks = 0;
    /* We use a frame-based tick instead of hardware cascade
     * to keep things simple and predictable */
}

u16 timer_get_seconds(void) {
    /* ~60 FPS assumption */
    return (u16)(game_ticks / 60);
}

u32 timer_get_ticks(void) {
    return game_ticks;
}

void timer_tick_update(void) {
    game_ticks++;
}

u32 timer_get_game_ticks(void) {
    return game_ticks;
}