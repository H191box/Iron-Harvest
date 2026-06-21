/*
 * Iron Harvest: Tactics — Cursor System
 * Tile-aligned selection cursor for tactical grid
 */

#ifndef CURSOR_H
#define CURSOR_H

#include "gba_types.h"

/* Cursor visual states */
typedef enum {
    CURSOR_SELECT = 0,  /* Yellow — unit selection */
    CURSOR_MOVE,        /* Blue — movement mode */
    CURSOR_ATTACK,      /* Red — attack mode */
    CURSOR_STATES
} CursorState;

void cursor_init(void);
void cursor_move(s8 dx, s8 dy);
void cursor_set_state(CursorState state);
CursorState cursor_get_state(void);
void cursor_get_pos(u8 *x, u8 *y);
void cursor_set_pos(u8 x, u8 y);
void cursor_update(void);
void cursor_render(s16 cam_x, s16 cam_y);

#endif /* CURSOR_H */