/*
 * Iron Harvest: Tactics — Old resource (STUB)
 */
#include "resource.h"
void resource_init(void) { }
u16 resource_get(u8 f) { (void)f; return 0; }
void resource_deposit(u8 f, u16 a) { (void)f; (void)a; }
void resource_add_deposit(u8 x, u8 y, u16 a) { (void)x; (void)y; (void)a; }
u8 resource_take(u8 x, u8 y, u8 a) { (void)x; (void)y; (void)a; return 0; }
bool resource_deposit_at(u8 x, u8 y) { (void)x; (void)y; return FALSE; }