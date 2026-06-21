/*
 * Iron Harvest: Advance — Unit Type Definitions
 * Stats table for all unit types
 */

#ifndef UNIT_TYPES_H
#define UNIT_TYPES_H

#include "gba_types.h"

/* Unit type IDs */
typedef enum {
    UNIT_TYPE_WORKER = 0,
    UNIT_TYPE_SOLDIER,
    UNIT_TYPE_HEAVY_GUNNER,
    UNIT_TYPE_TANK,
    /* Solar Empire types */
    UNIT_TYPE_SCOUT,
    UNIT_TYPE_TESLA_SOLDIER,
    UNIT_TYPE_HOVER_TANK,
    UNIT_TYPE_COUNT
} UnitTypeID;

/* Unit type stats */
typedef struct {
    const char *name;
    u16 cost;           /* Iron cost */
    u16 hp;             /* Hit points */
    u8  atk;            /* Attack damage */
    u8  def;            /* Defense */
    u8  speed;          /* Pixels per frame (fixed 4.4 = real speed / 16) */
    u8  range;          /* Attack range in tiles */
    u8  cooldown;       /* Frames between attacks */
    u8  sprite_tile;    /* Starting tile in OBJ VRAM */
    u8  size;           /* 0 = 16x16, 1 = 32x32 */
    u8  faction;        /* 0 = Iron Legion, 1 = Solar Empire */
} UnitTypeDef;

/* Get unit type definition */
const UnitTypeDef *unit_type_get(UnitTypeID type);

/* Get unit type for faction (remaps empire types to faction) */
UnitTypeID unit_type_for_faction(UnitTypeID base_type, u8 faction);

/* Get the base unit type (before faction remapping) */
UnitTypeID unit_type_base(UnitTypeID type);

/* Check if unit type can harvest resources */
bool unit_type_can_harvest(UnitTypeID type);

#endif /* UNIT_TYPES_H */