/*
 * Iron Harvest: Tactics — Support System Implementation
 */

#include "support.h"

u8 support_get_level(u16 points) {
    if (points >= SUPPORT_LEVEL_A) return SUPPORT_A;
    if (points >= SUPPORT_LEVEL_B) return SUPPORT_B;
    if (points >= SUPPORT_LEVEL_C) return SUPPORT_C;
    return SUPPORT_NONE;
}

void support_add_points(s8 id_a, s8 id_b, u8 points) {
    /* Implemented via unit structure's support_points array */
    /* Called from combat resolution */
    (void)id_a; (void)id_b; (void)points;
    /* Stub — actual tracking in unit.c via direct array access */
}

u8 support_get_bond_level(s8 id_a, s8 id_b) {
    (void)id_a; (void)id_b;
    return SUPPORT_NONE; /* Stub */
}

u8 support_atk_bonus(u8 level) {
    if (level >= SUPPORT_A) return 1;
    return 0;
}

u8 support_def_bonus(u8 level) {
    if (level >= SUPPORT_A) return 1;
    return 0;
}

u8 support_crit_bonus(u8 level) {
    if (level >= SUPPORT_A) return 5;
    return 0;
}