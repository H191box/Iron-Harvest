/*
 * Iron Harvest: Advance — Unit Sprite Graphics Implementation
 * Generates simple geometric unit sprites at runtime
 */

#include "unit_sprites.h"
#include "gba_header.h"
#include "gba_types.h"

/* Helper: set pixel in 8×8 4bpp sprite tile */
static void spr_px(u8 *tile, u8 x, u8 y, u8 color) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) {
        tile[idx] = (tile[idx] & 0x0F) | (color << 4);
    } else {
        tile[idx] = (tile[idx] & 0xF0) | color;
    }
}

/* Write 8×8 tile to OBJ VRAM */
static void write_spr_tile(u16 *obj_vram, u16 tile_id, u8 *data) {
    u16 *dst = obj_vram + tile_id * 16;
    for (int i = 0; i < 16; i++) {
        dst[i] = ((u16)data[i * 2 + 1] << 8) | data[i * 2];
    }
}

/* Draw a simple humanoid figure (soldier-like) */
static void draw_soldier(u8 *t) {
    for (int i = 0; i < 32; i++) t[i] = 0; /* clear */
    /* Head */
    spr_px(t, 3, 0, 1); spr_px(t, 4, 0, 1);
    spr_px(t, 3, 1, 1); spr_px(t, 4, 1, 1);
    /* Body */
    spr_px(t, 3, 2, 2); spr_px(t, 4, 2, 2);
    spr_px(t, 2, 3, 2); spr_px(t, 3, 3, 1); spr_px(t, 4, 3, 1); spr_px(t, 5, 3, 2);
    spr_px(t, 2, 4, 2); spr_px(t, 3, 4, 1); spr_px(t, 4, 4, 1); spr_px(t, 5, 4, 2);
    /* Arms */
    spr_px(t, 1, 3, 4); spr_px(t, 1, 4, 4);
    spr_px(t, 6, 3, 4); spr_px(t, 6, 4, 4);
    /* Legs */
    spr_px(t, 3, 5, 3); spr_px(t, 4, 5, 3);
    spr_px(t, 2, 6, 3); spr_px(t, 5, 6, 3);
    spr_px(t, 2, 7, 3); spr_px(t, 5, 7, 3);
}

/* Draw a worker with pickaxe */
static void draw_worker(u8 *t) {
    draw_soldier(t); /* base body */
    /* Brown overalls */
    spr_px(t, 2, 4, 7); spr_px(t, 3, 4, 7); spr_px(t, 4, 4, 7); spr_px(t, 5, 4, 7);
    spr_px(t, 3, 5, 7); spr_px(t, 4, 5, 7);
    /* Pickaxe */
    spr_px(t, 7, 0, 8); spr_px(t, 7, 1, 8); spr_px(t, 7, 2, 8);
    spr_px(t, 6, 0, 9);
}

/* Draw heavy gunner — larger weapon */
static void draw_heavy(u8 *t) {
    draw_soldier(t);
    /* Bigger gun */
    spr_px(t, 6, 2, 9); spr_px(t, 7, 2, 9);
    spr_px(t, 6, 3, 9); spr_px(t, 7, 3, 9);
    spr_px(t, 6, 4, 9);
    /* Heavier body */
    spr_px(t, 2, 2, 2); spr_px(t, 5, 2, 2);
}

