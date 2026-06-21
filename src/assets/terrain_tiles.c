/*
 * Iron Harvest: Tactics — Terrain Tile Graphics Implementation
 * 10 terrain types, each 16×16 = 4 sub-tiles of 8×8
 * Tile IDs: type * 4 through type * 4 + 3
 */

#include "terrain_tiles.h"
#include "gba_header.h"
#include "gba_types.h"
#include "dma.h"

/* Helper: set pixel in 8×8 4bpp tile */
static inline void tpx(u8 *t, u8 x, u8 y, u8 c) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) t[idx] = (t[idx] & 0x0F) | (c << 4);
    else       t[idx] = (t[idx] & 0xF0) | c;
}

/* Fill tile with color */
static void tfill(u8 *t, u8 c) {
    u8 pair = (c << 4) | c;
    for (int i = 0; i < 32; i++) t[i] = pair;
}

/* Write tile to VRAM */
static void write_tile(u16 *cb, u16 tid, u8 *d) {
    u16 *dst = cb + tid * 16;
    for (int i = 0; i < 16; i++) dst[i] = ((u16)d[i*2+1] << 8) | d[i*2];
}

/* Write 4 sub-tiles for a 16×16 tile */
static void write_tile16(u16 *cb, u16 base_tid, u8 sub[4][32]) {
    for (int i = 0; i < 4; i++) {
        write_tile(cb, base_tid + (u16)i, sub[i]);
    }
}

/* ---- Terrain generators ---- */

static void gen_plain(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) {
        tfill(tiles[s], 0); /* green base */
        /* Add some grass detail */
        u16 seed = (u16)(s * 137 + 42);
        for (int i = 0; i < 4; i++) {
            seed = seed * 1103515245 + 12345;
            u8 x = (u8)((seed >> 8) & 7);
            seed = seed * 1103515245 + 12345;
            u8 y = (u8)((seed >> 8) & 7);
            tpx(tiles[s], x, y, 1);
        }
    }
}

static void gen_forest(u8 tiles[4][32]) {
    gen_plain(tiles);
    /* Add tree elements */
    tpx(tiles[0], 3, 1, 2); tpx(tiles[0], 4, 1, 2); tpx(tiles[0], 3, 0, 3);
    tpx(tiles[0], 4, 0, 3); tpx(tiles[0], 3, 2, 2); /* trunk */
    tpx(tiles[1], 6, 1, 2); tpx(tiles[1], 6, 0, 3); tpx(tiles[1], 7, 0, 3);
    tpx(tiles[1], 6, 2, 2);
    tpx(tiles[2], 1, 5, 2); tpx(tiles[2], 2, 5, 2); tpx(tiles[2], 1, 4, 3);
    tpx(tiles[2], 2, 4, 3); tpx(tiles[2], 1, 6, 2);
}

static void gen_mountain(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) {
        tfill(tiles[s], 5); /* gray */
    }
    /* Mountain peak */
    tpx(tiles[0], 3, 0, 6); tpx(tiles[0], 4, 0, 6);
    tpx(tiles[0], 2, 1, 6); tpx(tiles[0], 3, 1, 6); tpx(tiles[0], 4, 1, 6); tpx(tiles[0], 5, 1, 6);
    tpx(tiles[0], 1, 2, 6); tpx(tiles[0], 2, 2, 6); tpx(tiles[0], 3, 2, 6);
    tpx(tiles[0], 4, 2, 6); tpx(tiles[0], 5, 2, 6); tpx(tiles[0], 6, 2, 6);
    for (int x = 0; x < 8; x++) { tpx(tiles[0], x, 3, 5); tpx(tiles[0], x, 4, 5); }
    /* Snow cap */
    tpx(tiles[0], 3, 0, 7); tpx(tiles[0], 4, 0, 7);
}

static void gen_fort(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) tfill(tiles[s], 8); /* concrete gray */
    /* Fort walls */
    for (int x = 0; x < 8; x++) { tpx(tiles[0], x, 0, 9); tpx(tiles[0], x, 7, 9); }
    for (int y = 0; y < 8; y++) { tpx(tiles[0], 0, y, 9); tpx(tiles[0], 7, y, 9); }
    /* Flag/banner */
    tpx(tiles[0], 4, 1, 10); tpx(tiles[0], 4, 2, 10); tpx(tiles[0], 4, 3, 10);
    tpx(tiles[0], 5, 1, 2); tpx(tiles[0], 6, 1, 2); /* red flag */
}

static void gen_water(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) {
        tfill(tiles[s], 1); /* dark blue */
        for (int x = 0; x < 8; x++) {
            u8 y = (u8)((x + s * 2) % 3);
            tpx(tiles[s], x, y, 2);
        }
    }
}

static void gen_wall(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) {
        tfill(tiles[s], 0); /* black */
        for (int y = 0; y < 8; y += 2) {
            for (int x = (y % 4 == 0) ? 0 : 2; x < 7; x += 4) {
                tpx(tiles[s], x, y, 9); tpx(tiles[s], x+1, y, 9);
                tpx(tiles[s], x, y+1, 9); tpx(tiles[s], x+1, y+1, 9);
            }
        }
    }
}

