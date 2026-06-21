/*
 * Iron Harvest: Advance — Map Data
 * Two complete maps with terrain, resources, and start positions
 */

#ifndef MAP_DATA_H
#define MAP_DATA_H

#include "gba_types.h"

#define NUM_MAPS 2

/* Load map terrain into tilemap */
void map_load(u8 map_id);

/* Get player start position */
u8 map_player_start_x(u8 map_id);
u8 map_player_start_y(u8 map_id);

/* Get enemy start position */
u8 map_enemy_start_x(u8 map_id);
u8 map_enemy_start_y(u8 map_id);

/* Get resource count */
u8 map_resource_count(u8 map_id);

/* Get resource deposit info */
void map_get_resource(u8 map_id, u8 index, u8 *x, u8 *y, u16 *amount);

/* Get map name */
const char *map_name(u8 map_id);

#endif /* MAP_DATA_H */