/*
 * Iron Harvest: Tactics — Battle System Implementation
 * Core battle flow manager
 */

#include "battle_system.h"
#include "unit.h"
#include "movement.h"
#include "combat.h"
#include "enemy_ai.h"
#include "co_power.h"
#include "tilemap.h"
#include "terrain.h"
#include "cursor.h"
#include "inventory.h"
#include "chapter_data.h"
#include "class_data.h"
#include "level_up.h"
#include "text_renderer.h"
#include "hud.h"

static BattleState bstate ALIGN4 = BATTLE_INIT;
static s8 selected_unit ALIGN4 = -1;
static s8 selected_target ALIGN4 = -1;
static u8 turn_number ALIGN4 = 1;
static u8 chapter_id ALIGN4 = 0;
static u8 action_cursor ALIGN4 = 0;
static u16 anim_timer ALIGN4 = 0;
static bool classic_mode ALIGN4 = FALSE;

/* Combat animation data */
static s16 combat_atk_damage ALIGN4 = 0;
static s16 combat_def_damage ALIGN4 = 0;
static s8 combat_weapon_adv ALIGN4 = 0;

/* Forecast data for display */
static CombatForecast forecast ALIGN4;

void battle_init(u8 ch_id) {
    chapter_id = ch_id;
    bstate = BATTLE_PLAYER_PHASE;
    selected_unit = -1;
    selected_target = -1;
    turn_number = 1;
    action_cursor = 0;
    anim_timer = 0;

    unit_init();
    movement_clear();
    combat_init();
    co_power_init();
    enemy_ai_init(AI_NORMAL);
    terrain_init();

    /* Load chapter data */
    chapter_load(ch_id);

    /* Reset all player units to ready */
    unit_reset_turn(FACTION_PLAYER);
}

BattleState battle_get_state(void) { return bstate; }
s8 battle_get_selected(void) { return selected_unit; }
void battle_set_selected(s8 id) { selected_unit = id; }
u8 battle_get_turn(void) { return turn_number; }

void battle_end_player_turn(void) {
    movement_clear();
    selected_unit = -1;
    bstate = BATTLE_ENEMY_PHASE;
    unit_reset_turn(FACTION_ENEMY);
    enemy_ai_start_phase();
    co_power_update();
}

void battle_combat_done(void) {
    if (combat_def_damage > 0 && selected_target >= 0) {
        /* Counter-attack message could go here */
    }

    bstate = BATTLE_TURN_START;
    anim_timer = 0;

    /* Check victory after combat */
    u8 result = combat_check_victory();
    if (result == 1) { bstate = BATTLE_VICTORY; return; }
    if (result == 2) { bstate = BATTLE_DEFEAT; return; }
}

/* ---- Internal: Player phase helpers ---- */

static void player_select_unit(void) {
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);
    s8 uid = unit_at(cx, cy);

    if (uid >= 0) {
        Unit *u = unit_get(uid);
        if (u && u->faction == FACTION_PLAYER && u->state == USTATE_READY) {
            selected_unit = uid;
            movement_calc_range(uid);
            bstate = BATTLE_SHOW_MOVE_RANGE;
            cursor_set_state(CURSOR_MOVE);
            return;
        }
    }
    /* Pressed A on empty/enemy tile during SELECT_UNIT — do nothing */
}

static void player_move_unit(void) {
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);

    if (movement_in_range(cx, cy)) {
        Unit *u = unit_get(selected_unit);
        if (u) {
            u->x = cx;
            u->y = cy;
            u->has_moved = TRUE;
            u->anim_x = (s16)TILE_TO_PX(cx);
            u->anim_y = (s16)TILE_TO_PX(cy);
        }
        movement_clear();

        /* Show attack range */
        movement_calc_attack_range(selected_unit, cx, cy);

        /* Check if there are targets in range */
        bool has_targets = FALSE;
        for (int y = 0; y < MAP_HEIGHT && !has_targets; y++) {
            for (int x = 0; x < MAP_WIDTH && !has_targets; x++) {
                if (movement_in_attack_range((u8)x, (u8)y)) has_targets = TRUE;
            }
        }

        if (has_targets) {
            bstate = BATTLE_SHOW_ATTACK_RANGE;
            cursor_set_state(CURSOR_ATTACK);
        } else {
            /* No targets — go straight to action menu */
            bstate = BATTLE_SHOW_ACTION_MENU;
            action_cursor = 0;
        }
    }
}

