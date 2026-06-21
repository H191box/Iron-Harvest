/*
 * Iron Harvest: Tactics — Geo Panel Implementation
 */

#include "geo_panels.h"
#include "tilemap.h"
#include "terrain.h"
#include "unit.h"

static GeoSymbol symbols[MAX_GEO_SYMBOLS] ALIGN4;

void geo_init(void) {
    for (int i = 0; i < MAX_GEO_SYMBOLS; i++) {
        symbols[i].active = FALSE;
    }
}

void geo_add_symbol(u8 x, u8 y, u8 color, GeoEffect effect) {
    for (int i = 0; i < MAX_GEO_SYMBOLS; i++) {
        if (!symbols[i].active) {
            symbols[i].x = x;
            symbols[i].y = y;
            symbols[i].color = color;
            symbols[i].effect = effect;
            symbols[i].active = TRUE;
            return;
        }
    }
}

void geo_destroy_symbol(u8 index) {
    if (index >= MAX_GEO_SYMBOLS || !symbols[index].active) return;

    GeoEffect old_effect = symbols[index].effect;
    u8 color = symbols[index].color;

    symbols[index].active = FALSE;

    /* Change all panels of this color to match another symbol's effect */
    GeoEffect new_effect = GEO_EFFECT_NONE;

    /* Find another active symbol that affects a different color */
    for (int i = 0; i < MAX_GEO_SYMBOLS; i++) {
        if (symbols[i].active && symbols[i].color != color) {
            /* Check if any panel of old color is now under new symbol's color */
            /* Simplified: just clear the old geo panels */
        }
    }

    /* Update all tiles of the destroyed color to the new effect or NONE */
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (terrain_get_geo_color((u8)x, (u8)y) == color) {
                terrain_set_geo((u8)x, (u8)y, 0xFF, new_effect);
                /* Change tile back to plain */
                tilemap_set_tile((u8)x, (u8)y, TERRAIN_PLAIN);
            }
        }
    }

    /* Chain reaction: check if destroying panels affects other symbols */
    for (int i = 0; i < MAX_GEO_SYMBOLS; i++) {
        if (symbols[i].active) {
            GeoEffect cur = terrain_get_geo_effect(symbols[i].x, symbols[i].y);
            if (cur != symbols[i].effect) {
                /* This symbol's panel changed — trigger chain */
                geo_destroy_symbol((u8)i);
            }
        }
    }
}

GeoSymbol *geo_get_symbol(u8 index) {
    if (index >= MAX_GEO_SYMBOLS || !symbols[index].active) return (GeoSymbol *)0;
    return &symbols[index];
}

u8 geo_symbol_count(void) {
    u8 count = 0;
    for (int i = 0; i < MAX_GEO_SYMBOLS; i++) {
        if (symbols[i].active) count++;
    }
    return count;
}

void geo_apply_turn_effects(void) {
    /* Effects are applied in unit_process_turn_start */
    /* This function exists for any map-wide geo effects */
}