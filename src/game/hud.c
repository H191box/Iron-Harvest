/*
 * Iron Harvest: Tactics — HUD Implementation
 */

#include "hud.h"
#include "text_renderer.h"
#include "unit.h"
#include "class_data.h"
#include "inventory.h"
#include "co_power.h"
#include "battle_system.h"
#include "chapter_data.h"

static u8 current_chapter ALIGN4 = 0;

void hud_init(void) {
    current_chapter = 0;
}

void hud_update(void) {
    /* Nothing frame-dependent */
}

void hud_render(void) {
    /* Top bar (2 tiles = 16px, using 2 rows of 8px text) */
    text_clear(0, 0, 30, 2);

    /* Chapter name */
    text_draw_colored(0, 0, chapter_name(current_chapter), 1);

    /* Turn counter */
    text_draw(16, 0, "Turn:");
    text_draw_int(21, 0, (s32)battle_get_turn());

    /* Gold */
    text_draw(25, 0, "G:");
    text_draw_int_colored(27, 0, (s32)inventory_get_gold(), 4);

    /* CO Power meter */
    text_draw(0, 1, "CO:");
    u8 meter = co_power_meter();
    text_draw_int(3, 1, (s32)meter);
    if (co_power_ready()) {
        text_draw_colored(6, 1, "RDY", 3);
    }

    /* Player phase indicator */
    BattleState bs = battle_get_state();
    if (bs <= BATTLE_SHOW_ACTION_MENU) {
        text_draw_colored(22, 1, "Player", 3);
    } else if (bs == BATTLE_ENEMY_PHASE || bs == BATTLE_ENEMY_STEP) {
        text_draw_colored(22, 1, "Enemy", 2);
    }

    /* Bottom info bar (3 rows) */
    text_clear(0, 18, 30, 3);

    s8 sel = battle_get_selected();
    if (sel >= 0) {
        hud_render_unit_info(sel);
    } else {
        /* Show cursor tile info */
        u8 cx, cy;
        cursor_get_pos(&cx, &cy);
        s8 uid = unit_at(cx, cy);
        if (uid >= 0) {
            hud_render_unit_info(uid);
        } else {
            text_draw(1, 19, "D-Pad:Move");
            text_draw(1, 20, "A:Select B:Back");
        }
    }
}

void hud_render_unit_info(s8 unit_id) {
    Unit *u = unit_get(unit_id);
    if (!u) return;

    const ClassDef *cd = class_get(u->class_id);

    /* Name and class */
    text_draw(1, 18, u->name);
    text_draw(9, 18, cd->name);

    /* Level */
    text_draw(16, 18, "Lv");
    text_draw_int(18, 18, (s32)u->level);

    /* HP */
    text_draw(1, 19, "HP:");
    text_draw_int(4, 19, (s32)u->hp);
    text_draw(7, 19, "/");
    text_draw_int(8, 19, (s32)u->max_hp);

    /* Stats */
    text_draw(12, 19, "ATK:");
    text_draw_int(16, 19, (s32)u->atk);
    text_draw(19, 19, "DEF:");
    text_draw_int(23, 19, (s32)u->def);

    /* MOV/RNG */
    text_draw(1, 20, "MOV:");
    text_draw_int(5, 20, (s32)u->mov);
    text_draw(8, 20, "RNG:");
    text_draw_int(12, 20, (s32)u->rng);

    /* XP */
    text_draw(16, 20, "XP:");
    text_draw_int(19, 20, (s32)u->xp);

    /* Status effects */
    if (u->status) {
        if (u->status & STATUS_POISON) text_draw_colored(23, 20, "PSN", 2);
        if (u->status & STATUS_SLEEP) text_draw_colored(23, 20, "SLP", 5);
        if (u->status & STATUS_BOOST) text_draw_colored(23, 20, "BST", 3);
        if (u->status & STATUS_SHIELD) text_draw_colored(23, 20, "SHD", 1);
    }

    /* Faction indicator */
    if (u->faction == FACTION_ENEMY) {
        text_draw_colored(26, 18, "ENEMY", 2);
    }

    /* Commander marker */
    if (u->is_commander) {
        text_draw_colored(26, 19, "CMDR", 4);
    }
}