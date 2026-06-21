/*
 * Iron Harvest: Advance — Unit Sprite Graphics
 * Programmatically generated unit sprites (16×16, 4bpp, OBJ)
 */

#ifndef UNIT_SPRITES_H
#define UNIT_SPRITES_H

#include "gba_types.h"

/* Load unit sprites to OBJ VRAM.
 * Layout: Each unit type gets 2 tiles (2 frames) of 16×16 = 2 × 4 sub-tiles.
 * Palette 0 = Iron Legion, Palette 4 = Solar Empire */
void unit_sprites_load(void);

#endif /* UNIT_SPRITES_H */