/*
 * Iron Harvest: Advance — A* Pathfinding (IWRAM-CRITICAL)
 * Grid-based A* on tile map, max 100 nodes expanded per frame
 * ALL hot functions placed in IWRAM for speed
 */

#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "gba_types.h"

#define PATH_MAX_LEN 64
#define PF_MAX_NODES_EXPANDED 100
#define PF_OPEN_SIZE 256
#define PF_CLOSED_SIZE 256

/* Path result */
typedef struct {
    u8 x;
    u8 y;
} PathPoint;

/* Initialize pathfinding system */
void path_init(void);

/* Find path from (sx,sy) to (gx,gy).
 * Returns path length (0 = no path, >0 = number of waypoints).
 * Path is spread across frames if needed — call path_update() each frame.
 * Returns immediately with partial result if still computing. */
u8 path_find(u8 sx, u8 sy, u8 gx, u8 gy, PathPoint *out_path, u8 max_len);

/* Check if a path is still being computed */
bool path_is_computing(void);

/* Continue computing current path — call each frame when computing */
void path_update(void);

/* Cancel any in-progress path computation */
void path_cancel(void);

/* Get tile movement cost (0 = impassable) */
u8 path_get_cost(u8 x, u8 y);

/* Mark tile as blocked (for buildings) */
void path_set_blocked(u8 x, u8 y, bool blocked);

/* Mark tile as unblocked */
void path_clear_blocked(u8 x, u8 y);

/* Check if tile is pathfinding-blocked */
bool path_is_blocked(u8 x, u8 y);

#endif /* PATHFINDING_H */