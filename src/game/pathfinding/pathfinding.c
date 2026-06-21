/*
 * Iron Harvest: Advance — A* Pathfinding Implementation (IWRAM)
 * This is the performance-critical module — placed in IWRAM for speed.
 */

#include "pathfinding.h"
#include "tilemap.h"

/* ---- IWRAM data structures ---- */

typedef struct {
    u8 x, y;
    s16 g;     /* cost from start */
    s16 h;     /* heuristic to goal */
    s16 f;     /* g + h */
    s16 parent; /* index in nodes array, -1 = start */
    bool open;
    bool closed;
} PFNode;

/* Node pool — in IWRAM for speed */
static PFNode pf_nodes[MAP_WIDTH * MAP_HEIGHT] ALIGN8;

/* Blockage overlay (separate from tilemap for buildings) */
static u8 blocked[MAP_WIDTH * MAP_HEIGHT / 8] ALIGN4;

/* Path computation state */
static struct {
    bool computing;
    u8 goal_x, goal_y;
    PathPoint *out_path;
    u8 max_len;
    u8 path_len;
    u8 open_head;
    s16 found_node;
    u16 nodes_expanded;
} pf_state ALIGN8;

/* Simple open list as array (sorted by f-score) */
static u8 open_list[PF_OPEN_SIZE] ALIGN4;
static u8 open_count ALIGN4 = 0;

/* ---- IWRAM helper functions ---- */

static inline bool pf_blocked(u8 x, u8 y) IWRAM_CODE;
static inline bool pf_blocked(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return TRUE;
    /* Check building blockage */
    u8 byte_idx = (y * MAP_WIDTH + x) >> 3;
    u8 bit_idx = (y * MAP_WIDTH + x) & 7;
    if (blocked[byte_idx] & (1 << bit_idx)) return TRUE;
    /* Check terrain */
    if (!tilemap_is_passable(x, y)) return TRUE;
    return FALSE;
}

static inline s16 pf_heuristic(u8 x1, u8 y1, u8 x2, u8 y2) IWRAM_CODE;
static inline s16 pf_heuristic(u8 x1, u8 y1, u8 x2, u8 y2) {
    return (s16)(ABS((s16)x2 - (s16)x1) + ABS((s16)y2 - (s16)y1));
}

static inline u8 pf_node_idx(u8 x, u8 y) IWRAM_CODE;
static inline u8 pf_node_idx(u8 x, u8 y) {
    return y * MAP_WIDTH + x;
}

/* ---- Public functions ---- */

void path_init(void) {
    pf_state.computing = FALSE;
    pf_state.path_len = 0;
    pf_state.nodes_expanded = 0;
    pf_state.found_node = -1;
    open_count = 0;

    /* Clear blocked array */
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT / 8; i++) {
        blocked[i] = 0;
    }
}

void path_set_blocked(u8 x, u8 y, bool is_blocked) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return;
    u8 byte_idx = (y * MAP_WIDTH + x) >> 3;
    u8 bit_idx = (y * MAP_WIDTH + x) & 7;
    if (is_blocked) {
        blocked[byte_idx] |= (1 << bit_idx);
    } else {
        blocked[byte_idx] &= ~(1 << bit_idx);
    }
}

bool path_is_blocked(u8 x, u8 y) {
    return pf_blocked(x, y);
}

void path_clear_blocked(u8 x, u8 y) {
    path_set_blocked(x, y, FALSE);
}

u8 path_get_cost(u8 x, u8 y) {
    if (pf_blocked(x, y)) return 0;
    u8 tile = tilemap_get_tile(x, y);
    if (tile == TILE_WATER) return 0; /* impassable */
    if (tile == TILE_IRON_DEPOSIT) return 2; /* slow */
    return 1; /* normal */
}

u8 path_find(u8 sx, u8 sy, u8 gx, u8 gy, PathPoint *out_path, u8 max_len) {
    /* Cancel any existing computation */
    path_cancel();

    if (pf_blocked(sx, sy) || pf_blocked(gx, gy)) return 0;
    if (sx == gx && sy == gy) return 0; /* already there */

    /* Reset all nodes */
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        pf_nodes[i].open = FALSE;
        pf_nodes[i].closed = FALSE;
        pf_nodes[i].parent = -1;
        pf_nodes[i].g = 9999;
        pf_nodes[i].h = 0;
        pf_nodes[i].f = 9999;
    }

    /* Setup start state */
    u8 si = pf_node_idx(sx, sy);
    pf_nodes[si].x = sx;
    pf_nodes[si].y = sy;
    pf_nodes[si].g = 0;
    pf_nodes[si].h = pf_heuristic(sx, sy, gx, gy);
    pf_nodes[si].f = pf_nodes[si].h;
    pf_nodes[si].open = TRUE;

    open_list[0] = si;
    open_count = 1;

    /* Setup computation state */
    pf_state.computing = TRUE;
    pf_state.goal_x = gx;
    pf_state.goal_y = gy;
    pf_state.out_path = out_path;
    pf_state.max_len = max_len;
    pf_state.path_len = 0;
    pf_state.nodes_expanded = 0;
    pf_state.found_node = -1;

    /* Run first batch */
    path_update();

    return pf_state.path_len;
}

