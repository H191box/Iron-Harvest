/*
 * Iron Harvest: Advance — Game State Implementation
 */

#include "game_state.h"
#include "system.h"
#include "input.h"
#include "timer.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "cursor.h"
#include "minimap.h"
#include "text_renderer.h"
#include "unit.h"
#include "building.h"
#include "resource.h"
#include "combat.h"
#include "selection.h"
#include "command_menu.h"
#include "hud.h"
#include "ai_controller.h"
#include "pathfinding.h"
#include "map_data.h"
#include "palettes.h"
#include "tiles.h"
#include "unit_sprites.h"
#include "building_sprites.h"
#include "ui_sprites.h"

static GameState state ALIGN4 = STATE_TITLE;
static s16 cam_x ALIGN4 = 0;
static s16 cam_y ALIGN4 = 0;
static u8 current_map ALIGN4 = 0;
static u8 selected_cmd_index ALIGN4 = 0;

/* Camera scroll speed */
#define CAM_SCROLL_SPEED 4
#define CAM_MARGIN 24

void game_state_init(void) {
    state = STATE_TITLE;
}

GameState game_state_get(void) {
    return state;
}

void game_start_new(u8 map_id) {
    current_map = map_id;

    /* Clear everything */
    spr_clear_all();
    unit_init();
    building_init();
    resource_init();
    path_init();
    selection_init();
    cmd_menu_init();
    cursor_init();

    /* Load map */
    map_load(map_id);

    /* Create player HQ */
    building_create(BLDG_HQ, map_player_start_x(map_id),
                    map_player_start_y(map_id), FACTION_PLAYER);

    /* Create enemy HQ */
    building_create(bldg_type_for_faction(BLDG_HQ, FACTION_ENEMY),
                    map_enemy_start_x(map_id),
                    map_enemy_start_y(map_id), FACTION_ENEMY);

    /* Add resource deposits from map data */
    for (int i = 0; i < map_resource_count(map_id); i++) {
        u8 rx, ry;
        u16 amount;
        map_get_resource(map_id, i, &rx, &ry, &amount);
        resource_add_deposit(rx, ry, amount);
    }

    /* Give starting workers */
    u8 px = map_player_start_x(map_id);
    u8 py = map_player_start_y(map_id);
    unit_create(UNIT_TYPE_WORKER, px + 2, py, FACTION_PLAYER);
    unit_create(UNIT_TYPE_WORKER, px, py + 2, FACTION_PLAYER);

    /* Enemy starting workers */
    u8 ex = map_enemy_start_x(map_id);
    u8 ey = map_enemy_start_y(map_id);
    unit_create(UNIT_TYPE_WORKER, ex + 2, ey, FACTION_ENEMY);
    unit_create(UNIT_TYPE_WORKER, ex, ey + 2, FACTION_ENEMY);

    /* Initialize AI */
    ai_init(AI_NORMAL);

    /* Center camera on player HQ */
    cam_x = TILE_TO_PX(px) - (SCREEN_WIDTH / 2);
    cam_y = TILE_TO_PX(py) - (SCREEN_HEIGHT / 2);

    /* Load all graphics */
    tiles_load();
    unit_sprites_load();
    building_sprites_load();
    ui_sprites_load();
    palettes_load();

    state = STATE_PLAYING;
}

/* ---- Title Screen ---- */
static void title_update(void) {
    if (INPUT_START || INPUT_A) {
        game_start_new(0);
    }
}

static void title_render(void) {
    text_clear_all();
    text_draw_colored(3, 5, "IRON HARVEST", 1);
    text_draw_colored(4, 6, "  ADVANCE", 2);
    text_draw(5, 9, "The First GBA RTS");
    text_draw(4, 12, "Press START");
    text_draw(2, 14, "D-Pad:Move Cursor");
    text_draw(2, 15, "A:Select/Confirm");
    text_draw(2, 16, "B:Cancel");
    text_draw(2, 17, "L/R:Cycle Cmds");
    text_draw_colored(6, 19, "v1.0", 0);
}

/* ---- Playing State ---- */
static void playing_handle_input(void) {
    /* Cursor movement with D-pad */
    if (INPUT_UP)    cursor_move(0, -1);
    if (INPUT_DOWN)  cursor_move(0, 1);
    if (INPUT_LEFT)  cursor_move(-1, 0);
    if (INPUT_RIGHT) cursor_move(1, 0);

    /* A button */
    if (INPUT_A) {
        if (cmd_menu_is_active()) {
            cmd_menu_execute_at_cursor();
        } else {
            /* Check if cursor is on a command in bottom bar */
            u8 cx, cy;
            cursor_get_pos(&cx, &cy);
            /* Only select if cursor is in game area (not UI) */
            if (cy < 15) {
                selection_select_at_cursor();
            } else {
                /* Try to execute command at index */
                cmd_menu_execute(selected_cmd_index);
            }
        }
    }

    /* B button — cancel */
    if (INPUT_B) {
        if (cmd_menu_is_active()) {
            cmd_menu_cancel_pending();
        } else {
            selection_deselect();
        }
    }

    /* START — pause */
    if (INPUT_START) {
        state = STATE_PAUSED;
    }

    /* L/R — cycle commands */
    if (INPUT_L) {
        if (cmd_menu_is_active() && cmd_menu_current() >= CMD_BUILD_BARRACKS) {
            cmd_menu_cycle_build(-1);
        } else if (selected_cmd_index > 0) {
            selected_cmd_index--;
        }
    }
    if (INPUT_R) {
        if (cmd_menu_is_active() && cmd_menu_current() >= CMD_BUILD_BARRACKS) {
            cmd_menu_cycle_build(1);
        } else {
            const CmdItem *items;
            u8 count = cmd_menu_get_items(&items);
            if (selected_cmd_index < count - 1) {
                selected_cmd_index++;
            }
        }
    }

    /* SELECT — send worker to harvest at cursor */
    if (INPUT_SELECT) {
        Selection *s = selection_get();
        if (s->type == SEL_UNIT) {
            Unit *u = selection_get_unit();
            if (u && u->type == UNIT_TYPE_WORKER) {
                u8 cx, cy;
                cursor_get_pos(&cx, &cy);
                unit_command_harvest(s->unit_id, cx, cy);
            }
        }
    }
}

