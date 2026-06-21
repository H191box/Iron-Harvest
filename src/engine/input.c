/*
 * Iron Harvest: Advance — Input System Implementation
 */

#include "input.h"
#include "gba_header.h"

/* Key states */
static u16 current_keys ALIGN4 = 0;
static u16 previous_keys ALIGN4 = 0;

/* Key repeat state */
static u16 held_keys ALIGN4 = 0;
static u16 repeat_timer ALIGN4 = 0;
#define REPEAT_DELAY 20   /* frames before first repeat */
#define REPEAT_RATE  5    /* frames between repeats */

void input_init(void) {
    current_keys = 0;
    previous_keys = 0;
    held_keys = 0;
    repeat_timer = 0;
}

void input_update(void) {
    previous_keys = current_keys;
    /* GBA keypad is active-low */
    current_keys = ~REG_KEYINPUT & 0x3FF;

    /* Update repeat timer */
    u16 just = current_keys & ~previous_keys;
    u16 still = current_keys & previous_keys;

    if (just) {
        /* New key press — reset repeat timer */
        held_keys = current_keys;
        repeat_timer = 0;
    } else if (still) {
        /* Key still held */
        repeat_timer++;
    } else {
        /* Key released */
        held_keys &= ~previous_keys;
        repeat_timer = 0;
    }
}

u16 input_pressed(void) {
    return current_keys;
}

u16 input_just_pressed(void) {
    return current_keys & ~previous_keys;
}

u16 input_released(void) {
    return ~current_keys & previous_keys;
}

u16 input_repeat(void) {
    u16 repeat = 0;
    if (held_keys && repeat_timer >= REPEAT_DELAY) {
        u16 rate = REPEAT_RATE;
        if ((repeat_timer - REPEAT_DELAY) % rate == 0) {
            repeat = held_keys & 0xF0; /* only D-pad directions */
        }
    }
    return repeat;
}