#ifndef RESOURCE_H
#define RESOURCE_H
#include "gba_types.h"
void resource_init(void);
u16 resource_get(u8 f);
void resource_deposit(u8 f, u16 a);
void resource_add_deposit(u8 x, u8 y, u16 a);
u8 resource_take(u8 x, u8 y, u8 a);
bool resource_deposit_at(u8 x, u8 y);
#endif