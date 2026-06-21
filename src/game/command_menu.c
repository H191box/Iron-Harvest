/*
 * Iron Harvest: Advance — Command Menu Implementation
 */

#include "command_menu.h"
#include "selection.h"
#include "unit.h"
#include "unit_types.h"
#include "building.h"
#include "building_types.h"
#include "cursor.h"
#include "resource.h"
#include "text_renderer.h"
#include "tilemap.h"

static CommandType pending_cmd ALIGN4 = CMD_NONE;

/* Helper to get unit id from selection */
static s8 get_sel_unit_id(void) {
    Selection *s = selection_get();
    return (s->type == SEL_UNIT) ? s->unit_id : -1;
}

static s8 get_sel_bldg_id(void) {
    Selection *s = selection_get();
    return (s->type == SEL_BUILDING) ? s->building_id : -1;
}

/* Command arrays */
static const CmdItem unit_cmds[] = {
    { CMD_MOVE,   "Move" },
    { CMD_ATTACK, "Attk" },
    { CMD_STOP,   "Stop" },
};
#define UNIT_CMD_COUNT 3

static const CmdItem worker_cmds[] = {
    { CMD_MOVE,   "Move" },
    { CMD_ATTACK, "Attk" },
    { CMD_STOP,   "Stop" },
    { CMD_BUILD,  "Build" },
};
#define WORKER_CMD_COUNT 4

static const CmdItem hq_cmds[] = {
    { CMD_TRAIN_WORKER, "Worker" },
};
#define HQ_CMD_COUNT 1

static const CmdItem barracks_cmds[] = {
    { CMD_TRAIN_SOLDIER, "Soldier" },
    { CMD_TRAIN_HEAVY,   "H.Gun" },
};
#define BARRACKS_CMD_COUNT 2

static const CmdItem factory_cmds[] = {
    { CMD_TRAIN_TANK, "Tank" },
};
#define FACTORY_CMD_COUNT 1

void cmd_menu_init(void) {
    pending_cmd = CMD_NONE;
}

void cmd_menu_update(void) {
    if (pending_cmd >= CMD_BUILD_BARRACKS) {
        cursor_set_state(CURSOR_BUILD);
    } else if (pending_cmd == CMD_MOVE) {
        cursor_set_state(CURSOR_MOVE);
    } else if (pending_cmd == CMD_ATTACK) {
        cursor_set_state(CURSOR_ATTACK);
    } else {
        cursor_set_state(CURSOR_SELECT);
    }
}

u8 cmd_menu_get_items(const CmdItem **out_items) {
    Selection *s = selection_get();

    if (s->type == SEL_UNIT) {
        Unit *u = selection_get_unit();
        if (u && u->type == UNIT_TYPE_WORKER) {
            *out_items = worker_cmds;
            return WORKER_CMD_COUNT;
        }
        *out_items = unit_cmds;
        return UNIT_CMD_COUNT;
    }

    if (s->type == SEL_BUILDING) {
        Building *b = selection_get_building();
        if (!b || !b->is_complete) {
            *out_items = unit_cmds;
            return 0;
        }
        switch (b->type) {
            case BLDG_HQ:
                *out_items = hq_cmds;
                return HQ_CMD_COUNT;
            case BLDG_BARRACKS:
                *out_items = barracks_cmds;
                return BARRACKS_CMD_COUNT;
            case BLDG_FACTORY:
                *out_items = factory_cmds;
                return FACTORY_CMD_COUNT;
            default:
                *out_items = unit_cmds;
                return 0;
        }
    }

    *out_items = unit_cmds;
    return 0;
}

void cmd_menu_execute(u8 item_index) {
    Selection *s = selection_get();

    if (s->type == SEL_UNIT) {
        const CmdItem *items;
        u8 count = cmd_menu_get_items(&items);
        if (item_index >= count) return;

        CommandType cmd = items[item_index].cmd;
        switch (cmd) {
            case CMD_MOVE:   pending_cmd = CMD_MOVE; break;
            case CMD_ATTACK: pending_cmd = CMD_ATTACK; break;
            case CMD_STOP:   unit_command_stop(get_sel_unit_id()); break;
            case CMD_BUILD:  pending_cmd = CMD_BUILD_BARRACKS; break;
            default: break;
        }
    } else if (s->type == SEL_BUILDING) {
        const CmdItem *items;
        u8 count = cmd_menu_get_items(&items);
        if (item_index >= count) return;

        CommandType cmd = items[item_index].cmd;
        s8 bid = get_sel_bldg_id();
        switch (cmd) {
            case CMD_TRAIN_WORKER:  building_start_train(bid, 0); break;
            case CMD_TRAIN_SOLDIER: building_start_train(bid, 0); break;
            case CMD_TRAIN_HEAVY:   building_start_train(bid, 1); break;
            case CMD_TRAIN_TANK:    building_start_train(bid, 0); break;
            default: break;
        }
    }
}

