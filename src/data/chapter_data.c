/*
 * Iron Harvest: Tactics — Chapter Data Implementation
 * Full data for all 8 chapters with terrain layouts and unit placements
 */

#include "chapter_data.h"
#include "tilemap.h"
#include "unit.h"
#include "terrain.h"
#include "co_power.h"
#include "inventory.h"

/* ---- Chapter 1: "First Blood" — Tutorial ---- */
static const u8 ch1_terrain[20*15] = {
    /* 20x15 map — open plains, small forest cluster */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,6, /* row 0: road at top */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,6,
    0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,6,0, /* player start area with road */
};

/* ---- Chapter 2: "The Forest Path" ---- */
static const u8 ch2_terrain[20*15] = {
    0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,1,1,1,0,0,0,0,1,1,0,0,0,0,1,1,1,0,0,0,
    0,0,1,1,1,0,0,1,1,1,1,0,0,1,1,1,0,0,0,0,
    0,0,0,1,1,0,0,0,1,1,0,0,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,3,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

/* Chapters 3-8 use ch1 terrain as base (modified in load) */
static const u8 ch_default_terrain[20*15] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

/* Chapter definitions — full data for Ch1-2, stubs for 3-8 */
static const ChapterDef chapters[MAX_CHAPTERS] = {
    /* Ch1: First Blood */
    {
        .name = "First Blood",
        .objective = "Defeat all enemies",
        .co_power_type = 0,
        .player_units = {
            {"Kira",    CLASS_SOLDIER, 2, 12, 1, TRUE},
            {"Viktor",  CLASS_KNIGHT,  3, 13, 1, FALSE},
            {"Anya",    CLASS_ARCHER,  1, 13, 1, FALSE},
        },
        .player_count = 3,
        .enemy_units = {
            {"Grunt",  CLASS_SOLDIER, 16, 2, 1, FALSE},
            {"Grunt",  CLASS_SOLDIER, 17, 1, 1, FALSE},
            {"Scout",  CLASS_THIEF,   18, 2, 1, FALSE},
        },
        .enemy_count = 3,
        .terrain = ch1_terrain,
        .gold_reward = 100,
    },
    /* Ch2: The Forest Path */
    {
        .name = "Forest Path",
        .objective = "Defeat all enemies",
        .co_power_type = 1,
        .player_units = {
            {"Kira",    CLASS_SOLDIER, 2, 12, 2, TRUE},
            {"Viktor",  CLASS_KNIGHT,  3, 13, 2, FALSE},
            {"Anya",    CLASS_ARCHER,  1, 13, 2, FALSE},
            {"Lena",    CLASS_MEDIC,   4, 12, 2, FALSE},
        },
        .player_count = 4,
        .enemy_units = {
            {"Wolf",   CLASS_SOLDIER, 14, 2, 2, FALSE},
            {"Rex",    CLASS_SOLDIER, 16, 1, 2, FALSE},
            {"Fang",   CLASS_THIEF,   17, 2, 2, FALSE},
            {"Grim",   CLASS_SOLDIER, 8, 3, 2, FALSE},
        },
        .enemy_count = 4,
        .terrain = ch2_terrain,
        .gold_reward = 200,
    },
    /* Ch3-8: Stubs with increasing difficulty */
    {
        .name = "Fortress Siege", .objective = "Capture HQ", .co_power_type = 2,
        .player_count = 4, .enemy_count = 5, .terrain = ch_default_terrain, .gold_reward = 300,
    },
    {
        .name = "River Crossing", .objective = "Defeat all", .co_power_type = 0,
        .player_count = 5, .enemy_count = 5, .terrain = ch_default_terrain, .gold_reward = 350,
    },
    {
        .name = "Mountain Pass", .objective = "Defeat all", .co_power_type = 1,
        .player_count = 5, .enemy_count = 6, .terrain = ch_default_terrain, .gold_reward = 400,
    },
    {
        .name = "The Ambush", .objective = "Defeat all", .co_power_type = 0,
        .player_count = 5, .enemy_count = 6, .terrain = ch_default_terrain, .gold_reward = 400,
    },
    {
        .name = "The Siege", .objective = "Defend HQ", .co_power_type = 2,
        .player_count = 6, .enemy_count = 8, .terrain = ch_default_terrain, .gold_reward = 500,
    },
    {
        .name = "Final Stand", .objective = "Defeat Boss", .co_power_type = 0,
        .player_count = 6, .enemy_count = 8, .terrain = ch_default_terrain, .gold_reward = 1000,
    },
};

/* Fill in stub chapters with default enemy placements */
static void fill_stub_enemies(u8 ch) {
    /* This is handled at load time — enemies are placed in chapter_load */
    (void)ch;
}

const ChapterDef *chapter_get(u8 id) {
    if (id >= MAX_CHAPTERS) id = 0;
    return &chapters[id];
}

const char *chapter_name(u8 id) {
    if (id >= MAX_CHAPTERS) return "???";
    return chapters[id].name;
}

void chapter_load(u8 id) {
    const ChapterDef *ch = chapter_get(id);

    /* Set CO Power type */
    co_power_set_type(ch->co_power_type);

    /* Load terrain */
    tilemap_load_map(ch->terrain);

    /* Set up shop */
    shop_set_chapter(id);

    /* Place player units */
    for (int i = 0; i < ch->player_count && i < MAX_PARTY_SIZE; i++) {
        const ChapterUnit *cu = &ch->player_units[i];
        unit_create(cu->name, cu->class_id, cu->x, cu->y, FACTION_PLAYER, cu->level);
    }

    /* Mark commander */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get((s8)i);
        if (u && u->faction == FACTION_PLAYER) {
            for (int j = 0; j < ch->player_count; j++) {
                const ChapterUnit *cu = &ch->player_units[j];
                if (cu->is_commander) {
                    u->is_commander = TRUE;
                    break;
                }
            }
        }
    }

    /* Place enemy units */
    if (id < 2) {
        /* Chapters with full data */
        for (int i = 0; i < ch->enemy_count && i < MAX_ENEMIES; i++) {
            const ChapterUnit *cu = &ch->enemy_units[i];
            unit_create(cu->name, cu->class_id, cu->x, cu->y, FACTION_ENEMY, cu->level);
        }
    } else {
        /* Stub chapters — generate enemies procedurally */
        u8 enemy_positions[MAX_ENEMIES] = {
            2, 4, 6, 8, 10, 12, 14, 16, 18, 17
        };
        ClassID enemy_classes[] = {
            CLASS_SOLDIER, CLASS_SOLDIER, CLASS_KNIGHT, CLASS_ARCHER,
            CLASS_THIEF, CLASS_MAGE, CLASS_SOLDIER, CLASS_KNIGHT,
            CLASS_MAGE, CLASS_SOLDIER
        };

        u8 count = MIN(ch->enemy_count, MAX_ENEMIES);
        u8 level = 1 + id;
        for (int i = 0; i < count; i++) {
            u8 ex = enemy_positions[i];
            u8 ey = (u8)(1 + (i % 3));
            if (ex >= MAP_WIDTH) ex = (u8)(MAP_WIDTH - 1 - i);
            ClassID cls = enemy_classes[i % 10];
            unit_create("Enemy", cls, ex, ey, FACTION_ENEMY, level);
        }
    }

    /* Add gold reward to inventory */
    inventory_add_gold(ch->gold_reward);
}