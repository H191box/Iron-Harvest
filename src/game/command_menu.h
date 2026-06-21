#ifndef COMMAND_MENU_H
#define COMMAND_MENU_H
#include "gba_types.h"
void cmd_menu_init(void);
void cmd_menu_update(void);
void cmd_menu_render(void);
bool cmd_menu_is_active(void);
void cmd_menu_execute_at_cursor(void);
void cmd_menu_execute(u8 i);
u8 cmd_menu_current(void);
void cmd_menu_cycle_build(s8 d);
#endif