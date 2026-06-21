/*
 * Iron Harvest: Tactics — Minimap (STUB — map fits on screen)
 */
#ifndef MINIMAP_H
#define MINIMAP_H
#include "gba_types.h"
void minimap_init(void);
void minimap_update(s16 cx, s16 cy);
void minimap_render(void);
#endif