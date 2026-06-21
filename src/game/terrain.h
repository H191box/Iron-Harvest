/*
 * Iron Harvest: Tactics — Terrain System
 * Terrain types, properties, and geo panel effects
 */

#ifndef TERRAIN_H
#define TERRAIN_H

#include "gba_types.h"

/* Terrain type IDs — matches tile graphics */
typedef enum {
    TERRAIN_PLAIN = 0,
    TERRAIN_FOREST,
    TERRAIN_MOUNTAIN,
    TERRAIN_FORT,
    TERRAIN_WATER,
    TERRAIN_WALL,
    TERRAIN_HQ,
    TERRAIN_GEO_0,  /* Geo panel color 0 */
    TERRAIN_GEO_1,  /* Geo panel color 1 */
    TERRAIN_ROAD,
    TERRAIN_COUNT
} TerrainType;

/* Geo panel effects */
typedef enum {
    GEO_EFFECT_NONE = 0,
    GEO_HEAL,
    GEO_BURN,
    GEO_BOOST,
    GEO_WEAKEN,
    GEO_WARP,
    GEO_EFFECT_COUNT
} GeoEffect;

/* Terrain properties */
typedef struct {
    u8  def_bonus;     /* Defense bonus */
    u8  mov_cost;      /* Movement cost (0 = impassable) */
    u8  heals;         /* HP healed per turn if occupied (0 = none) */
    bool cover;        /* Reduces ranged damage 50% */
    bool blocks_los;   /* Blocks line of sight */
    bool capturable;   /* Can be captured (HQ) */
} TerrainProps;

/* Geo panel definition */
typedef struct {
    u8  x, y;          /* Position on map */
    u8  color;         /* Panel color (0 or 1) */
    GeoEffect effect;  /* What this symbol does */
    bool active;       /* Is this symbol still alive? */
} GeoSymbol;

/* Initialize terrain system */
void terrain_init(void);

/* Get terrain properties */
const TerrainProps *terrain_get_props(TerrainType type);

/* Get DEF bonus for a terrain type */
s8 terrain_get_def_bonus(TerrainType type);

/* Get movement cost for a terrain type (0 = impassable) */
u8 terrain_get_mov_cost(TerrainType type);

/* Check if terrain is passable */
bool terrain_is_passable(TerrainType type);

/* Check if terrain provides ranged cover */
bool terrain_has_cover(TerrainType type);

/* Check if terrain blocks line of sight */
bool terrain_blocks_los(TerrainType type);

/* Get geo panel effect at a tile position */
GeoEffect terrain_get_geo_effect(u8 x, u8 y);

/* Get geo panel color at a tile position (0xFF = no geo) */
u8 terrain_get_geo_color(u8 x, u8 y);

/* Set geo panel on a tile */
void terrain_set_geo(u8 x, u8 y, u8 color, GeoEffect effect);

/* Check line of sight between two tiles (returns TRUE if clear) */
bool terrain_los_check(u8 x1, u8 y1, u8 x2, u8 y2);

#endif /* TERRAIN_H */