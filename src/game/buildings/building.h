#ifndef BUILDING_H
#define BUILDING_H
#include "gba_types.h"
typedef struct { bool active; u8 type; u8 x, y; u16 hp, max_hp; u8 faction; } Building;
void building_init(void);
s8 building_create(int t, u8 x, u8 y, u8 f);
void building_update_all(void);
void building_render_all(s16 cx, s16 cy);
Building *building_get(s8 id);
Building *building_get_hq(u8 faction);
#endif