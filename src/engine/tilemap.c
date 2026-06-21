/*
 * Iron Harvest: Advance — Tile Map Implementation
 * Renders 64×64 tile map to BG0, scrolling with camera
 */

#include "tilemap.h"
#include "gba_header.h"
#include "dma.h"

/* Map tile data — stored in EWRAM */
static u8 map_tiles[MAP_TILES] ALIGN4;

/* Screenblock for BG0 — we use screenblock 31 */
#define TILEMAP_SBBLOCK 31
#define TILEMAP_CBBLOCK 0

/* Visible area (in tiles) */
#define VIS_TILES_X (SCREEN_WIDTH / TILE_SIZE + 1)  /* 16 */
#define VIS_TILES_Y (SCREEN_HEIGHT / TILE_SIZE + 1)  /* 11 */

void tilemap_init(void) {
    /* Fill map with grass by default */
    for (int i = 0; i < MAP_TILES; i++) {
        map_tiles[i] = TILE_GRASS;
    }
}

void tilemap_set_tile(u8 x, u8 y, u8 tile_id) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return;
    map_tiles[y * MAP_WIDTH + x] = tile_id;
}

u8 tilemap_get_tile(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return TILE_WALL;
    return map_tiles[y * MAP_WIDTH + x];
}

bool tilemap_is_passable(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return FALSE;
    u8 t = map_tiles[y * MAP_WIDTH + x];
    /* Water and walls are impassable */
    return (t != TILE_WATER && t != TILE_WALL);
}

bool tilemap_is_resource(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return FALSE;
    return map_tiles[y * MAP_WIDTH + x] == TILE_IRON_DEPOSIT;
}

void tilemap_render(s16 cam_x, s16 cam_y) {
    /* Camera offset in pixels — clamp to map bounds */
    s16 max_x = (MAP_WIDTH * TILE_SIZE) - SCREEN_WIDTH;
    s16 max_y = (MAP_HEIGHT * TILE_SIZE) - SCREEN_HEIGHT;
    if (max_x < 0) max_x = 0;
    if (max_y < 0) max_y = 0;

    cam_x = CLAMP(cam_x, 0, max_x);
    cam_y = CLAMP(cam_y, 0, max_y);

    /* Set BG scroll registers */
    REG_BG0HOFS = cam_x;
    REG_BG0VOFS = cam_y;

    /* Calculate top-left tile position */
    u8 start_tile_x = cam_x >> 4;  /* divide by 16 */
    u8 start_tile_y = cam_y >> 4;

    /* Calculate pixel offset within the start tile */
    u8 offset_x = cam_x & 0xF;
    u8 offset_y = cam_y & 0xF;

    /* Build visible tile entries into screenblock */
    u16 *sbb = BG_SCREENBLOCK(TILEMAP_SBBLOCK);

    for (u8 ty = 0; ty < VIS_TILES_Y; ty++) {
        for (u8 tx = 0; tx < VIS_TILES_X; tx++) {
            u8 mx = start_tile_x + tx;
            u8 my = start_tile_y + ty;

            /* Wrap/clamp to map bounds */
            if (mx >= MAP_WIDTH) mx = MAP_WIDTH - 1;
            if (my >= MAP_HEIGHT) my = MAP_HEIGHT - 1;

            u8 tile_id = map_tiles[my * MAP_WIDTH + mx];

            /* Build screenblock entry: tile_id | palette | hflip | vflip */
            /* Use palette 0 for terrain */
            u16 entry = tile_id;
            /* Water tiles use palette 1 */
            if (tile_id == TILE_WATER) entry |= (1 << 12);
            /* Iron deposits use palette 2 */
            if (tile_id == TILE_IRON_DEPOSIT) entry |= (2 << 12);

            sbb[ty * 32 + tx] = entry;
        }
    }

    /* Clear rest of screenblock row to avoid artifacts */
    for (u8 ty = VIS_TILES_Y; ty < 32; ty++) {
        for (u8 tx = 0; tx < 32; tx++) {
            sbb[ty * 32 + tx] = 0;
        }
    }
}

void tilemap_load_map(const u8 *map_data) {
    /* Copy map data */
    for (int i = 0; i < MAP_TILES; i++) {
        map_tiles[i] = map_data[i];
    }
}

const u8 *tilemap_get_data(void) {
    return map_tiles;
}