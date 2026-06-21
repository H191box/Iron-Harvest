/*
 * Iron Harvest: Advance — Tile Map Rendering
 * 64×64 tile map, camera scrolling, DMA-based visible tile rendering
 */

#ifndef TILEMAP_H
#define TILEMAP_H

#include "gba_types.h"

#define MAP_WIDTH  64
#define MAP_HEIGHT 64
#define MAP_TILES  (MAP_WIDTH * MAP_HEIGHT)

/* Tile IDs */
typedef enum {
    TILE_GRASS = 0,
    TILE_DIRT,
    TILE_WATER,
    TILE_IRON_DEPOSIT,
    TILE_CONCRETE,
    TILE_WALL,
    TILE_DIRT_ROAD,
    TILE_GRASS_DARK,
    TILE_COUNT
} TileID;

/* Initialize tile map system — loads default map */
void tilemap_init(void);

/* Set a single tile in the map data */
void tilemap_set_tile(u8 x, u8 y, u8 tile_id);

/* Get tile at position */
u8 tilemap_get_tile(u8 x, u8 y);

/* Check if tile is passable */
bool tilemap_is_passable(u8 x, u8 y);

/* Check if tile has a resource deposit */
bool tilemap_is_resource(u8 x, u8 y);

/* Render visible tiles to BG0 screenblock based on camera */
void tilemap_render(s16 cam_x, s16 cam_y);

/* Load a map from data */
void tilemap_load_map(const u8 *map_data);

/* Get raw map pointer (for pathfinding, etc.) */
const u8 *tilemap_get_data(void);

#endif /* TILEMAP_H */