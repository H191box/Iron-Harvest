/*
 * Iron Harvest: Tactics — Level Up System
 * Semi-random stat growth (Fire Emblem style)
 */

#ifndef LEVEL_UP_H
#define LEVEL_UP_H

#include "gba_types.h"

/* Check and process level up for a unit — returns TRUE if leveled up */
bool level_up_check(s8 unit_id, u16 xp_gained);

/* Get XP needed for next level */
u16 level_xp_needed(u8 level);

#endif /* LEVEL_UP_H */