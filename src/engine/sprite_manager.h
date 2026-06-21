/*
 * Iron Harvest: Tactics — Sprite Manager (Minor Updates)
 */

#ifndef SPRITE_MANAGER_H
#define SPRITE_MANAGER_H

#include "gba_types.h"

#define MAX_OAM_SPRITES 128

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 attr3;
} SpriteAttribs;

typedef struct {
    bool allocated;
    u8  priority;
    s16 x, y;
} SpriteSlot;

/* OBJ size/shape constants */
#define OBJ_SIZE_16x16  (0x0)
#define OBJ_SIZE_16x8   (0x8)
#define OBJ_SIZE_32x32  (0x2)
#define OBJ_SIZE_8x8    (0x0)

void spr_init(void);
s8 spr_alloc(void);
void spr_free(s8 id);
void spr_set_pos(s8 id, s16 x, s16 y);
void spr_set_tile(s8 id, u16 tile_id, u8 palette, u8 priority);
void spr_set_size(s8 id, u8 size_shape);
void spr_hide(s8 id);
void spr_show(s8 id);
void spr_set_flip(s8 id, bool hflip, bool vflip);
void spr_update(void);
void spr_clear_all(void);
SpriteAttribs *spr_get_buffer(void);

#endif /* SPRITE_MANAGER_H */