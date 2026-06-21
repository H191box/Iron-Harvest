/*
 * Iron Harvest: Tactics — Terrain System Implementation
 */

#include "terrain.h"
#include "tilemap.h"

/* Geo panel overlay — stored separately from terrain */
static u8 geo_color_map[MAP_WIDTH * MAP_HEIGHT] ALIGN4;
static u8 geo_effect_map[MAP_WIDTH * MAP_HEIGHT] ALIGN4;

/* Static terrain properties table */
static const TerrainProps terrain_table[TERRAIN_COUNT] = {
    /* TERRAIN_PLAIN */    { 0, 1, 0, FALSE, FALSE, FALSE },
    /* TERRAIN_FOREST */   { 2, 2, 0, TRUE,  FALSE, FALSE },
    /* TERRAIN_MOUNTAIN */ { 3, 3, 0, FALSE, FALSE, FALSE },
    /* TERRAIN_FORT */     { 3, 1, 5, FALSE, FALSE, FALSE },
    /* TERRAIN_WATER */    { 0, 0, 0, FALSE, FALSE, FALSE },
    /* TERRAIN_WALL */     { 0, 0, 0, FALSE, TRUE,  FALSE },
    /* TERRAIN_HQ */       { 1, 1, 0, FALSE, FALSE, TRUE  },
    /* TERRAIN_GEO_0 */    { 0, 1, 0, FALSE, FALSE, FALSE },
    /* TERRAIN_GEO_1 */    { 0, 1, 0, FALSE, FALSE, FALSE },
    /* TERRAIN_ROAD */     { 0, 1, 0, FALSE, FALSE, FALSE },
};

void terrain_init(void) {
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        geo_color_map[i] = 0xFF;
        geo_effect_map[i] = GEO_EFFECT_NONE;
    }
}

const TerrainProps *terrain_get_props(TerrainType type) {
    if (type >= TERRAIN_COUNT) type = TERRAIN_PLAIN;
    return &terrain_table[type];
}

s8 terrain_get_def_bonus(TerrainType type) {
    if (type >= TERRAIN_COUNT) return 0;
    return (s8)terrain_table[type].def_bonus;
}

u8 terrain_get_mov_cost(TerrainType type) {
    if (type >= TERRAIN_COUNT) return 0;
    return terrain_table[type].mov_cost;
}

bool terrain_is_passable(TerrainType type) {
    if (type >= TERRAIN_COUNT) return FALSE;
    return terrain_table[type].mov_cost > 0;
}

bool terrain_has_cover(TerrainType type) {
    if (type >= TERRAIN_COUNT) return FALSE;
    return terrain_table[type].cover;
}

bool terrain_blocks_los(TerrainType type) {
    if (type >= TERRAIN_COUNT) return FALSE;
    return terrain_table[type].blocks_los;
}

GeoEffect terrain_get_geo_effect(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return GEO_EFFECT_NONE;
    return (GeoEffect)geo_effect_map[y * MAP_WIDTH + x];
}

u8 terrain_get_geo_color(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return 0xFF;
    return geo_color_map[y * MAP_WIDTH + x];
}

void terrain_set_geo(u8 x, u8 y, u8 color, GeoEffect effect) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return;
    geo_color_map[y * MAP_WIDTH + x] = color;
    geo_effect_map[y * MAP_WIDTH + x] = (u8)effect;
}

/* Bresenham line-of-sight check */
bool terrain_los_check(u8 x1, u8 y1, u8 x2, u8 y2) {
    s16 dx = ABS((s16)x2 - (s16)x1);
    s16 dy = -ABS((s16)y2 - (s16)y1);
    s16 sx = (x1 < x2) ? 1 : -1;
    s16 sy = (y1 < y2) ? 1 : -1;
    s16 err = dx + dy;
    s16 cx = (s16)x1;
    s16 cy = (s16)y1;

    while (1) {
        /* Check current tile (skip start and end) */
        if ((cx != (s16)x1 || cy != (s16)y1) &&
            (cx != (s16)x2 || cy != (s16)y2)) {
            u8 tile = tilemap_get_tile((u8)cx, (u8)cy);
            if (tile == TERRAIN_WALL || tile == TERRAIN_MOUNTAIN) return FALSE;
        }

        if (cx == (s16)x2 && cy == (s16)y2) break;

        s16 e2 = 2 * err;
        if (e2 >= dy) { err += dy; cx += sx; }
        if (e2 <= dx) { err += dx; cy += sy; }
    }
    return TRUE;
}