/*
 * Iron Harvest: Tactics — Old building (STUB)
 */
#include "building.h"
void building_init(void) { }
s8 building_create(BuildingTypeID t, u8 x, u8 y, u8 f) { (void)t; (void)x; (void)y; (void)f; return -1; }
void building_update_all(void) { }
void building_render_all(s16 cx, s16 cy) { (void)cx; (void)cy; }
Building *building_get(s8 id) { (void)id; return (Building *)0; }
Building *building_get_hq(u8 faction) { (void)faction; return (Building *)0; }