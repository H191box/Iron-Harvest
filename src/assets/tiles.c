/*
 * Iron Harvest: Advance — Terrain Tile Graphics Implementation
 * Generates 16×16 tiles at runtime and writes to VRAM CharBase 0
 * Each 16×16 tile = 4× 8×8 tiles = 4 × 32 bytes = 128 bytes
 */

#include "tiles.h"
#include "gba_header.h"
#include "gba_types.h"
#include "dma.h"
#include "system.h"

/* Helper: set a pixel in a 4bpp tile (8×8, 32 bytes) */
static inline void tile_set_pixel(u8 *tile, u8 x, u8 y, u8 color) {
    if (x > 7 || y > 7) return;
    u16 byte_idx = y * 4 + (x >> 1);
    if (x & 1) {
        tile[byte_idx] = (tile[byte_idx] & 0x0F) | (color << 4);
    } else {
        tile[byte_idx] = (tile[byte_idx] & 0xF0) | color;
    }
}

/* Fill a tile with a color */
static void tile_fill(u8 *tile, u8 color) {
    u8 pair = (color << 4) | color;
    for (int i = 0; i < 32; i++) tile[i] = pair;
}

/* Generate grass tile with variation */
static void gen_grass(u8 *tile, u8 base, u8 detail) {
    tile_fill(tile, base);
    /* Add random-looking grass blades */
    u16 seed = (u16)(base * 137 + detail * 31);
    for (int i = 0; i < 8; i++) {
        seed = seed * 1103515245 + 12345;
        u8 x = (u8)((seed >> 8) & 7);
        seed = seed * 1103515245 + 12345;
        u8 y = (u8)((seed >> 8) & 7);
        tile_set_pixel(tile, x, y, detail);
    }
}

/* Generate water tile */
static void gen_water(u8 *tile, u8 frame) {
    tile_fill(tile, 1); /* dark blue base */
    /* Wave pattern */
    for (int x = 0; x < 8; x++) {
        u8 y = (u8)((x + frame) % 3);
        tile_set_pixel(tile, x, y, 2); /* medium blue */
        if (x % 3 == 0) {
            tile_set_pixel(tile, x, (u8)(y + 1), 3); /* light blue */
        }
    }
    /* Foam on top */
    for (int x = 0; x < 8; x += 3) {
        tile_set_pixel(tile, x, 0, 5);
    }
}

/* Generate dirt tile */
static void gen_dirt(u8 *tile) {
    tile_fill(tile, 4); /* brown base */
    /* Add pebbles */
    tile_set_pixel(tile, 2, 3, 5);
    tile_set_pixel(tile, 5, 6, 6);
    tile_set_pixel(tile, 7, 1, 5);
    tile_set_pixel(tile, 1, 7, 6);
}

/* Generate iron deposit tile */
static void gen_iron(u8 *tile) {
    gen_grass(tile, 0, 1); /* grass base */
    /* Add metallic deposits */
    tile_set_pixel(tile, 2, 2, 1); /* silver */
    tile_set_pixel(tile, 3, 2, 2);
    tile_set_pixel(tile, 2, 3, 2);
    tile_set_pixel(tile, 3, 3, 3);
    tile_set_pixel(tile, 5, 5, 1);
    tile_set_pixel(tile, 6, 5, 2);
    tile_set_pixel(tile, 5, 6, 2);
    tile_set_pixel(tile, 1, 5, 3);
    tile_set_pixel(tile, 7, 3, 1); /* sparkle */
}

/* Generate concrete tile */
static void gen_concrete(u8 *tile) {
    tile_fill(tile, 12); /* gray base */
    /* Grid lines */
    for (int x = 0; x < 8; x++) {
        tile_set_pixel(tile, x, 0, 8);
        tile_set_pixel(tile, x, 7, 8);
    }
    for (int y = 0; y < 8; y++) {
        tile_set_pixel(tile, 0, y, 8);
        tile_set_pixel(tile, 7, y, 8);
    }
    /* Speckle */
    tile_set_pixel(tile, 3, 3, 13);
    tile_set_pixel(tile, 5, 4, 13);
}

/* Generate wall tile */
static void gen_wall(u8 *tile) {
    tile_fill(tile, 8); /* black */
    /* Brick pattern */
    for (int y = 0; y < 8; y += 2) {
        for (int x = (y % 4 == 0) ? 0 : 2; x < 7; x += 4) {
            tile_set_pixel(tile, x, y, 13);
            tile_set_pixel(tile, x+1, y, 13);
            tile_set_pixel(tile, x, y+1, 13);
            tile_set_pixel(tile, x+1, y+1, 13);
        }
    }
}

