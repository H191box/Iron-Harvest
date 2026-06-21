/*
 * Iron Harvest: Advance — Mini-map
 * 32×32 pixel overview in corner showing units, buildings, viewport
 */

#ifndef MINIMAP_H
#define MINIMAP_H

#include "gba_types.h"

#define MINIMAP_X       2
#define MINIMAP_Y       2
#define MINIMAP_W       32
#define MINIMAP_H       32
#define MINIMAP_SCALE_X (MAP_WIDTH / MINIMAP_W)   /* 2 */
#define MINIMAP_SCALE_Y (MAP_HEIGHT / MINIMAP_H)  /* 2 */

/* Initialize minimap */
void minimap_init(void);

/* Update minimap with current game state */
void minimap_update(s16 cam_x, s16 cam_y);

/* Render minimap to BG3 */
void minimap_render(void);

#endif /* MINIMAP_H */