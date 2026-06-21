/*
 * Iron Harvest: Tactics — Map Data Implementation
 * Terrain data is now in chapter_data.c; this is a thin wrapper
 */

#include "map_data.h"
#include "chapter_data.h"
#include "tilemap.h"

void map_load(u8 map_id) {
    const ChapterDef *ch = chapter_get(map_id);
    if (ch && ch->terrain) {
        tilemap_load_map(ch->terrain);
    }
}

const char *map_name(u8 map_id) {
    return chapter_name(map_id);
}