/* Generate dirt road tile */
static void gen_road(u8 *tile) {
    gen_dirt(tile);
    /* Road markings — lighter center */
    for (int x = 3; x < 5; x++) {
        for (int y = 0; y < 8; y += 4) {
            tile_set_pixel(tile, x, y, 14);
        }
    }
}

/* Write a single 8×8 tile to VRAM */
static void write_tile_to_vram(u16 *charbase, u16 tile_id, u8 *data) {
    u16 *dst = charbase + tile_id * 16; /* each 8×8 = 16 halfwords */
    for (int i = 0; i < 16; i++) {
        dst[i] = ((u16)data[i * 2 + 1] << 8) | data[i * 2];
    }
}

void tiles_load(void) {
    u16 *charbase = BG_CHARBLOCK(0);

    u8 temp_tile[32];

    /* TILE_GRASS (0): 4 sub-tiles for 16×16 */
    gen_grass(temp_tile, 0, 1);  write_tile_to_vram(charbase, 0, temp_tile);
    gen_grass(temp_tile, 2, 3);  write_tile_to_vram(charbase, 1, temp_tile);
    gen_grass(temp_tile, 1, 2);  write_tile_to_vram(charbase, 2, temp_tile);
    gen_grass(temp_tile, 0, 2);  write_tile_to_vram(charbase, 3, temp_tile);

    /* TILE_DIRT (1) */
    gen_dirt(temp_tile); write_tile_to_vram(charbase, 4, temp_tile);
    gen_dirt(temp_tile); tile_set_pixel(temp_tile, 4, 2, 5);
    write_tile_to_vram(charbase, 5, temp_tile);
    gen_dirt(temp_tile); tile_set_pixel(temp_tile, 1, 5, 6);
    write_tile_to_vram(charbase, 6, temp_tile);
    gen_dirt(temp_tile); write_tile_to_vram(charbase, 7, temp_tile);

    /* TILE_WATER (2) */
    gen_water(temp_tile, 0); write_tile_to_vram(charbase, 8, temp_tile);
    gen_water(temp_tile, 1); write_tile_to_vram(charbase, 9, temp_tile);
    gen_water(temp_tile, 2); write_tile_to_vram(charbase, 10, temp_tile);
    gen_water(temp_tile, 3); write_tile_to_vram(charbase, 11, temp_tile);

    /* TILE_IRON_DEPOSIT (3) */
    gen_iron(temp_tile); write_tile_to_vram(charbase, 12, temp_tile);
    gen_iron(temp_tile); tile_set_pixel(temp_tile, 6, 1, 5);
    write_tile_to_vram(charbase, 13, temp_tile);
    gen_iron(temp_tile); tile_set_pixel(temp_tile, 4, 6, 5);
    write_tile_to_vram(charbase, 14, temp_tile);
    gen_iron(temp_tile); write_tile_to_vram(charbase, 15, temp_tile);

    /* TILE_CONCRETE (4) */
    gen_concrete(temp_tile); write_tile_to_vram(charbase, 16, temp_tile);
    gen_concrete(temp_tile); write_tile_to_vram(charbase, 17, temp_tile);
    gen_concrete(temp_tile); write_tile_to_vram(charbase, 18, temp_tile);
    gen_concrete(temp_tile); write_tile_to_vram(charbase, 19, temp_tile);

    /* TILE_WALL (5) */
    gen_wall(temp_tile); write_tile_to_vram(charbase, 20, temp_tile);
    gen_wall(temp_tile); write_tile_to_vram(charbase, 21, temp_tile);
    gen_wall(temp_tile); write_tile_to_vram(charbase, 22, temp_tile);
    gen_wall(temp_tile); write_tile_to_vram(charbase, 23, temp_tile);

    /* TILE_DIRT_ROAD (6) */
    gen_road(temp_tile); write_tile_to_vram(charbase, 24, temp_tile);
    gen_road(temp_tile); write_tile_to_vram(charbase, 25, temp_tile);
    gen_road(temp_tile); write_tile_to_vram(charbase, 26, temp_tile);
    gen_road(temp_tile); write_tile_to_vram(charbase, 27, temp_tile);

    /* TILE_GRASS_DARK (7) */
    gen_grass(temp_tile, 3, 7); write_tile_to_vram(charbase, 28, temp_tile);
    gen_grass(temp_tile, 7, 9); write_tile_to_vram(charbase, 29, temp_tile);
    gen_grass(temp_tile, 9, 3); write_tile_to_vram(charbase, 30, temp_tile);
    gen_grass(temp_tile, 3, 9); write_tile_to_vram(charbase, 31, temp_tile);
}