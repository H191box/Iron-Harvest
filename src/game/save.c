/*
 * Iron Harvest: Tactics — Save System Implementation
 */

#include "save.h"
#include "gba_header.h"

static u16 save_checksum(const SaveData *data) {
    const u8 *p = (const u8 *)data;
    u16 sum = 0;
    for (int i = 4; i < 4 + 12; i++) {
        sum += p[i];
    }
    return sum;
}

void save_init(void) {
    for (volatile int i = 0; i < 10000; i++);
}

bool save_exists(void) {
    SaveData tmp;
    for (int i = 0; i < 4; i++) {
        ((u8 *)&tmp.magic)[i] = SRAM[i];
    }
    return (tmp.magic == SAVE_MAGIC);
}

void save_load(SaveData *out) {
    u8 *src = (u8 *)SRAM;
    u8 *dst = (u8 *)out;
    for (int i = 0; i < (int)sizeof(SaveData); i++) {
        dst[i] = src[i];
    }
    if (save_checksum(out) != out->checksum) {
        out->magic = SAVE_MAGIC;
        out->version = SAVE_VERSION;
        out->checksum = 0;
        out->chapters_completed = 0;
        out->campaign_progress = 0;
        out->classic_mode = 0;
    }
}

void save_write(const SaveData *data) {
    SaveData tmp = *data;
    tmp.magic = SAVE_MAGIC;
    tmp.version = SAVE_VERSION;
    tmp.checksum = save_checksum(&tmp);

    u8 *src = (u8 *)&tmp;
    u8 *dst = (u8 *)SRAM;
    for (int i = 0; i < (int)sizeof(SaveData); i++) {
        dst[i] = src[i];
    }
}

u8 save_get_progress(void) {
    SaveData data;
    if (save_exists()) {
        save_load(&data);
        return data.campaign_progress;
    }
    return 0;
}

void save_mark_completed(u8 chapter_id) {
    SaveData data;
    if (save_exists()) {
        save_load(&data);
    } else {
        data.magic = SAVE_MAGIC;
        data.version = SAVE_VERSION;
        data.chapters_completed = 0;
        data.campaign_progress = 0;
        data.classic_mode = 0;
    }
    data.chapters_completed |= (1 << chapter_id);
    if (chapter_id >= data.campaign_progress) {
        data.campaign_progress = chapter_id + 1;
    }
    save_write(&data);
}