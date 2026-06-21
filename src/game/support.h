/*
 * Iron Harvest: Tactics — Support System (Fire Emblem)
 * Units build support bonds by fighting adjacent to each other
 */

#ifndef SUPPORT_H
#define SUPPORT_H

#include "gba_types.h"

/* Support levels */
#define SUPPORT_NONE  0
#define SUPPORT_C     1
#define SUPPORT_B     2
#define SUPPORT_A     3

/* Add support points between two units */
void support_add_points(s8 id_a, s8 id_b, u8 points);

/* Get support level from points */
u8 support_get_level(u16 points);

/* Get support level between two specific units (0 = no bond) */
u8 support_get_bond_level(s8 id_a, s8 id_b);

/* Get combat bonuses for support at given level */
u8 support_atk_bonus(u8 level);
u8 support_def_bonus(u8 level);
u8 support_crit_bonus(u8 level);

#endif /* SUPPORT_H */