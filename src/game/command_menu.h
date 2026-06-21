/*
 * Iron Harvest: Advance — Command Menu
 * Bottom-screen command interface for selected units/buildings
 */

#ifndef COMMAND_MENU_H
#define COMMAND_MENU_H

#include "gba_types.h"

typedef enum {
    CMD_NONE = 0,
    CMD_MOVE,
    CMD_ATTACK,
    CMD_STOP,
    CMD_BUILD,
    CMD_TRAIN_WORKER,
    CMD_TRAIN_SOLDIER,
    CMD_TRAIN_HEAVY,
    CMD_TRAIN_TANK,
    CMD_BUILD_BARRACKS,
    CMD_BUILD_FACTORY,
    CMD_BUILD_TURRET,
    CMD_COUNT
} CommandType;

/* Command menu item */
typedef struct {
    CommandType cmd;
    const char *label;
} CmdItem;

void cmd_menu_init(void);
void cmd_menu_update(void);
void cmd_menu_render(void);

/* Get command items for current selection — returns count */
u8 cmd_menu_get_items(const CmdItem **out_items);

/* Execute command at given item index */
void cmd_menu_execute(u8 item_index);

/* Execute pending command at cursor position (call when A pressed in command mode) */
void cmd_menu_execute_at_cursor(void);

/* Cycle through build options with L/R */
void cmd_menu_cycle_build(int dir);

/* Check if command menu is active */
bool cmd_menu_is_active(void);

/* Get current pending command */
CommandType cmd_menu_current(void);

/* Set a pending command */
void cmd_menu_set_pending(CommandType cmd);

/* Cancel pending command */
void cmd_menu_cancel_pending(void);

#endif /* COMMAND_MENU_H */