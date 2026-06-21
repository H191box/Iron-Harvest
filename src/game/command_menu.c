/*
 * Iron Harvest: Tactics — Old command_menu (STUB)
 */
#include "command_menu.h"
static u8 cmd_idx;
void cmd_menu_init(void) { cmd_idx = 0; }
void cmd_menu_update(void) { }
void cmd_menu_render(void) { }
bool cmd_menu_is_active(void) { return FALSE; }
void cmd_menu_execute_at_cursor(void) { }
void cmd_menu_execute(u8 i) { (void)i; }
u8 cmd_menu_current(void) { return 0; }
void cmd_menu_cycle_build(s8 d) { (void)d; }