/*
 * Iron Harvest: Advance — Unit System
 * Unit pool, update, render, commands
 */

#ifndef UNIT_H
#define UNIT_H

#include "gba_types.h"
#include "unit_types.h"
#include "pathfinding.h"

#define MAX_UNITS 30

/* Unit states */
typedef enum {
    UNIT_IDLE = 0,
    UNIT_MOVING,
    UNIT_ATTACKING,
    UNIT_HARVESTING,
    UNIT_RETURNING,
    UNIT_BUILDING,
    UNIT_DYING,
    UNIT_DEAD
} UnitState;

/* Factions */
#define FACTION_PLAYER 0
#define FACTION_ENEMY  1

/* Unit structure */
typedef struct {
    bool active;           /* Is this unit slot in use? */
    UnitTypeID type;       /* Unit type */
    u8  faction;           /* 0 = player, 1 = enemy */
    UnitState state;       /* Current state */

    /* Position in pixels (sub-tile for smooth movement) */
    s16 x, y;              /* Current pixel position */
    u8  tile_x, tile_y;    /* Current tile position (derived) */

    /* Target position (for movement) */
    s16 target_x, target_y;
    u8  target_tile_x, target_tile_y;

    /* Path */
    PathPoint path[PATH_MAX_LEN];
    u8  path_len;
    u8  path_index;

    /* Stats (may be modified from base) */
    u16 hp, max_hp;
    u8  atk, def;
    u8  speed;            /* fixed 4.4 */
    u8  range;            /* tiles */
    u8  cooldown_max;
    u8  cooldown_timer;

    /* Combat target */
    s8  attack_target;    /* unit ID of target, -1 = none */

    /* Harvesting */
    u8  carry_amount;     /* Iron carried (0-10) */
    u8  harvest_timer;    /* Ticks until harvest complete */

    /* Death animation */
    u8  death_timer;

    /* Sprite */
    s8  sprite_id;        /* OAM sprite slot, -1 = none */
} Unit;

/* Initialize unit system */
void unit_init(void);

/* Create a unit — returns unit ID or -1 */
s8 unit_create(UnitTypeID type, u8 x, u8 y, u8 faction);

/* Destroy a unit */
void unit_destroy(s8 id);

/* Update all units (movement, AI, combat) */
void unit_update_all(void);

/* Render all unit sprites */
void unit_render_all(s16 cam_x, s16 cam_y);

/* Get unit pointer by ID (NULL if invalid) */
Unit *unit_get(s8 id);

/* Find nearest unit of a faction in range — returns ID or -1 */
s8 unit_find_nearest(s8 unit_id, u8 target_faction, u8 range);

/* Command: move to tile position */
void unit_command_move(s8 id, u8 tx, u8 ty);

/* Command: attack specific unit */
void unit_command_attack(s8 id, s8 target_id);

/* Command: stop current action */
void unit_command_stop(s8 id);

/* Command: harvest resource at position */
void unit_command_harvest(s8 id, u8 tx, u8 ty);

/* Apply damage to unit — returns TRUE if killed */
bool unit_take_damage(s8 id, u8 amount);

/* Get count of active units for a faction */
u8 unit_count_faction(u8 faction);

/* Get first active unit of faction */
s8 unit_first_of_faction(u8 faction);

/* For pathfinding integration */
void unit_block_tile(u8 x, u8 y);
void unit_unblock_tile(u8 x, u8 y);

#endif /* UNIT_H */