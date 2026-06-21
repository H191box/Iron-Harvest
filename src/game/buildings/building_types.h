/*
 * Iron Harvest: Advance — Building Type Definitions
 */

#ifndef BUILDING_TYPES_H
#define BUILDING_TYPES_H

#include "gba_types.h"

/* Building type IDs */
typedef enum {
    BLDG_HQ = 0,
    BLDG_BARRACKS,
    BLDG_FACTORY,
    BLDG_TURRET,
    /* Solar Empire variants */
    BLDG_ACADEMY,
    BLDG_POWER_PLANT,
    BLDG_LASER_TURRET,
    BLDG_COUNT
} BuildingTypeID;

/* What a building can train */
typedef struct {
    u8 unit_type;   /* UnitTypeID */
    u16 train_time; /* Ticks to train */
} TrainOption;

/* Building type definition */
typedef struct {
    const char *name;
    u16 cost;
    u16 hp;
    u8  size_w, size_h;   /* in tiles */
    u16 build_time;        /* ticks to construct */
    u8  sprite_tile;       /* starting tile in OBJ VRAM */
    u8  faction;           /* 0 = player, 1 = enemy */
    u8  atk;               /* for turrets */
    u8  range;             /* for turrets, in tiles */
    u8  cooldown;          /* turret attack cooldown */
    u8  train_count;       /* number of training options */
    TrainOption trains[3]; /* up to 3 trainable units */
} BuildingTypeDef;

const BuildingTypeDef *bldg_type_get(BuildingTypeID type);

/* Get faction-specific building type */
BuildingTypeID bldg_type_for_faction(BuildingTypeID base, u8 faction);

/* Check if building is a turret (auto-attacks) */
bool bldg_type_is_turret(BuildingTypeID type);

/* Check if building can train units */
bool bldg_type_can_train(BuildingTypeID type);

#endif /* BUILDING_TYPES_H */