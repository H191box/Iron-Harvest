/*
 * Iron Harvest: Tactics — Save System
 * SRAM save/load for campaign progress
 */

#ifndef SAVE_H
#define SAVE_H

#include "gba_types.h"

#define SAVE_MAGIC 0x49485443 /* "IHTC" = Iron Harvest Tactics Campaign */
#define SAVE_VERSION 2

typedef struct {
    u32 magic;
    u16 version;
    u16 checksum;
    u8  chapters_completed;  /* bitfield */
    u8  campaign_progress;   /* highest chapter unlocked (0-7) */
    u8  classic_mode;
    u8  padding[10];
} SaveData;

void save_init(void);
bool save_exists(void);
void save_load(SaveData *out);
void save_write(const SaveData *data);
u8 save_get_progress(void);
void save_mark_completed(u8 chapter_id);

#endif /* SAVE_H */