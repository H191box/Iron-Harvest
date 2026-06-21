/*
 * Iron Harvest: Tactics — Game State Implementation
 * Manages title, base camp, battle, and transitions
 */

#include "game_state.h"
#include "system.h"
#include "input.h"
#include "timer.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "cursor.h"
#include "text_renderer.h"
#include "unit.h"
#include "movement.h"
#include "combat.h"
#include "battle_system.h"
#include "hud.h"
#include "enemy_ai.h"
#include "co_power.h"
#include "inventory.h"
#include "terrain.h"
#include "chapter_data.h"
#include "level_up.h"
#include "save.h"
#include "terrain_tiles.h"
#include "unit_sprites.h"
#include "ui_tactical.h"
#include "palettes.h"

static GameState state ALIGN4 = STATE_TITLE;
static u8 current_chapter ALIGN4 = 0;
static u8 camp_cursor ALIGN4 = 0;
static u8 classic_mode ALIGN4 = 0;

/* Title screen menu */
static u8 title_cursor ALIGN4 = 0;

GameState game_state_get(void) { return state; }

void game_state_init(void) {
    state = STATE_TITLE;
    current_chapter = 0;
}

/* ---- Title Screen ---- */
static void title_update(void) {
    if (INPUT_UP && title_cursor > 0) title_cursor--;
    if (INPUT_DOWN && title_cursor < 2) title_cursor++;

    if (INPUT_A) {
        switch (title_cursor) {
            case 0: /* New Game */
                current_chapter = 0;
                inventory_init();
                state = STATE_BASE_CAMP;
                camp_cursor = 0;
                break;
            case 1: /* Continue */
                if (save_exists()) {
                    current_chapter = save_get_progress();
                    if (current_chapter >= MAX_CHAPTERS) current_chapter = 0;
                    state = STATE_BASE_CAMP;
                    camp_cursor = 0;
                }
                break;
            case 2: /* Classic Mode toggle */
                classic_mode = !classic_mode;
                break;
        }
    }
}

static void title_render(void) {
    text_clear_all();
    text_draw_colored(2, 3, "IRON HARVEST", 1);
    text_draw_colored(4, 4, "  TACTICS", 4);

    text_draw_colored(6, 3, "--------", 7);

    /* Menu items */
    const char *items[] = {"New Game", "Continue", "Classic:"};
    for (int i = 0; i < 3; i++) {
        u8 pal = (i == title_cursor) ? 4 : 0;
        text_draw_colored(7, 7 + (u8)i, items[i], pal);
    }

    /* Classic mode status */
    text_draw_colored(14, 9, classic_mode ? "ON" : "OFF", classic_mode ? 2 : 3);

    text_draw(5, 13, "D-Pad:Move A:Select");
    text_draw_colored(7, 16, "v1.0 Tactics", 7);
}

/* ---- Base Camp ---- */
static void camp_update(void) {
    if (INPUT_UP && camp_cursor > 0) camp_cursor--;
    if (INPUT_DOWN && camp_cursor < 3) camp_cursor++;

    if (INPUT_A) {
        switch (camp_cursor) {
            case 0: /* Start Battle */
                game_start_battle(current_chapter);
                break;
            case 1: /* Shop */
                state = STATE_SHOP;
                break;
            case 2: /* Save */
                save_mark_completed(current_chapter);
                state = STATE_SAVE_LOAD;
                break;
            case 3: /* Inventory */
                state = STATE_SAVE_LOAD; /* Stub — reuse */
                break;
        }
    }
    if (INPUT_B) {
        state = STATE_TITLE;
    }
}

static void camp_render(void) {
    text_clear_all();
    text_draw_colored(3, 1, "BASE CAMP", 1);

    /* Chapter info */
    text_draw(1, 3, "Chapter ");
    text_draw_int(8, 3, (s32)(current_chapter + 1));
    text_draw(10, 3, ": ");
    text_draw_colored(12, 3, chapter_name(current_chapter), 4);

    /* Party roster */
    text_draw(1, 5, "Party:");
    text_draw_colored(7, 5, "-----------", 7);

    /* Show party members */
    u8 row = 6;
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get((s8)i);
        if (u && u->faction == FACTION_PLAYER && u->active && u->state != USTATE_DEAD) {
            if (row >= 14) break;
            const ClassDef *cd = class_get(u->class_id);
            text_draw(2, row, u->name);
            text_draw(9, row, cd->name);
            text_draw(16, row, "Lv");
            text_draw_int(18, row, (s32)u->level);
            text_draw(20, row, "HP");
            text_draw_int(22, row, (s32)u->hp);
            text_draw(24, row, "/");
            text_draw_int(25, row, (s32)u->max_hp);
            row++;
        }
    }

    /* Gold */
    text_draw(1, 15, "Gold:");
    text_draw_int_colored(6, 15, (s32)inventory_get_gold(), 4);

    /* Menu */
    const char *menu[] = {"Start Battle", "Shop", "Save", "Items"};
    for (int i = 0; i < 4; i++) {
        u8 pal = (i == camp_cursor) ? 4 : 0;
        text_draw_colored(20, 6 + (u8)i, menu[i], pal);
    }

    text_draw(5, 18, "A:Select B:Back");
}