void path_update(void) IWRAM_CODE;
void path_update(void) {
    if (!pf_state.computing) return;

    u16 expanded_this_frame = 0;
    u8 gx = pf_state.goal_x;
    u8 gy = pf_state.goal_y;

    while (open_count > 0 && expanded_this_frame < PF_MAX_NODES_EXPANDED) {
        /* Find node with lowest f in open list */
        int best_idx = -1;
        s16 best_f = 9999;
        for (int i = 0; i < open_count; i++) {
            u8 ni = open_list[i];
            if (pf_nodes[ni].f < best_f) {
                best_f = pf_nodes[ni].f;
                best_idx = i;
            }
        }

        if (best_idx < 0) break;

        /* Pop best node */
        u8 current = open_list[best_idx];
        open_list[best_idx] = open_list[open_count - 1];
        open_count--;

        PFNode *cur = &pf_nodes[current];
        cur->open = FALSE;
        cur->closed = TRUE;

        /* Check if we reached goal */
        if (cur->x == gx && cur->y == gy) {
            pf_state.found_node = (s16)current;
            break;
        }

        expanded_this_frame++;
        pf_state.nodes_expanded++;

        /* Expand neighbors (4-directional) */
        static const s8 dx[4] = {0, 0, -1, 1};
        static const s8 dy[4] = {-1, 1, 0, 0};

        for (int d = 0; d < 4; d++) {
            s8 nx = (s8)cur->x + dx[d];
            s8 ny = (s8)cur->y + dy[d];

            if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT) continue;
            if (pf_blocked((u8)nx, (u8)ny)) continue;

            u8 ni = pf_node_idx((u8)nx, (u8)ny);
            PFNode *neighbor = &pf_nodes[ni];
            if (neighbor->closed) continue;

            u8 cost = path_get_cost((u8)nx, (u8)ny);
            if (cost == 0) continue;

            s16 new_g = cur->g + cost;
            if (new_g < neighbor->g) {
                neighbor->g = new_g;
                neighbor->h = pf_heuristic((u8)nx, (u8)ny, gx, gy);
                neighbor->f = new_g + neighbor->h;
                neighbor->parent = (s16)current;
                neighbor->x = (u8)nx;
                neighbor->y = (u8)ny;

                if (!neighbor->open) {
                    neighbor->open = TRUE;
                    if (open_count < PF_OPEN_SIZE) {
                        open_list[open_count++] = ni;
                    }
                }
            }
        }
    }

    /* Check if we found the path */
    if (pf_state.found_node >= 0) {
        /* Reconstruct path */
        s16 node = pf_state.found_node;
        u8 path[PATH_MAX_LEN];
        int len = 0;

        while (node >= 0 && len < PATH_MAX_LEN) {
            path[len++] = (u8)node;
            node = pf_nodes[node].parent;
        }

        /* Reverse and copy to output */
        u8 out_len = 0;
        for (int i = len - 1; i >= 0 && out_len < pf_state.max_len; i--) {
            u8 ni = path[i];
            pf_state.out_path[out_len].x = pf_nodes[ni].x;
            pf_state.out_path[out_len].y = pf_nodes[ni].y;
            out_len++;
        }

        /* Simple path smoothing: remove waypoints in a straight line */
        if (out_len > 2) {
            u8 smoothed[PATH_MAX_LEN];
            smoothed[0] = 0; /* always keep start */
            int si = 1;
            int curr = 0;
            while (curr < out_len - 1) {
                /* Try to skip to furthest visible point */
                int furthest = curr + 1;
                for (int j = out_len - 1; j > curr + 1; j--) {
                    /* Check if we can go straight from curr to j */
                    bool can_skip = TRUE;
                    /* Simple check: same row or same column */
                    PathPoint *a = &pf_state.out_path[curr];
                    PathPoint *b = &pf_state.out_path[j];
                    if (a->x == b->x || a->y == b->y) {
                        /* Check no obstacles between */
                        int step_x = (b->x > a->x) ? 1 : (b->x < a->x) ? -1 : 0;
                        int step_y = (b->y > a->y) ? 1 : (b->y < a->y) ? -1 : 0;
                        int cx = (int)a->x + step_x;
                        int cy = (int)a->y + step_y;
                        while (cx != (int)b->x || cy != (int)b->y) {
                            if (pf_blocked((u8)cx, (u8)cy)) {
                                can_skip = FALSE;
                                break;
                            }
                            cx += step_x;
                            cy += step_y;
                        }
                    } else {
                        can_skip = FALSE;
                    }
                    if (can_skip) {
                        furthest = j;
                        break;
                    }
                }
                curr = furthest;
                if (si < PATH_MAX_LEN) smoothed[si++] = (u8)curr;
            }
            /* Copy smoothed path */
            out_len = 0;
            for (int i = 0; i < si && out_len < pf_state.max_len; i++) {
                pf_state.out_path[out_len++] = pf_state.out_path[smoothed[i]];
            }
        }

        pf_state.path_len = out_len;
        pf_state.computing = FALSE;
    } else if (open_count == 0) {
        /* No path found */
        pf_state.path_len = 0;
        pf_state.computing = FALSE;
    }
}

bool path_is_computing(void) {
    return pf_state.computing;
}

void path_cancel(void) {
    pf_state.computing = FALSE;
    pf_state.path_len = 0;
    open_count = 0;
}