/*
 * Iron Harvest: Advance — Resource System
 */

#ifndef RESOURCE_H
#define RESOURCE_H

#include "gba_types.h"

#define MAX_RESOURCE_DEPOSITS 20
#define WORKER_CARRY_MAX 10

typedef struct {
    u8 x, y;
    u16 amount;
} ResourceDeposit;

void resource_init(void);
void resource_add_deposit(u8 x, u8 y, u16 amount);
u16 resource_get(u8 faction);
void resource_spend(u8 faction, u16 amount);
void resource_deposit(u8 faction, u16 amount);
u16 resource_take(u8 x, u8 y, u16 amount);
u16 resource_deposit_at(u8 x, u8 y);
u8  resource_count(void);
ResourceDeposit *resource_get_deposit(u8 index);

#endif /* RESOURCE_H */