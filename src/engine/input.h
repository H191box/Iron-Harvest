/*
 * Iron Harvest: Advance — Input System
 * Keypad polling with edge detection (pressed, just_pressed, released)
 */

#ifndef INPUT_H
#define INPUT_H

#include "gba_types.h"

/* Initialize input system */
void input_init(void);

/* Poll current keypad state — call once per frame */
void input_update(void);

/* Current key state */
u16 input_pressed(void);      /* held down this frame */
u16 input_just_pressed(void); /* just went down this frame */
u16 input_released(void);     /* just went up this frame */

/* Key repeat for cursor movement (after initial delay) */
u16 input_repeat(void);

/* Individual key helpers */
#define INPUT_A      input_just_pressed() & KEY_A
#define INPUT_B      input_just_pressed() & KEY_B
#define INPUT_START  input_just_pressed() & KEY_START
#define INPUT_SELECT input_just_pressed() & KEY_SELECT
#define INPUT_L      input_just_pressed() & KEY_L
#define INPUT_R      input_just_pressed() & KEY_R
#define INPUT_UP     (input_pressed() & KEY_UP) || (input_repeat() & KEY_UP)
#define INPUT_DOWN   (input_pressed() & KEY_DOWN) || (input_repeat() & KEY_DOWN)
#define INPUT_LEFT   (input_pressed() & KEY_LEFT) || (input_repeat() & KEY_LEFT)
#define INPUT_RIGHT  (input_pressed() & KEY_RIGHT) || (input_repeat() & KEY_RIGHT)

#endif /* INPUT_H */