/* Draw tank — 32×32 (4 tiles) */
static void draw_tank_tile(u8 *t, u8 sub) {
    for (int i = 0; i < 32; i++) t[i] = 0;

    u8 ox = (sub & 1) * 8; /* x offset within 16x16 */
    u8 oy = (sub >> 1) * 8;

    /* Treads */
    if (sub == 0 || sub == 2) {
        /* Left tread */
        spr_px(t, 0, 2, 3); spr_px(t, 0, 3, 3); spr_px(t, 0, 4, 3); spr_px(t, 0, 5, 3);
        /* Right tread */
        spr_px(t, 7, 2, 3); spr_px(t, 7, 3, 3); spr_px(t, 7, 4, 3); spr_px(t, 7, 5, 3);
    }

    /* Hull */
    if (sub == 0) {
        for (int x = 1; x < 7; x++) {
            spr_px(t, x, 3, 1);
            spr_px(t, x, 4, 1);
        }
    } else if (sub == 1) {
        for (int x = 0; x < 8; x++) {
            spr_px(t, x, 3, 1);
            spr_px(t, x, 4, 1);
        }
    } else if (sub == 2) {
        for (int x = 1; x < 7; x++) {
            spr_px(t, x, 1, 1);
            spr_px(t, x, 2, 1);
        }
    } else {
        for (int x = 0; x < 8; x++) {
            spr_px(t, x, 1, 1);
            spr_px(t, x, 2, 1);
        }
    }

    /* Turret */
    if (sub == 2) {
        spr_px(t, 3, 0, 4); spr_px(t, 4, 0, 4);
        /* Barrel */
        spr_px(t, 6, 0, 2); spr_px(t, 7, 0, 2);
    }
}

/* Solar empire scout — sleeker */
static void draw_scout(u8 *t) {
    for (int i = 0; i < 32; i++) t[i] = 0;
    /* Sleek body — same shape but different colors used via palette */
    spr_px(t, 3, 0, 1); spr_px(t, 4, 0, 1);
    spr_px(t, 2, 1, 1); spr_px(t, 3, 1, 2); spr_px(t, 4, 1, 2); spr_px(t, 5, 1, 1);
    spr_px(t, 2, 2, 1); spr_px(t, 3, 2, 2); spr_px(t, 4, 2, 2); spr_px(t, 5, 2, 1);
    spr_px(t, 2, 3, 1); spr_px(t, 3, 3, 2); spr_px(t, 4, 3, 2); spr_px(t, 5, 3, 1);
    spr_px(t, 1, 2, 3); spr_px(t, 6, 2, 3);
    spr_px(t, 3, 4, 3); spr_px(t, 4, 4, 3);
    spr_px(t, 2, 5, 3); spr_px(t, 5, 5, 3);
    spr_px(t, 2, 6, 3); spr_px(t, 5, 6, 3);
}

void unit_sprites_load(void) {
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 tile[32];

    /* Worker — tile 0-1 (2 frames, 4 sub-tiles each) */
    draw_worker(tile); write_spr_tile(obj, 0, tile);
    draw_worker(tile); spr_px(tile, 3, 5, 7); spr_px(tile, 4, 5, 7); /* walk frame */
    write_spr_tile(obj, 1, tile);

    /* Soldier — tile 2-5 */
    draw_soldier(tile); write_spr_tile(obj, 2, tile);
    draw_soldier(tile); spr_px(tile, 2, 6, 3); spr_px(tile, 5, 6, 3); /* walk */
    write_spr_tile(obj, 3, tile);

    /* Heavy Gunner — tile 4-7 */
    draw_heavy(tile); write_spr_tile(obj, 4, tile);
    draw_heavy(tile); spr_px(tile, 2, 6, 3); write_spr_tile(obj, 5, tile);

    /* Tank — tile 6-9 (32×32 = 4 sub-tiles per frame) */
    for (int s = 0; s < 4; s++) {
        draw_tank_tile(tile, (u8)s);
        write_spr_tile(obj, 6 + s, tile);
    }
    for (int s = 0; s < 4; s++) {
        draw_tank_tile(tile, (u8)s);
        spr_px(tile, 0, 6, 3); /* track animation */
        write_spr_tile(obj, 10 + s, tile);
    }

    /* Scout — tile 14-15 (same shape as soldier but uses different palette) */
    draw_scout(tile); write_spr_tile(obj, 14, tile);
    draw_scout(tile); spr_px(tile, 2, 6, 3); write_spr_tile(obj, 15, tile);
}