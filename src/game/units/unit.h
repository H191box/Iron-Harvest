/*
 * Iron Harvest: Tactics — Unit System (Character-Based)
 * Named characters with class, level, stats, equipment, status effects
 */

#ifndef UNIT_H
#define UNIT_H

#include "gba_types.h"
#include "class_data.h"
#include "terrain.h"
#include "support.h"

/* Factions */
#define FACTION_PLAYER 0
#define FACTION_ENEMY  1

/* Unit states for battle */
typedef enum {
    USTATE_READY = 0,    /* Can act this turn */
    USTATE_MOVED,         /* Has moved, can still attack */
    USTATE_DONE,          /* Finished all actions */
    USTATE_DEAD
} UnitState;

/* Max name length */
#define UNIT_NAME_MAX 10

/* Character structure */
typedef struct {
    bool active;
    char name[UNIT_NAME_MAX];
    ClassID class_id;
    u8  faction;
    UnitState state;

    /* Stats */
    u16 hp, max_hp;
    u8  atk, def, mov, rng;
    u8  level;
    u16 xp;

    /* Position on grid */
    u8  x, y;

    /* Sprite */
    s8  sprite_id;
    s8  hp_bar_id;        /* Health bar sprite */

    /* Status effects (bitfield) */
    u8  status;

    /* Status effect timers (turns remaining) */
    u8  status_timer;

    /* Equipment */
    WeaponType weapon;    /* Current weapon type */
    s8  item_id;          /* Held item (-1 = none) */

    /* Support */
    u8  support_ids[MAX_SUPPORTS];  /* Unit IDs with support bonds */
    u8  support_points[MAX_SUPPORTS];
    u8  support_count;

    /* Combat tracking */
    bool is_commander;    /* Kira — if she dies, game over */
    bool has_acted;       /* Has taken any action this turn */
    bool has_moved;       /* Has moved this turn */

    /* Movement animation */
    s16 anim_x, anim_y;   /* Smooth pixel position for movement */
    u8  anim_timer;
    u8  facing;           /* 0=up, 1=down, 2=left, 3=right */

    /* Special ability cooldown */
    u8  special_cooldown;
} Unit;

/* Initialize unit system */
void unit_init(void);

/* Create a character — returns unit ID or -1 */
s8 unit_create(const char *name, ClassID cls, u8 x, u8 y, u8 faction, u8 level);

/* Destroy a unit */
void unit_destroy(s8 id);

/* Get unit pointer (NULL if invalid) */
Unit *unit_get(s8 id);

/* Apply damage — returns TRUE if killed */
bool unit_take_damage(s8 id, s16 damage);

/* Heal a unit */
void unit_heal(s8 id, u16 amount);

/* Reset all units to READY state for new turn */
void unit_reset_turn(u8 faction);

/* Count active units of a faction */
u8 unit_count_faction(u8 faction);

/* Count ready (can act) units of a faction */
u8 unit_count_ready(u8 faction);

/* Find unit at grid position — returns ID or -1 */
s8 unit_at(u8 x, u8 y);

/* Find nearest enemy to a unit — returns ID or -1 */
s8 unit_find_nearest_enemy(s8 id);

/* Apply status effect */
void unit_apply_status(s8 id, u8 status, u8 duration);

/* Process start-of-turn effects (poison damage, fort healing, etc.) */
void unit_process_turn_start(s8 id);

/* Render all unit sprites */
void unit_render_all(s16 cam_x, s16 cam_y);

/* Get effective ATK (with status, support, CO power) */
s16 unit_eff_atk(s8 id);

/* Get effective DEF (with status, support, terrain) */
s16 unit_eff_def(s8 id, u8 terrain_type);

/* Get effective MOV */
u8 unit_eff_mov(s8 id);

#endif /* UNIT_H */