/*
 * Iron Harvest: Advance — HUD Implementation
 */

#include "hud.h"
#include "text_renderer.h"
#include "resource.h"
#include "selection.h"
#include "unit.h"
#include "unit_types.h"
#include "building.h"
#include "building_types.h"
#include "timer.h"

void hud_init(void) {
    /* Nothing extra needed */
}

void hud_update(void) {
    /* Nothing frame-dependent */
}

void hud_render(void) {
    /* Top bar: clear and redraw */
    text_clear(0, 0, 30, 2);

    /* Resource counter */
    text_draw(5, 0, "Iron:");
    text_draw_int_colored(10, 0, (s32)resource_get(FACTION_PLAYER), 1);

    /* Game timer */
    text_draw(20, 0, "Time:");
    text_draw_int(25, 0, (s32)timer_get_seconds());

    /* Bottom bar: selected entity info */
    hud_render_selection_info();
}

void hud_render_selection_info(void) {
    text_clear(0, 15, 30, 2);

    Selection *s = selection_get();

    if (s->type == SEL_UNIT) {
        Unit *u = selection_get_unit();
        if (!u) return;

        const UnitTypeDef *def = unit_type_get(u->type);
        text_draw(1, 15, def->name);
        text_draw(8, 15, "HP:");
        text_draw_int(11, 15, (s32)u->hp);
        text_draw_colored(14, 15, "/", 0);
        text_draw_int(15, 15, (s32)u->max_hp);

        /* State string */
        const char *state_str = "Idle";
        switch (u->state) {
            case UNIT_MOVING:     state_str = "Move"; break;
            case UNIT_ATTACKING:  state_str = "Attk"; break;
            case UNIT_HARVESTING: state_str = "Harv"; break;
            case UNIT_RETURNING:  state_str = "Retn"; break;
            case UNIT_DYING:      state_str = "Dead"; break;
            default: break;
        }
        text_draw_colored(1, 16, state_str, 1);

        /* Carry amount for workers */
        if (u->type == UNIT_TYPE_WORKER) {
            text_draw(7, 16, "Carry:");
            text_draw_int(13, 16, (s32)u->carry_amount);
        } else {
            text_draw(7, 16, "ATK:");
            text_draw_int(11, 16, (s32)u->atk);
            text_draw(14, 16, "DEF:");
            text_draw_int(18, 16, (s32)u->def);
        }
    } else if (s->type == SEL_BUILDING) {
        Building *b = selection_get_building();
        if (!b) return;

        const BuildingTypeDef *def = bldg_type_get(b->type);
        text_draw(1, 15, def->name);

        if (!b->is_complete) {
            text_draw(10, 15, "Building:");
            /* Progress bar */
            u8 pct = (u8)((b->build_progress * 10) / b->build_time);
            text_draw_int(19, 15, (s32)pct);
            text_draw(20, 15, "0%");
        } else {
            text_draw(10, 15, "HP:");
            text_draw_int(13, 15, (s32)b->hp);
            text_draw(16, 15, "/");
            text_draw_int(17, 15, (s32)b->max_hp);

            /* Training progress */
            if (b->training != 0xFF) {
                u8 pct = (u8)((b->train_progress * 10) / b->train_time_total);
                text_draw(20, 15, "Tr:");
                text_draw_int(23, 15, (s32)pct);
                text_draw(24, 15, "0%");
            }
        }
    }
}