static void playing_update(void) {
    playing_handle_input();

    /* Camera scrolling: follow cursor when near edges */
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);
    s16 cursor_px = TILE_TO_PX(cx);
    s16 cursor_py = TILE_TO_PX(cy);

    s16 screen_cx = cursor_px - cam_x;
    s16 screen_cy = cursor_py - cam_y;

    if (screen_cx < CAM_MARGIN)        cam_x -= CAM_SCROLL_SPEED;
    if (screen_cx > SCREEN_WIDTH - CAM_MARGIN)  cam_x += CAM_SCROLL_SPEED;
    if (screen_cy < CAM_MARGIN)        cam_y -= CAM_SCROLL_SPEED;
    if (screen_cy > SCREEN_HEIGHT - CAM_MARGIN) cam_y += CAM_SCROLL_SPEED;

    /* Clamp camera */
    s16 max_x = (MAP_WIDTH * TILE_SIZE) - SCREEN_WIDTH;
    s16 max_y = (MAP_HEIGHT * TILE_SIZE) - SCREEN_HEIGHT;
    if (max_x < 0) max_x = 0;
    if (max_y < 0) max_y = 0;
    cam_x = CLAMP(cam_x, 0, max_x);
    cam_y = CLAMP(cam_y, 0, max_y);

    /* Update game systems */
    cursor_update();
    selection_update();
    cmd_menu_update();
    unit_update_all();
    building_update_all();
    combat_update_all();
    ai_update();

    /* Check victory */
    u8 result = combat_check_victory();
    if (result == 1) {
        state = STATE_GAME_OVER_WIN;
    } else if (result == 2) {
        state = STATE_GAME_OVER_LOSE;
    }

    timer_tick_update();
}

static void playing_render(void) {
    /* Render terrain */
    tilemap_render(cam_x, cam_y);

    /* Render buildings (on BG1 — but we use sprites for simplicity) */
    building_render_all(cam_x, cam_y);

    /* Render units */
    unit_render_all(cam_x, cam_y);

    /* Render cursor */
    cursor_render();

    /* Update minimap */
    minimap_update(cam_x, cam_y);
    minimap_render();

    /* Render HUD */
    hud_render();

    /* Render command menu */
    cmd_menu_render();

    /* Flush sprites */
    spr_update();
}

/* ---- Pause Screen ---- */
static void pause_update(void) {
    if (INPUT_START || INPUT_B) {
        state = STATE_PLAYING;
    }
    if (INPUT_A) {
        /* Quit to title */
        state = STATE_TITLE;
    }
}

static void pause_render(void) {
    text_clear_all();
    text_draw_colored(8, 7, "PAUSED", 1);
    text_draw(6, 10, "START: Resume");
    text_draw(6, 12, "A: Quit to Title");
}

/* ---- Game Over ---- */
static void gameover_update(void) {
    if (INPUT_START || INPUT_A) {
        state = STATE_TITLE;
    }
}

static void gameover_render(void) {
    text_clear_all();
    if (state == STATE_GAME_OVER_WIN) {
        text_draw_colored(5, 6, "VICTORY!", 2);
        text_draw(3, 9, "The Iron Legion");
        text_draw(3, 10, "triumphs!");
    } else {
        text_draw_colored(4, 6, "DEFEAT!", 1);
        text_draw(3, 9, "The Solar Empire");
        text_draw(3, 10, "has conquered!");
    }
    text_draw(5, 14, "Press START");
}

/* ---- Main State Dispatchers ---- */

void game_state_update(void) {
    switch (state) {
        case STATE_TITLE:         title_update(); break;
        case STATE_PLAYING:       playing_update(); break;
        case STATE_PAUSED:        pause_update(); break;
        case STATE_GAME_OVER_WIN:
        case STATE_GAME_OVER_LOSE: gameover_update(); break;
    }
}

void game_state_render(void) {
    switch (state) {
        case STATE_TITLE:         title_render(); break;
        case STATE_PLAYING:       playing_render(); break;
        case STATE_PAUSED:        pause_render(); break;
        case STATE_GAME_OVER_WIN:
        case STATE_GAME_OVER_LOSE: gameover_render(); break;
    }
}

void game_state_handle_input(void) {
    /* Input is handled in each state's update */
}