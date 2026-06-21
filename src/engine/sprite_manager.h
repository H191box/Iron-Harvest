/*
 * Iron Harvest: Advance — Sprite Manager
 * OAM allocation pool for units, buildings, and UI sprites
 */

#ifndef SPRITE_MANAGER_H
#define SPRITE_MANAGER_H

#include "gba_types.h"

#define MAX_OAM_SPRITES 128

/* Sprite attribute structure — matches GBA OAM format (4 words per sprite) */
typedef struct {
    u16 attr0;  /* Y, shape, color mode */
    u16 attr1;  /* X, size, flip */
    u16 attr2;  /* tile ID, priority, palette */
    u16 attr3;  /* affine params (unused for normal) */
} SpriteAttribs;

/* Sprite slot allocation */
typedef struct {
    bool allocated;
    u8  priority; /* lower = rendered on top (0-3) */
    s16 x, y;
} SpriteSlot;

/* Initialize sprite manager — clear all OAM */
void spr_init(void);

/* Allocate a sprite slot — returns index or -1 if full */
s8 spr_alloc(void);

/* Free a sprite slot */
void spr_free(s8 id);

/* Set sprite position */
void spr_set_pos(s8 id, s16 x, s16 y);

/* Set sprite tile graphics and palette */
void spr_set_tile(s8 id, u16 tile_id, u8 palette, u8 priority);

/* Set sprite size/shape */
void spr_set_size(s8 id, u8 size_shape);

/* Hide a sprite */
void spr_hide(s8 id);

/* Show a sprite (unhide) */
void spr_show(s8 id);

/* Set sprite flip */
void spr_set_flip(s8 id, bool hflip, bool vflip);

/* Update OAM — call once per frame after all sprite changes.
 * Sorts by Y position for correct overlap, then DMA copies to OAM. */
void spr_update(void);

/* Batch-clear all OAM entries (useful for state transitions) */
void spr_clear_all(void);

/* Get OAM buffer pointer (for direct manipulation) */
SpriteAttribs *spr_get_buffer(void);

#endif /* SPRITE_MANAGER_H