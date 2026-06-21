/*
 * Iron Harvest: Tactics — Class Data Implementation
 */

#include "class_data.h"

static const ClassDef class_defs[CLASS_COUNT] = {
    [CLASS_SOLDIER] = {
        .name = "Soldier",
        .base_hp = 25, .base_atk = 8, .base_def = 5, .base_mov = 3, .base_rng = 1,
        .weapon = WEAPON_SWORD, .special = SPECIAL_BOOST,
        .special_name = "Boost",
        .grow_hp = 8, .grow_atk = 6, .grow_def = 4
    },
    [CLASS_KNIGHT] = {
        .name = "Knight",
        .base_hp = 35, .base_atk = 10, .base_def = 8, .base_mov = 2, .base_rng = 1,
        .weapon = WEAPON_LANCE, .special = SPECIAL_SHIELD,
        .special_name = "ShieldW",
        .grow_hp = 9, .grow_atk = 5, .grow_def = 8
    },
    [CLASS_ARCHER] = {
        .name = "Archer",
        .base_hp = 20, .base_atk = 9, .base_def = 3, .base_mov = 3, .base_rng = 3,
        .weapon = WEAPON_BOW, .special = SPECIAL_VOLLEY,
        .special_name = "Volley",
        .grow_hp = 5, .grow_atk = 7, .grow_def = 2
    },
    [CLASS_MAGE] = {
        .name = "Mage",
        .base_hp = 18, .base_atk = 12, .base_def = 2, .base_mov = 3, .base_rng = 2,
        .weapon = WEAPON_TOME, .special = SPECIAL_FIREBALL,
        .special_name = "Fireball",
        .grow_hp = 4, .grow_atk = 9, .grow_def = 1
    },
    [CLASS_THIEF] = {
        .name = "Thief",
        .base_hp = 22, .base_atk = 7, .base_def = 3, .base_mov = 4, .base_rng = 1,
        .weapon = WEAPON_DAGGER, .special = SPECIAL_STEAL,
        .special_name = "Steal",
        .grow_hp = 6, .grow_atk = 5, .grow_def = 3
    },
    [CLASS_MEDIC] = {
        .name = "Medic",
        .base_hp = 20, .base_atk = 4, .base_def = 4, .base_mov = 3, .base_rng = 1,
        .weapon = WEAPON_STAFF, .special = SPECIAL_HEAL,
        .special_name = "Heal",
        .grow_hp = 5, .grow_atk = 3, .grow_def = 4
    },
};

const ClassDef *class_get(ClassID id) {
    if (id >= CLASS_COUNT) id = CLASS_SOLDIER;
    return &class_defs[id];
}

const char *class_name(ClassID id) {
    if (id >= CLASS_COUNT) return "???";
    return class_defs[id].name;
}

WeaponType class_weapon(ClassID id) {
    if (id >= CLASS_COUNT) return WEAPON_SWORD;
    return class_defs[id].weapon;
}

/* Sprite tile layout: 6 classes x 2 factions x 4 directions = 48 tiles
 * Each class gets 4 tiles (16x16 each) per faction
 * Player faction: tiles 0-23, Enemy faction: tiles 24-47 */
u16 class_sprite_tile(ClassID id, u8 faction) {
    u16 base = (faction == 0) ? 48 : 72; /* after tactical UI tiles */
    return base + (u16)id * 4; /* 4 tiles per class for different directions */
}