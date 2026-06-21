/*
 * Iron Harvest: Tactics — Movement Range System
 * Flood-fill to calculate reachable tiles and attack ranges
 */

#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "gba_types.h"

/* Highlight types for tilemap overlay */
#define HIGHLIGHT_NONE    0
#define HIGHLIGHT_MOVE    1  /* Blue — reachable tiles */
#define HIGHLIGHT_ATTACK  2  /* Red — attack range */
#define HIGHLIGHT_GEO     3  /* Yellow — geo panels */

/* Max reachable tiles */
#define MAX_REACHABLE 60

/* Calculate movement range for a unit (flood-fill) */
void movement_calc_range(s8 unit_id);

/* Calculate attack range from a specific position */
void movement_calc_attack_range(s8 unit_id, u8 from_x, u8 from_y);

/* Clear all highlights */
void movement_clear(void);

/* Check if a tile is in the movement range */
bool movement_in_range(u8 x, u8 y);

/* Check if a tile is in the attack range */
bool movement_in_attack_range(u8 x, u8 y);

/* Get highlight type at a tile */
u8 movement_get_highlight(u8 x, u8 y);

/* Render highlights to BG1 screenblock */
void movement_render(s16 cam_x, s16 cam_y);

/* Get count of reachable tiles */
u8 movement_reachable_count(void);

/* Get reachable tile by index */
void movement_get_reachable(u8 index, u8 *x, u8 *y);

#endif /* MOVEMENT_H