/*
 * Iron Harvest: Tactics — Cursor Implementation
 */

#include "cursor.h"
#include "gba_header.h"
#include "sprite_manager.h"
#include "system.h"

static s16 cursor_x ALIGN4 = 5;
static s16 cursor_y ALIGN4 = 5;
static CursorState cursor_state ALIGN4 = CURSOR_SELECT;
static s8 cursor_sprite ALIGN4 = -1;

/* Cursor uses tile 44 in OBJ VRAM (after unit sprites), palettes 8-10 */
#define CURSOR_TILE_BASE 44
static const u8 cursor_palettes[CURSOR_STATES] = { 8, 9, 10 };

void cursor_init(void) {
    cursor_x = 5;
    cursor_y = 5;
    cursor_state = CURSOR_SELECT;
    cursor_sprite = spr_alloc();
    if (cursor_sprite < 0) return;
    spr_set_tile(cursor_sprite, CURSOR_TILE_BASE, cursor_palettes[CURSOR_SELECT], 0);
    spr_set_size(cursor_sprite, OBJ_SIZE_16x16);
    spr_set_pos(cursor_sprite, TILE_TO_PX((u8)cursor_x), TILE_TO_PX((u8)cursor_y));
    spr_show(cursor_sprite);
}

void cursor_move(s8 dx, s8 dy) {
    cursor_x += dx;
    cursor_y += dy;
    cursor_x = CLAMP(cursor_x, 0, MAP_WIDTH - 1);
    cursor_y = CLAMP(cursor_y, 0, MAP_HEIGHT - 1);
}

void cursor_set_state(CursorState state) {
    cursor_state = CLAMP(state, 0, CURSOR_STATES - 1);
}

CursorState cursor_get_state(void) {
    return cursor_state;
}

void cursor_get_pos(u8 *x, u8 *y) {
    *x = (u8)cursor_x;
    *y = (u8)cursor_y;
}

void cursor_set_pos(u8 x, u8 y) {
    cursor_x = CLAMP(x, 0, MAP_WIDTH - 1);
    cursor_y = CLAMP(y, 0, MAP_HEIGHT - 1);
}

void cursor_update(void) {
    /* Nothing frame-dependent */
}

void cursor_render(s16 cam_x, s16 cam_y) {
    if (cursor_sprite < 0) return;

    u32 frame = sys_get_frame();
    bool visible = (frame % 30) < 22;

    u8 pal = cursor_palettes[cursor_state];
    u16 tile_id = CURSOR_TILE_BASE;

    if (visible) {
        spr_set_tile(cursor_sprite, tile_id, pal, 0);
        spr_show(cursor_sprite);
    } else {
        spr_hide(cursor_sprite);
    }

    s16 sx = TILE_TO_PX((u8)cursor_x) - cam_x;
    s16 sy = TILE_TO_PX((u8)cursor_y) - cam_y + HUD_HEIGHT;
    spr_set_pos(cursor_sprite, sx, sy);
}