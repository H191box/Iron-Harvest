/*
 * Iron Harvest: Tactics — Pathfinding (IWRAM)
 * Flood-fill for movement range is now in movement.c
 * This file provides basic pathfinding utilities kept for compatibility
 */

#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "gba_types.h"

#define PATH_MAX_LEN 64

typedef struct {
    u8 x;
    u8 y;
} PathPoint;

void path_init(void);
void path_cancel(void);
bool path_is_computing(void);
void path_update(void);

/* Get tile movement cost */
u8 path_get_cost(u8 x, u8 y);

/* Mark tile as blocked */
void path_set_blocked(u8 x, u8 y, bool blocked);

#endif /* PATHFINDING_H */