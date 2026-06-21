/*
 * Iron Harvest: Tactics — Chapter Data
 * 8 campaign chapters with unit placements, dialogue, and conditions
 */

#ifndef CHAPTER_DATA_H
#define CHAPTER_DATA_H

#include "gba_types.h"
#include "class_data.h"

/* Chapter unit placement */
typedef struct {
    const char *name;
    ClassID class_id;
    u8 x, y;
    u8 level;
    bool is_commander;
} ChapterUnit;

/* Chapter definition */
typedef struct {
    const char *name;
    const char *objective;
    u8 co_power_type;       /* 0=First Strike, 1=Iron Wall, 2=Rally */

    /* Player units */
    ChapterUnit player_units[MAX_PARTY_SIZE];
    u8 player_count;

    /* Enemy units */
    ChapterUnit enemy_units[MAX_ENEMIES];
    u8 enemy_count;

    /* Map terrain data */
    const u8 *terrain;

    /* Gold reward */
    u16 gold_reward;
} ChapterDef;

/* Get chapter definition */
const ChapterDef *chapter_get(u8 id);

/* Load a chapter (place units, set terrain, etc.) */
void chapter_load(u8 id);

/* Get chapter name */
const char *chapter_name(u8 id);

#endif /* CHAPTER_DATA_H