/*
 * Iron Harvest: Tactics — Tile Map Implementation
 * Renders 20×15 grid to BG0, with camera scrolling for larger maps
 */

#include "tilemap.h"
#include "gba_header.h"
#include "dma.h"
#include "terrain.h"

/* Map tile data — stored in EWRAM */
static u8 map_tiles[MAP_TILES] ALIGN4;

/* Visible area (in tiles) */
#define VIS_TILES_X (SCREEN_W / 16 + 1)  /* 16 */
#define VIS_TILES_Y (SCREEN_H / 16 + 1)  /* 11 */

void tilemap_init(void) {
    for (int i = 0; i < MAP_TILES; i++) {
        map_tiles[i] = TERRAIN_PLAIN;
    }
}

void tilemap_set_tile(u8 x, u8 y, u8 tile_id) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return;
    map_tiles[y * MAP_WIDTH + x] = tile_id;
}

u8 tilemap_get_tile(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return TERRAIN_WALL;
    return map_tiles[y * MAP_WIDTH + x];
}

bool tilemap_is_passable(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return FALSE;
    u8 t = map_tiles[y * MAP_WIDTH + x];
    return terrain_is_passable((TerrainType)t);
}

void tilemap_render(s16 cam_x, s16 cam_y) {
    /* 20x15 map fits exactly in 320x240, but screen is 240x160
     * We show the map area below the HUD (32px) and above info bar (24px)
     * Game area: 104px tall = 6.5 tiles, but we render 7 rows
     * Camera Y is in game-area coordinates */

    s16 max_x = (MAP_WIDTH * 16) - SCREEN_W;
    s16 max_y = (MAP_HEIGHT * 16) - (SCREEN_H - HUD_HEIGHT);
    if (max_x < 0) max_x = 0;
    if (max_y < 0) max_y = 0;

    cam_x = CLAMP(cam_x, 0, max_x);
    cam_y = CLAMP(cam_y, 0, max_y);

    /* Set BG scroll — offset for HUD */
    REG_BG0HOFS = cam_x;
    REG_BG0VOFS = cam_y + HUD_HEIGHT;
    REG_BG1HOFS = cam_x;
    REG_BG1VOFS = cam_y + HUD_HEIGHT;

    /* Calculate top-left tile */
    u8 start_x = (u8)(cam_x >> 4);
    u8 start_y = (u8)(cam_y >> 4);

    /* Build BG0 screenblock (terrain) */
    u16 *sbb0 = BG_SCREENBLOCK(TILEMAP_SBBLOCK);
    for (u8 ty = 0; ty < 11; ty++) {
        for (u8 tx = 0; tx < 16; tx++) {
            u8 mx = start_x + tx;
            u8 my = start_y + ty;
            if (mx >= MAP_WIDTH) mx = MAP_WIDTH - 1;
            if (my >= MAP_HEIGHT) my = MAP_HEIGHT - 1;

            u8 tile_id = map_tiles[my * MAP_WIDTH + mx];

            /* Map terrain type to tile graphics tile ID
             * Each terrain type = 1 tile (16x16 = 4 sub-tiles of 8x8)
             * Tile IDs: terrain * 4 */
            u16 entry = (u16)(tile_id * 4);

            /* Apply palette based on terrain */
            if (tile_id == TERRAIN_WATER) {
                entry |= (1 << 12);
            } else if (tile_id == TERRAIN_GEO_0 || tile_id == TERRAIN_GEO_1) {
                entry |= (7 << 12); /* yellow-ish for geo */
            } else if (tile_id == TERRAIN_FORT) {
                entry |= (2 << 12); /* gray palette */
            } else if (tile_id == TERRAIN_HQ) {
                entry |= (3 << 12); /* red/blue for HQ */
            }

            sbb0[ty * 32 + tx] = entry;
        }
    }

    /* Clear remaining rows */
    for (u8 ty = 11; ty < 20; ty++) {
        for (u8 tx = 0; tx < 32; tx++) {
            sbb0[ty * 32 + tx] = 0;
        }
    }

    /* Clear BG1 screenblock (highlights rendered by movement.c) */
    u16 *sbb1 = BG_SCREENBLOCK(HIGHLIGHT_SBBLOCK);
    for (int i = 0; i < 32 * 20; i++) {
        sbb1[i] = 0;
    }
}

void tilemap_load_map(const u8 *map_data) {
    for (int i = 0; i < MAP_TILES; i++) {
        map_tiles[i] = map_data[i];
    }
}

const u8 *tilemap_get_data(void) {
    return map_tiles;
}