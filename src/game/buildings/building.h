/*
 * Iron Harvest: Advance — Building System
 */

#ifndef BUILDING_H
#define BUILDING_H

#include "gba_types.h"
#include "building_types.h"
#include "unit_types.h"

#define MAX_BUILDINGS 20

/* Building structure */
typedef struct {
    bool active;
    BuildingTypeID type;
    u8  faction;
    u8  tile_x, tile_y;    /* top-left corner */
    s16 x, y;               /* pixel position (top-left) */
    u16 hp, max_hp;
    bool is_complete;
    u16 build_progress;     /* 0 to build_time */
    u16 build_time;

    /* Training queue */
    u8  training;           /* index into trains[] array, 0xFF = not training */
    u16 train_progress;
    u16 train_time_total;

    /* Turret combat */
    s8  attack_target;      /* unit ID */
    u8  cooldown_timer;

    /* Rally point for trained units */
    u8  rally_x, rally_y;

    /* Sprites (buildings use multiple sprites) */
    s8  sprite_ids[4];      /* up to 4 sprites for 2x2 building */
    u8  sprite_count;

    /* Placed by worker? track builder */
    s8  builder_id;
} Building;

void building_init(void);
s8  building_create(BuildingTypeID type, u8 x, u8 y, u8 faction);
void building_destroy(s8 id);
void building_update_all(void);
void building_render_all(s16 cam_x, s16 cam_y);
Building *building_get(s8 id);
Building *building_get_hq(u8 faction);

/* Check if placement is valid */
bool building_is_place_valid(BuildingTypeID type, u8 x, u8 y, u8 faction);

/* Start training a unit from building */
bool building_start_train(s8 id, u8 train_index);

/* Get building at tile position (returns ID or -1) */
s8  building_at_tile(u8 x, u8 y);

/* Count active buildings for faction */
u8  building_count_faction(u8 faction);

/* Find nearest enemy unit to building (for turrets) */
s8  building_find_nearest_enemy(s8 bldg_id, u8 range);

#endif /* BUILDING_H */