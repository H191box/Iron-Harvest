/*
 * Iron Harvest: Tactics — Map Data
 * Map terrain data is now embedded in chapter_data.c
 * This file provides the load interface
 */

#ifndef MAP_DATA_H
#define MAP_DATA_H

#include "gba_types.h"

#define NUM_MAPS 8

/* Load map terrain into tilemap */
void map_load(u8 map_id);

/* Get map name */
const char *map_name(u8 map_id);

#endif /* MAP_DATA_H */