/*
 * Iron Harvest: Advance — Selection Implementation
 */

#include "selection.h"
#include "cursor.h"
#include "unit.h"
#include "building.h"

static Selection sel ALIGN4;

void selection_init(void) {
    sel.type = SEL_NONE;
    sel.unit_id = -1;
    sel.building_id = -1;
}

void selection_update(void) {
    /* Validate selection — check if selected entity still valid */
    if (sel.type == SEL_UNIT) {
        Unit *u = unit_get(sel.unit_id);
        if (!u || u->state == UNIT_DEAD) {
            selection_deselect();
        }
    } else if (sel.type == SEL_BUILDING) {
        Building *b = building_get(sel.building_id);
        if (!b) {
            selection_deselect();
        }
    }
}

void selection_select_at_cursor(void) {
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);

    /* Check for unit at cursor tile */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get((s8)i);
        if (!u) continue;
        if (u->faction != FACTION_PLAYER) continue;
        if (u->tile_x == cx && u->tile_y == cy) {
            selection_deselect();
            sel.type = SEL_UNIT;
            sel.unit_id = (s8)i;
            return;
        }
    }

    /* Check for building at cursor tile */
    s8 bldg_id = building_at_tile(cx, cy);
    if (bldg_id >= 0) {
        Building *b = building_get(bldg_id);
        if (b && b->faction == FACTION_PLAYER) {
            selection_deselect();
            sel.type = SEL_BUILDING;
            sel.building_id = bldg_id;
            return;
        }
    }

    /* Nothing to select */
    selection_deselect();
}

void selection_deselect(void) {
    sel.type = SEL_NONE;
    sel.unit_id = -1;
    sel.building_id = -1;
}

Selection *selection_get(void) {
    return &sel;
}

Unit *selection_get_unit(void) {
    if (sel.type != SEL_UNIT) return (Unit *)0;
    return unit_get(sel.unit_id);
}

Building *selection_get_building(void) {
    if (sel.type != SEL_BUILDING) return (Building *)0;
    return building_get(sel.building_id);
}