static void player_select_target(void) {
    u8 cx, cy;
    cursor_get_pos(&cx, &cy);

    if (movement_in_attack_range(cx, cy)) {
        selected_target = unit_at(cx, cy);
        if (selected_target >= 0) {
            /* Show combat forecast */
            forecast = combat_forecast(selected_unit, selected_target);
            bstate = BATTLE_FORECAST;
            anim_timer = 0;
        }
    }
}

static void player_execute_attack(void) {
    combat_resolve(selected_unit, selected_target);
    bstate = BATTLE_COMBAT_ANIM;
    anim_timer = 0;
    combat_atk_damage = forecast.atk_damage;
    combat_def_damage = forecast.def_damage;
    combat_weapon_adv = forecast.weapon_adv;
    movement_clear();
}

static void player_wait(void) {
    Unit *u = unit_get(selected_unit);
    if (u) {
        u->state = USTATE_DONE;
        u->has_acted = TRUE;
    }
    movement_clear();
    selected_unit = -1;
    bstate = BATTLE_PLAYER_PHASE;
    cursor_set_state(CURSOR_SELECT);
}

static void player_use_special(void) {
    Unit *u = unit_get(selected_unit);
    if (!u || u->special_cooldown > 0) return;

    const ClassDef *cd = class_get(u->class_id);

    switch (cd->special) {
        case SPECIAL_BOOST:
            unit_apply_status(selected_unit, STATUS_BOOST, 2);
            u->special_cooldown = 3;
            break;
        case SPECIAL_SHIELD:
            unit_apply_status(selected_unit, STATUS_SHIELD, 1);
            u->special_cooldown = 3;
            break;
        case SPECIAL_HEAL:
            /* Heal adjacent ally with lowest HP */
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    s8 aid = unit_at(u->x + (u8)dx, u->y + (u8)dy);
                    if (aid >= 0) {
                        Unit *ally = unit_get(aid);
                        if (ally && ally->faction == FACTION_PLAYER && ally->hp < ally->max_hp) {
                            unit_heal(aid, 15);
                        }
                    }
                }
            }
            u->special_cooldown = 3;
            break;
        default:
            /* Other specials handled differently */
            u->special_cooldown = 3;
            break;
    }

    u->state = USTATE_DONE;
    movement_clear();
    selected_unit = -1;
    bstate = BATTLE_PLAYER_PHASE;
    cursor_set_state(CURSOR_SELECT);
}

/* ---- Main Update ---- */

void battle_update(void) {
    switch (bstate) {
        case BATTLE_PLAYER_PHASE:
            /* Wait for player to select a unit */
            if (INPUT_A) {
                player_select_unit();
            }
            /* Check if all player units are done */
            if (unit_count_ready(FACTION_PLAYER) == 0) {
                battle_end_player_turn();
            }
            break;

        case BATTLE_SHOW_MOVE_RANGE:
            if (INPUT_B) {
                /* Cancel — back to select */
                movement_clear();
                selected_unit = -1;
                bstate = BATTLE_PLAYER_PHASE;
                cursor_set_state(CURSOR_SELECT);
            } else if (INPUT_A) {
                /* Check if pressing on the same tile (stay in place) */
                u8 cx, cy;
                cursor_get_pos(&cx, &cy);
                Unit *u = unit_get(selected_unit);
                if (u && cx == u->x && cy == u->y) {
                    /* Stay in place */
                    movement_clear();
                    movement_calc_attack_range(selected_unit, cx, cy);
                    bstate = BATTLE_SHOW_ATTACK_RANGE;
                    cursor_set_state(CURSOR_ATTACK);
                } else {
                    player_move_unit();
                }
            }
            break;

        case BATTLE_SHOW_ATTACK_RANGE:
            if (INPUT_B) {
                /* Cancel move — go back to move range */
                movement_clear();
                Unit *u = unit_get(selected_unit);
                if (u && u->has_moved) {
                    /* Can't undo move, go to action menu */
                    bstate = BATTLE_SHOW_ACTION_MENU;
                    action_cursor = 0;
                } else {
                    bstate = BATTLE_SHOW_MOVE_RANGE;
                    movement_calc_range(selected_unit);
                    cursor_set_state(CURSOR_MOVE);
                }
            } else if (INPUT_A) {
                player_select_target();
            }
            break;

        case BATTLE_FORECAST:
            /* Show combat forecast, A to confirm, B to cancel */
            if (INPUT_A) {
                player_execute_attack();
            } else if (INPUT_B) {
                bstate = BATTLE_SHOW_ATTACK_RANGE;
            }
            break;

        case BATTLE_COMBAT_ANIM:
            anim_timer++;
            if (anim_timer > 30) {
                battle_combat_done();
            }
            break;

        case BATTLE_SHOW_ACTION_MENU:
            if (INPUT_UP && action_cursor > 0) action_cursor--;
            if (INPUT_DOWN && action_cursor < 3) action_cursor++;

            if (INPUT_A) {
                switch (action_cursor) {
                    case 0: /* Wait */
                        player_wait();
                        break;
                    case 1: /* Special */
                        player_use_special();
                        break;
                    case 2: /* Item */
                        player_wait(); /* Stub — same as wait */
                        break;
                    case 3: /* End Turn */
                        battle_end_player_turn();
                        break;
                }
            }
            if (INPUT_B) {
                /* Cancel — try to go back to attack range */
                movement_clear();
                movement_calc_attack_range(selected_unit,
                    unit_get(selected_unit)->x, unit_get(selected_unit)->y);
                bstate = BATTLE_SHOW_ATTACK_RANGE;
                cursor_set_state(CURSOR_ATTACK);
            }
            break;

        case BATTLE_ENEMY_PHASE:
            if (enemy_ai_step()) {
                /* All enemies done — start new turn */
                turn_number++;
                unit_reset_turn(FACTION_PLAYER);
                bstate = BATTLE_PLAYER_PHASE;
                cursor_set_state(CURSOR_SELECT);
            }
            break;

        case BATTLE_VICTORY:
        case BATTLE_DEFEAT:
            if (INPUT_A || INPUT_START) {
                /* Return to base camp (handled by game_state) */
            }
            break;

        default:
            break;
    }
}

