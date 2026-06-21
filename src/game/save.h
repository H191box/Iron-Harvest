/*
 * Iron Harvest: Advance — SRAM Save/Load
 * Campaign progress saved to GBA SRAM
 */

#ifndef SAVE_H
#define SAVE_H

#include "gba_types.h"

#define SAVE_MAGIC 0x49484156 /* "IHAV" = Iron Harvest Advance Victory */
#define SAVE_VERSION 1

typedef struct {
    u32 magic;
    u16 version;
    u16 checksum;
    u8  maps_completed;   /* bitfield */
    u8  campaign_progress; /* highest level unlocked */
    u8  padding[10];
} SaveData;

void save_init(void);
bool save_exists(void);
void save_load(SaveData *out);
void save_write(const SaveData *data);
u8 save_get_progress(void);
void save_mark_completed(u8 map_id);

#endif /* SAVE_H */