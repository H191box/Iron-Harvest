/*
 * Iron Harvest: Tactics — Weapon Triangle Implementation
 */

#include "weapon_triangle.h"

s8 weapon_triangle_check(WeaponType atk, WeaponType def) {
    /* Only sword/axe/lance participate in triangle */
    if (atk > WEAPON_LANCE || def > WEAPON_LANCE) return 0;

    /* Sword > Axe > Lance > Sword */
    if (atk == WEAPON_SWORD && def == WEAPON_AXE) return 1;
    if (atk == WEAPON_AXE && def == WEAPON_LANCE) return 1;
    if (atk == WEAPON_LANCE && def == WEAPON_SWORD) return 1;

    if (atk == WEAPON_AXE && def == WEAPON_SWORD) return -1;
    if (atk == WEAPON_LANCE && def == WEAPON_AXE) return -1;
    if (atk == WEAPON_SWORD && def == WEAPON_LANCE) return -1;

    return 0;
}

s16 weapon_triangle_atk_bonus(WeaponType atk, WeaponType def) {
    s8 adv = weapon_triangle_check(atk, def);
    return (s16)adv * WEAPON_TRIANGLE_BONUS;
}