/* ---- Battle State ---- */
static void battle_update_wrap(void) {
    battle_update();

    /* Cursor movement in player phase */
    BattleState bs = battle_get_state();
    if (bs == BATTLE_PLAYER_PHASE || bs == BATTLE_SHOW_MOVE_RANGE || bs == BATTLE_SHOW_ATTACK_RANGE) {
        if (INPUT_UP)    cursor_move(0, -1);
        if (INPUT_DOWN)  cursor_move(0, 1);
        if (INPUT_LEFT)  cursor_move(-1, 0);
        if (INPUT_RIGHT) cursor_move(1, 0);
    }

    /* Check victory/defeat from battle system */
    if (bs == BATTLE_VICTORY) {
        if (INPUT_A || INPUT_START) {
            /* Advance chapter */
            current_chapter++;
            if (current_chapter >= MAX_CHAPTERS) {
                state = STATE_TITLE;
            } else {
                state = STATE_BASE_CAMP;
                camp_cursor = 0;
            }
            spr_clear_all();
        }
    } else if (bs == BATTLE_DEFEAT) {
        if (INPUT_A || INPUT_START) {
            state = STATE_BASE_CAMP;
            camp_cursor = 0;
            spr_clear_all();
        }
    }

    /* START to end turn early */
    if (INPUT_START && (bs == BATTLE_PLAYER_PHASE || bs == BATTLE_SHOW_MOVE_RANGE)) {
        movement_clear();
        battle_set_selected(-1);
        battle_end_player_turn();
    }
}

static void battle_render_wrap(void) {
    /* Render terrain */
    tilemap_render(0, 0);

    /* Render units */
    unit_render_all(0, 0);

    /* Render cursor */
    cursor_render(0, 0);

    /* Render battle UI (forecast, menus, etc.) */
    battle_render();

    /* Render HUD */
    hud_render();

    /* Flush sprites */
    spr_update();
}

/* ---- Main Dispatchers ---- */

void game_state_update(void) {
    switch (state) {
        case STATE_TITLE:         title_update(); break;
        case STATE_BASE_CAMP:     camp_update(); break;
        case STATE_BATTLE:        battle_update_wrap(); break;
        case STATE_SHOP:
        case STATE_SAVE_LOAD:
            if (INPUT_B || INPUT_A) {
                state = STATE_BASE_CAMP;
                camp_cursor = 0;
            }
            text_clear_all();
            text_draw(5, 8, "Stub Screen");
            text_draw(5, 10, "Press A/B");
            break;
        default: break;
    }
}

void game_state_render(void) {
    switch (state) {
        case STATE_TITLE:         title_render(); break;
        case STATE_BASE_CAMP:     camp_render(); break;
        case STATE_BATTLE:        battle_render_wrap(); break;
        case STATE_SHOP:
            text_clear_all();
            text_draw_colored(4, 3, "SHOP", 4);
            text_draw(3, 6, "Coming soon!");
            text_draw(5, 10, "Press A/B");
            break;
        case STATE_SAVE_LOAD:
            text_clear_all();
            text_draw_colored(4, 3, "ITEMS/SAVE", 4);
            text_draw(3, 6, "Save slot used!");
            text_draw(5, 10, "Press A/B");
            break;
        default:
            text_clear_all();
            text_draw(5, 8, "...");
            break;
    }
}

void game_start_battle(u8 chapter_id) {
    current_chapter = chapter_id;

    /* Clear sprites and systems */
    spr_clear_all();
    unit_init();
    movement_clear();
    combat_init();
    cursor_init();

    /* Load all graphics */
    terrain_tiles_load();
    unit_sprites_load();
    ui_tactical_load();
    palettes_load();

    /* Init battle */
    battle_init(chapter_id);

    state = STATE_BATTLE;
}

void game_return_to_camp(void) {
    state = STATE_BASE_CAMP;
    camp_cursor = 0;
    spr_clear_all();
}