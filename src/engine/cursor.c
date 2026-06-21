/*
 * Iron Harvest: Advance — Cursor Implementation
 */

#include "cursor.h"
#include "gba_header.h"
#include "sprite_manager.h"
#include "system.h"
#include "tilemap.h"

static s16 cursor_x ALIGN4 = 5;  /* tile X */
static s16 cursor_y ALIGN4 = 5;  /* tile Y */
static CursorState cursor_state ALIGN4 = CURSOR_SELECT;
static s8 cursor_sprite ALIGN4 = -1;
static s8 cursor_spr2 ALIGN4 = -1;  /* second sprite for 32x32 or bottom half */

/* Tile IDs for cursor colors (in OBJ charbase) */
/* Cursor tiles are generated in ui_sprites.c starting at tile 32 */
#define CURSOR_TILE_SELECT 32  /* yellow */
#define CURSOR_TILE_MOVE   36  /* blue */
#define CURSOR_TILE_ATTACK 40  /* red */
#define CURSOR_TILE_BUILD  44  /* green */

/* Cursor palette IDs per state */
static const u8 cursor_palettes[CURSOR_STATES] = { 8, 9, 10, 11 };

void cursor_init(void) {
    cursor_x = 5;
    cursor_y = 5;
    cursor_state = CURSOR_SELECT;
    cursor_sprite = spr_alloc();
    if (cursor_sprite < 0) return;
    /* 16x16 sprite */
    spr_set_tile(cursor_sprite, CURSOR_TILE_SELECT, cursor_palettes[CURSOR_SELECT], 0);
    spr_set_pos(cursor_sprite, TILE_TO_PX(cursor_x), TILE_TO_PX(cursor_y));
    spr_set_size(cursor_sprite, OBJ_SIZE_16x16);
    spr_show(cursor_sprite);
}

void cursor_move(s8 dx, s8 dy) {
    cursor_x += dx;
    cursor_y += dy;
    /* Clamp to map bounds */
    cursor_x = CLAMP(cursor_x, 0, MAP_WIDTH - 1);
    cursor_y = CLAMP(cursor_y, 0, MAP_HEIGHT - 1);
}

void cursor_set_state(CursorState state) {
    cursor_state = CLAMP(state, 0, CURSOR_STATES - 1);
}

void cursor_get_pos(u8 *x, u8 *y) {
    *x = (u8)cursor_x;
    *y = (u8)cursor_y;
}

void cursor_set_pos(u8 x, u8 y) {
    cursor_x = CLAMP(x, 0, MAP_WIDTH - 1);
    cursor_y = CLAMP(y, 0, MAP_HEIGHT - 1);
}

CursorState cursor_get_state(void) {
    return cursor_state;
}

void cursor_update(void) {
    /* Nothing dynamic needed beyond position */
}

void cursor_render(void) {
    if (cursor_sprite < 0) return;

    /* Blink effect: toggle visibility every 15 frames */
    u32 frame = sys_get_frame();
    bool visible = (frame % 30) < 22; /* on for 22 frames, off for 8 */

    /* Tile ID based on state */
    u16 tile_base = 0;
    switch (cursor_state) {
        case CURSOR_SELECT: tile_base = CURSOR_TILE_SELECT; break;
        case CURSOR_MOVE:   tile_base = CURSOR_TILE_MOVE;   break;
        case CURSOR_ATTACK: tile_base = CURSOR_TILE_ATTACK;  break;
        case CURSOR_BUILD:  tile_base = CURSOR_TILE_BUILD;   break;
        default: tile_base = CURSOR_TILE_SELECT; break;
    }

    if (visible) {
        spr_set_tile(cursor_sprite, tile_base, cursor_palettes[cursor_state], 0);
        spr_show(cursor_sprite);
    } else {
        spr_hide(cursor_sprite);
    }

    spr_set_pos(cursor_sprite, TILE_TO_PX(cursor_x), TILE_TO_PX(cursor_y));
}