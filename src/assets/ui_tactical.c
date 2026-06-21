/*
 * Iron Harvest: Tactics — Tactical UI Sprite Implementation
 * Cursor at OBJ tile 44-47 (4 sub-tiles for 16×16)
 */

#include "ui_tactical.h"
#include "gba_header.h"
#include "gba_types.h"

static void upx(u8 *t, u8 x, u8 y, u8 c) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) t[idx] = (t[idx] & 0x0F) | (c << 4);
    else       t[idx] = (t[idx] & 0xF0) | c;
}

static void write_ut(u16 *obj, u16 tid, u8 *d) {
    u16 *dst = obj + tid * 16;
    for (int i = 0; i < 16; i++) dst[i] = ((u16)d[i*2+1] << 8) | d[i*2];
}

static void draw_cursor_border(u8 *t, u8 sub) {
    for (int i = 0; i < 32; i++) t[i] = 0;
    /* Draw L-shaped border in color 1 */
    switch (sub) {
        case 0: /* top-left */
            for (int x = 0; x < 7; x++) upx(t, x, 0, 1);
            for (int y = 0; y < 7; y++) upx(t, 0, y, 1);
            break;
        case 1: /* top-right */
            for (int x = 1; x < 8; x++) upx(t, x, 0, 1);
            for (int y = 0; y < 7; y++) upx(t, 7, y, 1);
            break;
        case 2: /* bottom-left */
            for (int x = 0; x < 7; x++) upx(t, x, 7, 1);
            for (int y = 1; y < 8; y++) upx(t, 0, y, 1);
            break;
        case 3: /* bottom-right */
            for (int x = 1; x < 8; x++) upx(t, x, 7, 1);
            for (int y = 1; y < 8; y++) upx(t, 7, y, 1);
            break;
    }
}

void ui_tactical_load(void) {
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 tile[32];

    /* Cursor: 4 sub-tiles at OBJ 44-47 */
    for (int s = 0; s < 4; s++) {
        draw_cursor_border(tile, (u8)s);
        write_ut(obj, 44 + s, tile);
    }
}