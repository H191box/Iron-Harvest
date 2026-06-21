/*
 * Iron Harvest: Tactics — Class Data Definitions
 * 6 tactical classes with base stats and growth rates
 */

#ifndef CLASS_DATA_H
#define CLASS_DATA_H

#include "gba_types.h"

/* Class IDs */
typedef enum {
    CLASS_SOLDIER = 0,
    CLASS_KNIGHT,
    CLASS_ARCHER,
    CLASS_MAGE,
    CLASS_THIEF,
    CLASS_MEDIC,
    CLASS_COUNT
} ClassID;

/* Weapon types (for weapon triangle) */
typedef enum {
    WEAPON_SWORD = 0,
    WEAPON_AXE,
    WEAPON_LANCE,
    WEAPON_BOW,
    WEAPON_TOME,
    WEAPON_DAGGER,
    WEAPON_STAFF,
    WEAPON_COUNT
} WeaponType;

/* Special ability IDs */
typedef enum {
    SPECIAL_NONE = 0,
    SPECIAL_BOOST,      /* Soldier: +3 ATK 2 turns */
    SPECIAL_SHIELD,     /* Knight: +5 DEF 1 turn */
    SPECIAL_VOLLEY,     /* Archer: line AoE */
    SPECIAL_FIREBALL,   /* Mage: area damage */
    SPECIAL_STEAL,      /* Thief: steal item */
    SPECIAL_HEAL        /* Medic: restore 15 HP */
} SpecialID;

/* Class definition */
typedef struct {
    const char *name;
    u16 base_hp;
    u8  base_atk;
    u8  base_def;
    u8  base_mov;
    u8  base_rng;
    WeaponType weapon;
    SpecialID special;
    const char *special_name;
    /* Growth rates (percentage chance to increase per level) */
    u8  grow_hp;     /* /10, e.g. 8 = 80% */
    u8  grow_atk;
    u8  grow_def;
} ClassDef;

/* Get class definition */
const ClassDef *class_get(ClassID id);

/* Get class name */
const char *class_name(ClassID id);

/* Get weapon type for class */
WeaponType class_weapon(ClassID id);

/* Get sprite tile offset for class (in OBJ VRAM) */
u16 class_sprite_tile(ClassID id, u8 faction);

#endif /* CLASS_DATA_H */