void cmd_menu_execute_at_cursor(void) {
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);

    switch (pending_cmd) {
        case CMD_MOVE:
        {
            s8 uid = get_sel_unit_id();
            if (uid >= 0) unit_command_move(uid, cx, cy);
            pending_cmd = CMD_NONE;
            break;
        }
        case CMD_ATTACK:
        {
            s8 uid = get_sel_unit_id();
            if (uid >= 0) {
                for (int i = 0; i < MAX_UNITS; i++) {
                    Unit *t = unit_get((s8)i);
                    if (t && t->faction == FACTION_ENEMY &&
                        t->tile_x == cx && t->tile_y == cy) {
                        unit_command_attack(uid, (s8)i);
                        break;
                    }
                }
            }
            pending_cmd = CMD_NONE;
            break;
        }
        case CMD_BUILD_BARRACKS:
        case CMD_BUILD_FACTORY:
        case CMD_BUILD_TURRET:
        {
            BuildingTypeID btype = BLDG_HQ;
            u16 cost = 0;
            const char *bname = "?";
            switch (pending_cmd) {
                case CMD_BUILD_BARRACKS: btype = BLDG_BARRACKS; cost = 300; bname = "Barracks"; break;
                case CMD_BUILD_FACTORY:  btype = BLDG_FACTORY;  cost = 500; bname = "Factory";  break;
                case CMD_BUILD_TURRET:  btype = BLDG_TURRET;   cost = 200; bname = "Turret";   break;
                default: break;
            }
            if (building_is_place_valid(btype, cx, cy, FACTION_PLAYER) &&
                resource_get(FACTION_PLAYER) >= cost) {
                resource_spend(FACTION_PLAYER, cost);
                building_create(btype, cx, cy, FACTION_PLAYER);
            }
            pending_cmd = CMD_NONE;
            break;
        }
        default:
            pending_cmd = CMD_NONE;
            break;
    }
}

void cmd_menu_cycle_build(int dir) {
    if (pending_cmd < CMD_BUILD_BARRACKS) return;
    s8 idx = (s8)(pending_cmd - CMD_BUILD_BARRACKS);
    idx += dir;
    if (idx < 0) idx = 2;
    if (idx > 2) idx = 0;
    pending_cmd = (CommandType)(CMD_BUILD_BARRACKS + idx);
}

void cmd_menu_render(void) {
    text_clear(0, 17, 30, 3);

    const CmdItem *items;
    u8 count = cmd_menu_get_items(&items);
    if (count == 0) return;

    u8 x = 1;
    for (u8 i = 0; i < count && x < 28; i++) {
        text_draw(x, 18, items[i].label);
        x += 6;
    }

    if (pending_cmd != CMD_NONE) {
        text_draw_colored(1, 19, "[A]OK [B]No", 1);
    }

    if (pending_cmd >= CMD_BUILD_BARRACKS) {
        text_clear(0, 15, 30, 2);
        const char *bname = "???";
        u16 cost = 0;
        switch (pending_cmd) {
            case CMD_BUILD_BARRACKS: bname = "Barracks"; cost = 300; break;
            case CMD_BUILD_FACTORY:  bname = "Factory";  cost = 500; break;
            case CMD_BUILD_TURRET:  bname = "Turret";   cost = 200; break;
            default: break;
        }
        text_draw(1, 15, bname);
        text_draw_int(12, 15, (s32)cost);
        text_draw(16, 15, "Iron");
        text_draw_colored(1, 16, "L/R:Cycle A:Plc B:No", 1);
    }
}

bool cmd_menu_is_active(void) {
    return pending_cmd != CMD_NONE;
}

CommandType cmd_menu_current(void) {
    return pending_cmd;
}

void cmd_menu_set_pending(CommandType cmd) {
    pending_cmd = cmd;
}

void cmd_menu_cancel_pending(void) {
    pending_cmd = CMD_NONE;
    cursor_set_state(CURSOR_SELECT);
}