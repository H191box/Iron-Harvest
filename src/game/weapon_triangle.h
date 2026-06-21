/*
 * Iron Harvest: Tactics — Weapon Triangle System (Fire Emblem)
 * Swords > Axes > Lances > Swords
 * Bows, Tomes, Daggers, Staffs are neutral
 */

#ifndef WEAPON_TRIANGLE_H
#define WEAPON_TRIANGLE_H

#include "gba_types.h"
#include "class_data.h"

/* Returns advantage: +1 (advantage), 0 (neutral), -1 (disadvantage) */
s8 weapon_triangle_check(WeaponType attacker, WeaponType defender);

/* Apply weapon triangle ATK modifier */
s16 weapon_triangle_atk_bonus(WeaponType attacker, WeaponType defender);

#endif /* WEAPON_TRIANGLE_H */