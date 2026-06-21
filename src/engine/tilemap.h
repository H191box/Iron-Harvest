/*
 * Iron Harvest: Tactics — Tile Map Rendering
 * 20×15 tactical grid, camera scrolling, terrain highlighting
 */

#ifndef TILEMAP_H
#define TILEMAP_H

#include "gba_types.h"

/* Map dimensions — 20×15 tactical grid */
#define MAP_WIDTH  20
#define MAP_HEIGHT 15
#define MAP_TILES  (MAP_WIDTH * MAP_HEIGHT)

/* Screenblock assignments */
#define TILEMAP_SBBLOCK 31  /* BG0: terrain */
#define HIGHLIGHT_SBBLOCK 29 /* BG1: movement/attack highlights */
#define TILEMAP_CBBLOCK 0

/* Initialize tile map */
void tilemap_init(void);

/* Set a single tile */
void tilemap_set_tile(u8 x, u8 y, u8 tile_id);

/* Get tile at position */
u8 tilemap_get_tile(u8 x, u8 y);

/* Check if tile is passable */
bool tilemap_is_passable(u8 x, u8 y);

/* Render visible terrain tiles to BG0 */
void tilemap_render(s16 cam_x, s16 cam_y);

/* Load map data from array */
void tilemap_load_map(const u8 *map_data);

/* Get raw map pointer */
const u8 *tilemap_get_data(void);

#endif /* TILEMAP_H */