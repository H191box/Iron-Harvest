/*
 * Iron Harvest: Tactics — HUD Overlay
 * Top bar: chapter, turn, gold, CO meter
 * Bottom bar: selected unit info
 */

#ifndef HUD_H
#define HUD_H

#include "gba_types.h"

void hud_init(void);
void hud_update(void);
void hud_render(void);

/* Render selected unit info panel */
void hud_render_unit_info(s8 unit_id);

#endif /* HUD_H */