static void gen_hq(u8 tiles[4][32]) {
    for (int s = 0; s < 4; s++) tfill(tiles[s], 8);
    /* HQ marker */
    for (int x = 2; x < 6; x++) { tpx(tiles[0], x, 1, 10); tpx(tiles[0], x, 6, 10); }
    for (int y = 1; y < 7; y++) { tpx(tiles[0], 2, y, 10); tpx(tiles[0], 5, y, 10); }
    tpx(tiles[0], 3, 3, 2); tpx(tiles[0], 4, 3, 2); tpx(tiles[0], 3, 4, 2); tpx(tiles[0], 4, 4, 2);
}

static void gen_geo0(u8 tiles[4][32]) {
    gen_plain(tiles);
    /* Yellow overlay for geo panel color 0 */
    for (int s = 0; s < 4; s++) {
        for (int x = 0; x < 8; x++) {
            tpx(tiles[s], x, 7, 11); /* yellow bottom line */
        }
    }
}

static void gen_geo1(u8 tiles[4][32]) {
    gen_plain(tiles);
    /* Purple overlay for geo panel color 1 */
    for (int s = 0; s < 4; s++) {
        for (int y = 0; y < 8; y++) {
            tpx(tiles[s], 0, y, 12); /* purple left line */
        }
    }
}

static void gen_road(u8 tiles[4][32]) {
    gen_plain(tiles);
    for (int s = 0; s < 4; s++) {
        for (int x = 3; x < 5; x++) {
            for (int y = 0; y < 8; y++) {
                tpx(tiles[s], x, y, 13); /* lighter path */
            }
        }
    }
}

/* Highlight tile for BG1 (movement/attack overlays) */
static void gen_highlight(u8 tiles[4][32], u8 color) {
    for (int s = 0; s < 4; s++) tfill(tiles[s], 0); /* transparent */
    /* Semi-transparent fill */
    for (int s = 0; s < 4; s++) {
        for (int y = 0; y < 8; y++) {
            for (int x = 0; x < 8; x++) {
                if ((x + y) % 2 == 0) tpx(tiles[s], x, y, color);
            }
        }
    }
}

void terrain_tiles_load(void) {
    u16 *cb = BG_CHARBLOCK(0);
    u8 tiles[4][32];

    /* TERRAIN_PLAIN (0) — tiles 0-3 */
    gen_plain(tiles); write_tile16(cb, 0, tiles);

    /* TERRAIN_FOREST (1) — tiles 4-7 */
    gen_forest(tiles); write_tile16(cb, 4, tiles);

    /* TERRAIN_MOUNTAIN (2) — tiles 8-11 */
    gen_mountain(tiles); write_tile16(cb, 8, tiles);

    /* TERRAIN_FORT (3) — tiles 12-15 */
    gen_fort(tiles); write_tile16(cb, 12, tiles);

    /* TERRAIN_WATER (4) — tiles 16-19 */
    gen_water(tiles); write_tile16(cb, 16, tiles);

    /* TERRAIN_WALL (5) — tiles 20-23 */
    gen_wall(tiles); write_tile16(cb, 20, tiles);

    /* TERRAIN_HQ (6) — tiles 24-27 */
    gen_hq(tiles); write_tile16(cb, 24, tiles);

    /* TERRAIN_GEO_0 (7) — tiles 28-31 */
    gen_geo0(tiles); write_tile16(cb, 28, tiles);

    /* TERRAIN_GEO_1 (8) — tiles 32-35 */
    gen_geo1(tiles); write_tile16(cb, 32, tiles);

    /* TERRAIN_ROAD (9) — tiles 36-39 */
    gen_road(tiles); write_tile16(cb, 36, tiles);

    /* Highlight tiles on BG1 CharBlock 1 (tiles 40-47) */
    u16 *cb1 = BG_CHARBLOCK(1);

    /* Blue highlight (move) — tile 0 in CB1 */
    gen_highlight(tiles, 1); write_tile16(cb1, 0, tiles);

    /* Red highlight (attack) — tile 4 in CB1 */
    gen_highlight(tiles, 2); write_tile16(cb1, 4, tiles);

    /* HP bar tiles in OBJ VRAM (tiles 120-122) */
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 bar[32];

    /* Green HP bar */
    tfill(bar, 0);
    for (int x = 0; x < 14; x++) { tpx(bar, x, 0, 3); } /* green */
    write_tile(obj, 120, bar);

    /* Yellow HP bar */
    tfill(bar, 0);
    for (int x = 0; x < 10; x++) { tpx(bar, x, 0, 4); } /* yellow */
    write_tile(obj, 121, bar);

    /* Red HP bar */
    tfill(bar, 0);
    for (int x = 0; x < 5; x++) { tpx(bar, x, 0, 2); } /* red */
    write_tile(obj, 122, bar);
}