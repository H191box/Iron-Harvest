/*
 * Iron Harvest: Advance — Building Types Implementation
 */

#include "building_types.h"
#include "unit_types.h"

static const BuildingTypeDef building_types[BLDG_COUNT] = {
    /* Iron Legion */
    [BLDG_HQ] = {
        .name = "HQ",
        .cost = 0,
        .hp = 500,
        .size_w = 2, .size_h = 2,
        .build_time = 0,
        .sprite_tile = 16,
        .faction = 0,
        .atk = 0, .range = 0, .cooldown = 0,
        .train_count = 1,
        .trains = {
            { .unit_type = UNIT_TYPE_WORKER, .train_time = 120 }
        }
    },
    [BLDG_BARRACKS] = {
        .name = "Barracks",
        .cost = 300,
        .hp = 200,
        .size_w = 2, .size_h = 2,
        .build_time = 300,
        .sprite_tile = 20,
        .faction = 0,
        .atk = 0, .range = 0, .cooldown = 0,
        .train_count = 2,
        .trains = {
            { .unit_type = UNIT_TYPE_SOLDIER, .train_time = 180 },
            { .unit_type = UNIT_TYPE_HEAVY_GUNNER, .train_time = 300 }
        }
    },
    [BLDG_FACTORY] = {
        .name = "Factory",
        .cost = 500,
        .hp = 250,
        .size_w = 2, .size_h = 2,
        .build_time = 450,
        .sprite_tile = 24,
        .faction = 0,
        .atk = 0, .range = 0, .cooldown = 0,
        .train_count = 1,
        .trains = {
            { .unit_type = UNIT_TYPE_TANK, .train_time = 600 }
        }
    },
    [BLDG_TURRET] = {
        .name = "Turret",
        .cost = 200,
        .hp = 100,
        .size_w = 1, .size_h = 1,
        .build_time = 180,
        .sprite_tile = 28,
        .faction = 0,
        .atk = 8, .range = 5, .cooldown = 30,
        .train_count = 0,
        .trains = {{0, 0}, {0, 0}, {0, 0}}
    },
    /* Solar Empire */
    [BLDG_ACADEMY] = {
        .name = "Academy",
        .cost = 300,
        .hp = 180,
        .size_w = 2, .size_h = 2,
        .build_time = 300,
        .sprite_tile = 16,
        .faction = 1,
        .atk = 0, .range = 0, .cooldown = 0,
        .train_count = 2,
        .trains = {
            { .unit_type = UNIT_TYPE_SCOUT, .train_time = 150 },
            { .unit_type = UNIT_TYPE_TESLA_SOLDIER, .train_time = 240 }
        }
    },
    [BLDG_POWER_PLANT] = {
        .name = "P.Plant",
        .cost = 500,
        .hp = 220,
        .size_w = 2, .size_h = 2,
        .build_time = 400,
        .sprite_tile = 24,
        .faction = 1,
        .atk = 0, .range = 0, .cooldown = 0,
        .train_count = 1,
        .trains = {
            { .unit_type = UNIT_TYPE_HOVER_TANK, .train_time = 550 }
        }
    },
    [BLDG_LASER_TURRET] = {
        .name = "L.Turret",
        .cost = 250,
        .hp = 80,
        .size_w = 1, .size_h = 1,
        .build_time = 200,
        .sprite_tile = 28,
        .faction = 1,
        .atk = 10, .range = 6, .cooldown = 25,
        .train_count = 0,
        .trains = {{0, 0}, {0, 0}, {0, 0}}
    },
};

const BuildingTypeDef *bldg_type_get(BuildingTypeID type) {
    if (type >= BLDG_COUNT) type = BLDG_HQ;
    return &building_types[type];
}

BuildingTypeID bldg_type_for_faction(BuildingTypeID base, u8 faction) {
    if (faction == 0) return base;
    switch (base) {
        case BLDG_BARRACKS:   return BLDG_ACADEMY;
        case BLDG_FACTORY:    return BLDG_POWER_PLANT;
        case BLDG_TURRET:     return BLDG_LASER_TURRET;
        default: return base;
    }
}

bool bldg_type_is_turret(BuildingTypeID type) {
    return (type == BLDG_TURRET || type == BLDG_LASER_TURRET);
}

bool bldg_type_can_train(BuildingTypeID type) {
    const BuildingTypeDef *def = bldg_type_get(type);
    return (def->train_count > 0);
}