/*
 * Iron Harvest: Tactics — Unit Types (STUB)
 * Replaced by class_data.h
 */

#ifndef UNIT_TYPES_H
#define UNIT_TYPES_H

#include "gba_types.h"

typedef enum {
    UNIT_TYPE_SOLDIER = 0,
    UNIT_TYPE_COUNT
} UnitTypeID;

typedef struct {
    const char *name;
    u16 hp;
    u8  atk;
    u8  def;
    u8  speed;
    u8  range;
    u8  cooldown;
    u8  sprite_tile;
    u8  size;
    u8  faction;
} UnitTypeDef;

const UnitTypeDef *unit_type_get(UnitTypeID type);

#endif /* UNIT_TYPES_H */