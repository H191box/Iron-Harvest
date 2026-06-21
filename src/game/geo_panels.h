/*
 * Iron Harvest: Tactics — Geo Panel System (Disgaea)
 * Colored tiles with effects, destroyable geo symbols cause chain reactions
 */

#ifndef GEO_PANELS_H
#define GEO_PANELS_H

#include "gba_types.h"
#include "terrain.h"

/* Geo symbol */
typedef struct {
    u8  x, y;
    u8  color;        /* Which panel color this symbol affects */
    GeoEffect effect; /* Effect of panels of this color */
    bool active;
} GeoSymbol;

/* Max geo symbols per map */
#define MAX_GEO_SYMBOLS 4

/* Initialize geo panel system */
void geo_init(void);

/* Add a geo symbol to the map */
void geo_add_symbol(u8 x, u8 y, u8 color, GeoEffect effect);

/* Destroy a geo symbol (by index) — triggers chain reaction */
void geo_destroy_symbol(u8 index);

/* Get geo symbol by index */
GeoSymbol *geo_get_symbol(u8 index);

/* Count active symbols */
u8 geo_symbol_count(void);

/* Apply geo effects to all units on geo panels */
void geo_apply_turn_effects(void);

#endif /* GEO_PANELS_H */