/*
 * Iron Harvest: Tactics — CO Power System (Advance Wars)
 * Commander ability that charges from combat and buffs all units
 */

#ifndef CO_POWER_H
#define CO_POWER_H

#include "gba_types.h"

/* CO Power meter: 0-100 */
void co_power_init(void);

/* Charge meter */
void co_power_charge(u8 amount);

/* Activate CO Power — returns power name or NULL if not ready */
const char *co_power_activate(void);

/* Check if CO Power is ready */
bool co_power_ready(void);

/* Get current meter value */
u8 co_power_meter(void);

/* Active bonuses (while CO Power is in effect) */
s8 co_power_atk_bonus(void);
s8 co_power_def_bonus(void);
u8 co_power_mov_bonus(void);
bool co_power_first_strike(void);

/* Tick down CO Power duration */
void co_power_update(void);

/* Set CO Power type for current chapter */
void co_power_set_type(u8 type);

#endif /* CO_POWER_H */