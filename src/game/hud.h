/*
 * Iron Harvest: Advance — HUD Overlay
 * Top bar (resources, faction) and bottom bar (selection info)
 */

#ifndef HUD_H
#define HUD_H

#include "gba_types.h"

void hud_init(void);
void hud_update(void);
void hud_render(void);

/* Render selected unit/building info panel */
void hud_render_selection_info(void);

#endif /* HUD_H */