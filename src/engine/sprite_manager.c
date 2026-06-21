/*
 * Iron Harvest: Tactics — Sprite Manager Implementation
 * OAM allocation pool for units, cursor, HP bars
 */

#include "sprite_manager.h"
#include "gba_header.h"
#include "dma.h"

static SpriteSlot slots[MAX_OAM_SPRITES] ALIGN4;
static SpriteAttribs oam_buffer[128] ALIGN4;
static u8 sort_order[MAX_OAM_SPRITES] ALIGN4;

void spr_init(void) {
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        slots[i].allocated = FALSE;
        slots[i].priority = 0;
        slots[i].x = 0;
        slots[i].y = 0;
        oam_buffer[i].attr0 = 0x0200;
        oam_buffer[i].attr1 = 0;
        oam_buffer[i].attr2 = 0;
        oam_buffer[i].attr3 = 0;
    }
    dma_fill32(0, OAM, 32 * 4);
}

s8 spr_alloc(void) {
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        if (!slots[i].allocated) {
            slots[i].allocated = TRUE;
            slots[i].priority = 2;
            slots[i].x = -32;
            slots[i].y = -32;
            oam_buffer[i].attr0 = 0x0200;
            oam_buffer[i].attr1 = 0;
            oam_buffer[i].attr2 = 0;
            oam_buffer[i].attr3 = 0;
            return (s8)i;
        }
    }
    return -1;
}

void spr_free(s8 id) {
    if (id < 0 || id >= MAX_OAM_SPRITES) return;
    slots[id].allocated = FALSE;
    oam_buffer[id].attr0 = 0x0200;
}

void spr_set_pos(s8 id, s16 x, s16 y) {
    if (id < 0 || id >= MAX_OAM_SPRITES || !slots[id].allocated) return;
    slots[id].x = x;
    slots[id].y = y;
    u16 attr0 = oam_buffer[id].attr0 & ~0xFF;
    attr0 |= (y & 0xFF);
    oam_buffer[id].attr0 = attr0;
    u16 attr1 = oam_buffer[id].attr1 & ~0x1FF;
    attr1 |= (x & 0x1FF);
    oam_buffer[id].attr1 = attr1;
}

void spr_set_tile(s8 id, u16 tile_id, u8 palette, u8 priority) {
    if (id < 0 || id >= MAX_OAM_SPRITES || !slots[id].allocated) return;
    slots[id].priority = priority;
    u16 attr2 = (tile_id & 0x3FF);
    attr2 |= ((priority & 3) << 10);
    attr2 |= ((palette & 0xF) << 12);
    oam_buffer[id].attr2 = attr2;
}

void spr_set_size(s8 id, u8 size_shape) {
    if (id < 0 || id >= MAX_OAM_SPRITES || !slots[id].allocated) return;
    u16 attr0 = oam_buffer[id].attr0 & 0xFF;
    u16 attr1 = oam_buffer[id].attr1 & 0x1FF;
    attr0 |= (size_shape << 14);
    attr1 |= ((size_shape & 0x3) << 14);
    oam_buffer[id].attr0 = attr0;
    oam_buffer[id].attr1 = attr1;
}

void spr_hide(s8 id) {
    if (id < 0 || id >= MAX_OAM_SPRITES) return;
    oam_buffer[id].attr0 |= 0x0200;
}

void spr_show(s8 id) {
    if (id < 0 || id >= MAX_OAM_SPRITES) return;
    oam_buffer[id].attr0 &= ~0x0200;
}

void spr_set_flip(s8 id, bool hflip, bool vflip) {
    if (id < 0 || id >= MAX_OAM_SPRITES || !slots[id].allocated) return;
    u16 attr1 = oam_buffer[id].attr1 & 0xC1FF;
    if (hflip) attr1 |= (1 << 12);
    if (vflip) attr1 |= (1 << 13);
    oam_buffer[id].attr1 = attr1;
}

void spr_update(void) {
    u8 count = 0;
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        sort_order[i] = (u8)i;
    }
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        if (!slots[i].allocated) continue;
        for (int j = i + 1; j < MAX_OAM_SPRITES; j++) {
            if (!slots[j].allocated) continue;
            if (slots[sort_order[j]].y < slots[sort_order[i]].y) {
                u8 tmp = sort_order[i];
                sort_order[i] = sort_order[j];
                sort_order[j] = tmp;
            }
        }
    }

    static SpriteAttribs sorted[128] ALIGN4;
    int idx = 0;
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        u8 sid = sort_order[i];
        if (slots[sid].allocated) {
            sorted[idx++] = oam_buffer[sid];
        }
    }
    for (; idx < 128; idx++) {
        sorted[idx].attr0 = 0x0200;
        sorted[idx].attr1 = 0;
        sorted[idx].attr2 = 0;
        sorted[idx].attr3 = 0;
    }

    dma_copy32(sorted, OAM, 128 * 4);
}

void spr_clear_all(void) {
    for (int i = 0; i < MAX_OAM_SPRITES; i++) {
        slots[i].allocated = FALSE;
        oam_buffer[i].attr0 = 0x0200;
        oam_buffer[i].attr1 = 0;
        oam_buffer[i].attr2 = 0;
        oam_buffer[i].attr3 = 0;
    }
    dma_fill32(0, OAM, 32 * 4);
}

SpriteAttribs *spr_get_buffer(void) {
    return oam_buffer;
}