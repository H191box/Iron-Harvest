/*
 * Iron Harvest: Advance — UI Sprite Graphics
 * Cursor sprites for all 4 states, minimap tiles for BG3
 */

#include "ui_sprites.h"
#include "gba_header.h"
#include "gba_types.h"

static void ui_px(u8 *t, u8 x, u8 y, u8 c) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) t[idx] = (t[idx] & 0x0F) | (c << 4);
    else       t[idx] = (t[idx] & 0xF0) | c;
}

static void write_ut(u16 *obj, u16 tid, u8 *d) {
    u16 *dst = obj + tid * 16;
    for (int i = 0; i < 16; i++) dst[i] = ((u16)d[i*2+1] << 8) | d[i*2];
}

/* Draw cursor tile (8×8 portion of 16×16) */
static void draw_cursor(u8 *t, u8 sub) {
    for (int i = 0; i < 32; i++) t[i] = 0;

    /* Draw border in color 1 */
    switch (sub) {
        case 0: /* top-left */
            for (int x = 0; x < 7; x++) ui_px(t, x, 0, 1);
            for (int y = 0; y < 7; y++) ui_px(t, 0, y, 1);
            break;
        case 1: /* top-right */
            for (int x = 1; x < 8; x++) ui_px(t, x, 0, 1);
            for (int y = 0; y < 7; y++) ui_px(t, 7, y, 1);
            break;
        case 2: /* bottom-left */
            for (int x = 0; x < 7; x++) ui_px(t, x, 7, 1);
            for (int y = 1; y < 8; y++) ui_px(t, 0, y, 1);
            break;
        case 3: /* bottom-right */
            for (int x = 1; x < 8; x++) ui_px(t, x, 7, 1);
            for (int y = 1; y < 8; y++) ui_px(t, 7, y, 1);
            break;
    }
}

/* Draw minimap background tiles to BG3 CharBase 3 (after font) */
static void load_minimap_bg_tiles(void) {
    u16 *cb = BG_CHARBLOCK(3);
    /* Minimap tiles start at tile 96 in CharBase 3 */
    u16 base = 96;

    /* Tile 0: black (void/wall) */
    for (int i = 0; i < 16; i++) cb[base * 16 + i] = 0x0000;
    /* Use palette 3 for minimap */

    /* Tile 1: green (grass) — solid fill with palette 3 color 1 */
    u16 green = 0x1111;
    for (int i = 0; i < 16; i++) cb[(base+1) * 16 + i] = green;

    /* Tile 2: brown (dirt) */
    u16 brown = 0x2222;
    for (int i = 0; i < 16; i++) cb[(base+2) * 16 + i] = brown;

    /* Tile 3: blue (water) */
    u16 blue = 0x3333;
    for (int i = 0; i < 16; i++) cb[(base+3) * 16 + i] = blue;

    /* Tile 4: gray (iron) */
    u16 gray = 0x4444;
    for (int i = 0; i < 16; i++) cb[(base+4) * 16 + i] = gray;

    /* Tile 5: white (building/viewport) */
    u16 white = 0x5555;
    for (int i = 0; i < 16; i++) cb[(base+5) * 16 + i] = white;

    /* Tile 6: bright green (friendly unit) */
    u16 bgreen = 0x6666;
    for (int i = 0; i < 16; i++) cb[(base+6) * 16 + i] = bgreen;

    /* Tile 7: bright red (enemy unit) */
    u16 red = 0x7777;
    for (int i = 0; i < 16; i++) cb[(base+7) * 16 + i] = red;
}

void ui_sprites_load(void) {
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 tile[32];

    /* Cursor sprites: 4 states × 4 sub-tiles = 16 tiles starting at tile 32 */
    /* State 0: Select (yellow) — tiles 32-35 */
    for (int s = 0; s < 4; s++) {
        draw_cursor(tile, (u8)s);
        write_ut(obj, 32 + s, tile);
    }

    /* State 1: Move (blue) — tiles 36-39 */
    for (int s = 0; s < 4; s++) {
        draw_cursor(tile, (u8)s);
        write_ut(obj, 36 + s, tile);
    }

    /* State 2: Attack (red) — tiles 40-43 */
    for (int s = 0; s < 4; s++) {
        draw_cursor(tile, (u8)s);
        write_ut(obj, 40 + s, tile);
    }

    /* State 3: Build (green) — tiles 44-47 */
    for (int s = 0; s < 4; s++) {
        draw_cursor(tile, (u8)s);
        write_ut(obj, 44 + s, tile);
    }

    /* Load minimap BG tiles */
    load_minimap_bg_tiles();
}