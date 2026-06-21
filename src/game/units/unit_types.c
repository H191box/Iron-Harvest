/*
 * Iron Harvest: Advance — Unit Type Definitions Implementation
 */

#include "unit_types.h"

static const UnitTypeDef unit_types[UNIT_TYPE_COUNT] = {
    /* Iron Legion */
    [UNIT_TYPE_WORKER] = {
        .name = "Worker",
        .cost = 100,
        .hp = 30,
        .atk = 2,
        .def = 1,
        .speed = 12,    /* ~0.75 px/frame */
        .range = 1,
        .cooldown = 30,
        .sprite_tile = 0,
        .size = 0,      /* 16x16 */
        .faction = 0
    },
    [UNIT_TYPE_SOLDIER] = {
        .name = "Soldier",
        .cost = 200,
        .hp = 60,
        .atk = 8,
        .def = 4,
        .speed = 10,    /* ~0.625 px/frame */
        .range = 3,
        .cooldown = 20,
        .sprite_tile = 2,
        .size = 0,
        .faction = 0
    },
    [UNIT_TYPE_HEAVY_GUNNER] = {
        .name = "H.Gunner",
        .cost = 350,
        .hp = 80,
        .atk = 12,
        .def = 6,
        .speed = 8,     /* ~0.5 px/frame */
        .range = 4,
        .cooldown = 25,
        .sprite_tile = 4,
        .size = 0,
        .faction = 0
    },
    [UNIT_TYPE_TANK] = {
        .name = "Tank",
        .cost = 500,
        .hp = 150,
        .atk = 20,
        .def = 10,
        .speed = 8,     /* ~0.5 px/frame */
        .range = 5,
        .cooldown = 40,
        .sprite_tile = 6,
        .size = 1,      /* 32x32 */
        .faction = 0
    },
    /* Solar Empire */
    [UNIT_TYPE_SCOUT] = {
        .name = "Scout",
        .cost = 150,
        .hp = 35,
        .atk = 5,
        .def = 2,
        .speed = 16,    /* 1.0 px/frame — fast! */
        .range = 2,
        .cooldown = 15,
        .sprite_tile = 0,
        .size = 0,
        .faction = 1
    },
    [UNIT_TYPE_TESLA_SOLDIER] = {
        .name = "Tesla",
        .cost = 250,
        .hp = 50,
        .atk = 10,
        .def = 3,
        .speed = 12,
        .range = 4,     /* ranged! */
        .cooldown = 22,
        .sprite_tile = 2,
        .size = 0,
        .faction = 1
    },
    [UNIT_TYPE_HOVER_TANK] = {
        .name = "H.Tank",
        .cost = 550,
        .hp = 120,
        .atk = 18,
        .def = 7,
        .speed = 12,
        .range = 5,
        .cooldown = 35,
        .sprite_tile = 6,
        .size = 1,
        .faction = 1
    },
};

const UnitTypeDef *unit_type_get(UnitTypeID type) {
    if (type >= UNIT_TYPE_COUNT) type = UNIT_TYPE_WORKER;
    return &unit_types[type];
}

UnitTypeID unit_type_for_faction(UnitTypeID base_type, u8 faction) {
    if (faction == 0) return base_type;
    /* Remap to Solar Empire equivalents */
    switch (base_type) {
        case UNIT_TYPE_WORKER:       return UNIT_TYPE_WORKER;
        case UNIT_TYPE_SOLDIER:      return UNIT_TYPE_SCOUT;
        case UNIT_TYPE_HEAVY_GUNNER: return UNIT_TYPE_TESLA_SOLDIER;
        case UNIT_TYPE_TANK:         return UNIT_TYPE_HOVER_TANK;
        default: return base_type;
    }
}

UnitTypeID unit_type_base(UnitTypeID type) {
    switch (type) {
        case UNIT_TYPE_SCOUT:         return UNIT_TYPE_SOLDIER;
        case UNIT_TYPE_TESLA_SOLDIER: return UNIT_TYPE_HEAVY_GUNNER;
        case UNIT_TYPE_HOVER_TANK:    return UNIT_TYPE_TANK;
        default: return type;
    }
}

bool unit_type_can_harvest(UnitTypeID type) {
    return (type == UNIT_TYPE_WORKER);
}