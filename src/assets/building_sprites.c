/*
 * Iron Harvest: Advance — Building Sprite Graphics
 * Buildings are 2×2 tile grids = 4 sprite tiles each
 */

#include "building_sprites.h"
#include "gba_header.h"
#include "gba_types.h"

static void bldg_px(u8 *t, u8 x, u8 y, u8 c) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) t[idx] = (t[idx] & 0x0F) | (c << 4);
    else       t[idx] = (t[idx] & 0xF0) | c;
}

static void write_bt(u16 *obj, u16 tid, u8 *d) {
    u16 *dst = obj + tid * 16;
    for (int i = 0; i < 16; i++) dst[i] = ((u16)d[i*2+1] << 8) | d[i*2];
}

static void draw_hq_sub(u8 *t, u8 sub) {
    for (int i = 0; i < 32; i++) t[i] = 0;
    /* HQ is a large industrial building */
    switch (sub) {
        case 0: /* top-left */
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, 1); bldg_px(t, x, 1, 1); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, 1); bldg_px(t, 1, y, 1); }
            /* Door */
            bldg_px(t, 5, 6, 6); bldg_px(t, 6, 6, 6);
            bldg_px(t, 5, 7, 6); bldg_px(t, 6, 7, 6);
            /* Windows */
            bldg_px(t, 3, 2, 5); bldg_px(t, 4, 2, 5);
            bldg_px(t, 3, 3, 5); bldg_px(t, 4, 3, 5);
            break;
        case 1: /* top-right */
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, 1); bldg_px(t, x, 1, 1); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 7, y, 1); bldg_px(t, 6, y, 1); }
            /* Chimney */
            bldg_px(t, 2, 0, 2); bldg_px(t, 3, 0, 2);
            bldg_px(t, 2, 1, 2); bldg_px(t, 3, 1, 2);
            /* Windows */
            bldg_px(t, 4, 3, 5); bldg_px(t, 5, 3, 5);
            bldg_px(t, 4, 4, 5); bldg_px(t, 5, 4, 5);
            break;
        case 2: /* bottom-left */
            for (int y = 6; y < 8; y++) for (int x = 0; x < 8; x++) bldg_px(t, x, y, 1);
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, 1); bldg_px(t, 1, y, 1); }
            /* Banner */
            bldg_px(t, 3, 2, 4); bldg_px(t, 3, 3, 4); bldg_px(t, 3, 4, 4);
            bldg_px(t, 4, 2, 4); bldg_px(t, 4, 3, 4); bldg_px(t, 4, 4, 4);
            break;
        case 3: /* bottom-right */
            for (int y = 6; y < 8; y++) for (int x = 0; x < 8; x++) bldg_px(t, x, y, 1);
            for (int y = 0; y < 8; y++) { bldg_px(t, 7, y, 1); bldg_px(t, 6, y, 1); }
            break;
    }
}

static void draw_barracks_sub(u8 *t, u8 sub) {
    for (int i = 0; i < 32; i++) t[i] = 0;
    /* Smaller military building */
    u8 walls = 1, trim = 4, window = 5;
    switch (sub) {
        case 0:
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, walls); bldg_px(t, x, 7, walls); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, walls); bldg_px(t, 7, y, walls); }
            bldg_px(t, 2, 2, window); bldg_px(t, 3, 2, window);
            bldg_px(t, 2, 3, window); bldg_px(t, 3, 3, window);
            bldg_px(t, 5, 2, window); bldg_px(t, 5, 3, window);
            break;
        case 1:
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, walls); bldg_px(t, x, 7, walls); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, walls); bldg_px(t, 7, y, walls); }
            /* Star emblem */
            bldg_px(t, 3, 3, trim); bldg_px(t, 4, 3, trim);
            bldg_px(t, 3, 4, trim); bldg_px(t, 4, 4, trim);
            bldg_px(t, 4, 2, trim); bldg_px(t, 3, 5, trim);
            break;
        case 2:
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, walls); bldg_px(t, x, 7, walls); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, walls); bldg_px(t, 7, y, walls); }
            /* Door */
            bldg_px(t, 3, 5, 6); bldg_px(t, 4, 5, 6);
            bldg_px(t, 3, 6, 6); bldg_px(t, 4, 6, 6);
            break;
        case 3:
            for (int x = 0; x < 8; x++) { bldg_px(t, x, 0, walls); bldg_px(t, x, 7, walls); }
            for (int y = 0; y < 8; y++) { bldg_px(t, 0, y, walls); bldg_px(t, 7, y, walls); }
            break;
    }
}

static void draw_factory_sub(u8 *t, u8 sub) {
    draw_barracks_sub(t, sub); /* Similar shape */
    /* Add smokestack on sub 1 */
    if (sub == 1) {
        bldg_px(t, 2, 0, 2); bldg_px(t, 3, 0, 2);
        bldg_px(t, 2, 1, 2); bldg_px(t, 3, 1, 2);
        bldg_px(t, 2, 2, 2); bldg_px(t, 3, 2, 2);
    }
    /* Larger door on sub 2 */
    if (sub == 2) {
        bldg_px(t, 2, 4, 6); bldg_px(t, 3, 4, 6); bldg_px(t, 4, 4, 6); bldg_px(t, 5, 4, 6);
        bldg_px(t, 2, 5, 6); bldg_px(t, 3, 5, 6); bldg_px(t, 4, 5, 6); bldg_px(t, 5, 5, 6);
        bldg_px(t, 2, 6, 6); bldg_px(t, 3, 6, 6); bldg_px(t, 4, 6, 6); bldg_px(t, 5, 6, 6);
    }
}

static void draw_turret(u8 *t) {
    for (int i = 0; i < 32; i++) t[i] = 0;
    /* Small turret: base + gun barrel */
    for (int x = 2; x < 6; x++) {
        bldg_px(t, x, 6, 1); bldg_px(t, x, 7, 1);
    }
    for (int x = 3; x < 5; x++) {
        bldg_px(t, x, 4, 2); bldg_px(t, x, 5, 2);
    }
    bldg_px(t, 4, 2, 3); bldg_px(t, 4, 3, 3); /* barrel */
    bldg_px(t, 3, 3, 4); bldg_px(t, 4, 3, 4); bldg_px(t, 5, 3, 4); /* turret top */
}

void building_sprites_load(void) {
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 tile[32];

    /* HQ — tiles 16-19 (4 sub-tiles) */
    for (int s = 0; s < 4; s++) {
        draw_hq_sub(tile, (u8)s);
        write_bt(obj, 16 + s, tile);
    }

    /* Barracks — tiles 20-23 */
    for (int s = 0; s < 4; s++) {
        draw_barracks_sub(tile, (u8)s);
        write_bt(obj, 20 + s, tile);
    }

    /* Factory — tiles 24-27 */
    for (int s = 0; s < 4; s++) {
        draw_factory_sub(tile, (u8)s);
        write_bt(obj, 24 + s, tile);
    }

    /* Turret — tile 28 (single 16×16 sprite = 4 sub-tiles, but we just use 1) */
    draw_turret(tile);
    write_bt(obj, 28, tile);
}