/*
 * Iron Harvest: Tactics — Pathfinding Stub
 * Movement range is handled by movement.c flood-fill
 * This provides compatibility functions
 */

#include "pathfinding.h"
#include "terrain.h"
#include "tilemap.h"

void path_init(void) {}
void path_cancel(void) {}
bool path_is_computing(void) { return FALSE; }
void path_update(void) {}

u8 path_get_cost(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return 0;
    u8 tile = tilemap_get_tile(x, y);
    return terrain_get_mov_cost((TerrainType)tile);
}

void path_set_blocked(u8 x, u8 y, bool blocked) {
    (void)x; (void)y; (void)blocked;
    /* Stub — blocking handled by unit_at() checks */
}