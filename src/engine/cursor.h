/*
 * Iron Harvest: Advance — Cursor System
 * Tile-aligned selection cursor with different states
 */

#ifndef CURSOR_H
#define CURSOR_H

#include "gba_types.h"

/* Cursor visual states */
typedef enum {
    CURSOR_SELECT = 0,  /* Yellow — selection mode */
    CURSOR_MOVE,        /* Blue — movement mode */
    CURSOR_ATTACK,      /* Red — attack mode */
    CURSOR_BUILD,       /* Green — building placement */
    CURSOR_STATES
} CursorState;

/* Initialize cursor */
void cursor_init(void);

/* Move cursor by (dx, dy) tiles */
void cursor_move(s8 dx, s8 dy);

/* Set cursor state (changes color) */
void cursor_set_state(CursorState state);

/* Get cursor tile position */
void cursor_get_pos(u8 *x, u8 *y);

/* Set cursor position directly */
void cursor_set_pos(u8 x, u8 y);

/* Update cursor (blink animation) */
void cursor_update(void);

/* Render cursor sprite */
void cursor_render(void);

/* Get current cursor state */
CursorState cursor_get_state(void);

#endif /* CURSOR_H */