/* ---- Main Render ---- */

void battle_render(void) {
    /* Render movement highlights */
    if (bstate == BATTLE_SHOW_MOVE_RANGE ||
        bstate == BATTLE_SHOW_ATTACK_RANGE) {
        movement_render(0, 0);
    }

    /* Render combat forecast */
    if (bstate == BATTLE_FORECAST) {
        text_clear(4, 5, 22, 6);
        text_draw(5, 5, "=== COMBAT ===");

        if (selected_unit >= 0) {
            Unit *atk = unit_get(selected_unit);
            if (atk) {
                text_draw(5, 6, atk->name);
                text_draw(5, 7, "DMG:");
                text_draw_int(9, 7, (s32)forecast.atk_damage);
            }
        }
        if (selected_target >= 0) {
            Unit *def = unit_get(selected_target);
            if (def) {
                text_draw(14, 6, def->name);
                text_draw(14, 7, "DMG:");
                text_draw_int(18, 7, (s32)forecast.def_damage);
            }
        }

        /* Weapon advantage indicator */
        if (forecast.weapon_adv > 0) {
            text_draw_colored(5, 8, "Advantage!", 3);
        } else if (forecast.weapon_adv < 0) {
            text_draw_colored(5, 8, "Disadvant.", 2);
        } else {
            text_draw(5, 8, "Neutral");
        }

        text_draw(5, 9, "A:Fight B:Back");
    }

    /* Render action menu */
    if (bstate == BATTLE_SHOW_ACTION_MENU) {
        text_clear(12, 3, 10, 6);
        text_draw(13, 3, "Action:");
        const char *actions[] = {"Wait", "Special", "Item", "EndTurn"};
        for (int i = 0; i < 4; i++) {
            u8 pal = (i == action_cursor) ? 4 : 0;
            text_draw_colored(13, 4 + (u8)i, actions[i], pal);
        }
    }

    /* Render combat animation */
    if (bstate == BATTLE_COMBAT_ANIM) {
        text_clear(6, 6, 12, 3);
        if (anim_timer < 15) {
            text_draw_colored(7, 7, "ATTACK!", 2);
        } else {
            text_draw_colored(7, 7, "-hit-", 4);
        }
    }

    /* Victory/Defeat screen */
    if (bstate == BATTLE_VICTORY) {
        text_clear_all();
        text_draw_colored(6, 6, "VICTORY!", 3);
        text_draw(5, 9, "Press A");
    } else if (bstate == BATTLE_DEFEAT) {
        text_clear_all();
        text_draw_colored(5, 6, "DEFEAT!", 2);
        text_draw(5, 9, "Press A");
    }
}