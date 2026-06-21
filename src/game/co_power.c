/*
 * Iron Harvest: Tactics — CO Power Implementation
 */

#include "co_power.h"

/* CO Power types per chapter */
typedef enum {
    CO_NONE = 0,
    CO_FIRST_STRIKE,  /* All units act first this turn */
    CO_IRON_WALL,     /* +3 DEF to all for 1 turn */
    CO_RALLY          /* +2 MOV to all for 1 turn */
} COPowerType;

static u8 meter ALIGN4 = 0;
static u8 active_type ALIGN4 = CO_NONE;
static u8 active_timer ALIGN4 = 0;
static u8 co_type ALIGN4 = CO_FIRST_STRIKE;

void co_power_init(void) {
    meter = 0;
    active_type = CO_NONE;
    active_timer = 0;
}

void co_power_charge(u8 amount) {
    if (active_type != CO_NONE) return; /* Already active */
    meter = MIN(meter + amount, 100);
}

bool co_power_ready(void) {
    return meter >= 100 && active_type == CO_NONE;
}

u8 co_power_meter(void) {
    return meter;
}

const char *co_power_activate(void) {
    if (!co_power_ready()) return (const char *)0;

    meter = 0;
    active_type = co_type;
    active_timer = 1; /* Lasts 1 turn */

    switch (co_type) {
        case CO_FIRST_STRIKE: return "First Strike!";
        case CO_IRON_WALL:    return "Iron Wall!";
        case CO_RALLY:        return "Rally!";
        default:              return "CO Power!";
    }
}

s8 co_power_atk_bonus(void) {
    if (active_type != CO_NONE && active_timer > 0) {
        return 2; /* All CO powers give +2 ATK */
    }
    return 0;
}

s8 co_power_def_bonus(void) {
    if (active_type == CO_IRON_WALL && active_timer > 0) return 3;
    if (active_type != CO_NONE && active_timer > 0) return 1;
    return 0;
}

u8 co_power_mov_bonus(void) {
    if (active_type == CO_RALLY && active_timer > 0) return 2;
    return 0;
}

bool co_power_first_strike(void) {
    return (active_type == CO_FIRST_STRIKE && active_timer > 0);
}

void co_power_update(void) {
    if (active_timer > 0) {
        active_timer--;
        if (active_timer == 0) {
            active_type = CO_NONE;
        }
    }
}

void co_power_set_type(u8 type) {
    co_type = (type < 4) ? type : CO_FIRST_STRIKE;
    co_power_init();
}