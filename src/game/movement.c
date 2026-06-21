/*
 * Iron Harvest: Tactics — Movement Range Implementation
 * Flood-fill BFS considering MOV stat and terrain costs
 */

#include "movement.h"
#include "unit.h"
#include "tilemap.h"
#include "terrain.h"

/* Highlight overlay */
static u8 highlight_map[MAP_WIDTH * MAP_HEIGHT] ALIGN4;

/* Temporary BFS data */
static u8 bfs_cost[MAP_WIDTH * MAP_HEIGHT] ALIGN4;
static u8 bfs_visited[MAP_WIDTH * MAP_HEIGHT / 8] ALIGN4;

static inline bool bfs_is_visited(u8 x, u8 y) {
    u8 byte_idx = (y * MAP_WIDTH + x) >> 3;
    u8 bit_idx = (y * MAP_WIDTH + x) & 7;
    return (bfs_visited[byte_idx] & (1 << bit_idx)) != 0;
}

static inline void bfs_set_visited(u8 x, u8 y) {
    u8 byte_idx = (y * MAP_WIDTH + x) >> 3;
    u8 bit_idx = (y * MAP_WIDTH + x) & 7;
    bfs_visited[byte_idx] |= (1 << bit_idx);
}

void movement_clear(void) {
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        highlight_map[i] = HIGHLIGHT_NONE;
    }
}

void movement_calc_range(s8 unit_id) {
    movement_clear();

    Unit *u = unit_get(unit_id);
    if (!u) return;

    u8 max_mov = unit_eff_mov(unit_id);

    /* Clear BFS */
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) bfs_cost[i] = 255;
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT / 8; i++) bfs_visited[i] = 0;

    /* BFS from unit position */
    /* Simple queue using array */
    u8 queue_x[MAP_WIDTH * MAP_HEIGHT];
    u8 queue_y[MAP_WIDTH * MAP_HEIGHT];
    u8 head = 0, tail = 0;

    queue_x[tail] = u->x;
    queue_y[tail] = u->y;
    tail++;
    bfs_cost[u->y * MAP_WIDTH + u->x] = 0;
    bfs_set_visited(u->x, u->y);

    while (head < tail) {
        u8 cx = queue_x[head];
        u8 cy = queue_y[head];
        head++;

        u8 cur_cost = bfs_cost[cy * MAP_WIDTH + cx];

        /* 4-directional neighbors */
        static const s8 dx[4] = {0, 0, -1, 1};
        static const s8 dy[4] = {-1, 1, 0, 0};

        for (int d = 0; d < 4; d++) {
            s8 nx = (s8)cx + dx[d];
            s8 ny = (s8)cy + dy[d];

            if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT) continue;
            if (bfs_is_visited((u8)nx, (u8)ny)) continue;

            u8 tile = tilemap_get_tile((u8)nx, (u8)ny);
            u8 cost = terrain_get_mov_cost((TerrainType)tile);
            if (cost == 0) continue; /* Impassable */

            /* Can't pass through enemy units */
            s8 occ = unit_at((u8)nx, (u8)ny);
            if (occ >= 0) {
                Unit *other = unit_get(occ);
                if (other && other->faction != u->faction) continue;
                /* Can pass through friendly units but not stop on them */
                /* Actually: can't stop on any occupied tile */
            }

            u8 new_cost = cur_cost + cost;
            if (new_cost > max_mov) continue;

            bfs_cost[ny * MAP_WIDTH + nx] = new_cost;
            bfs_set_visited((u8)nx, (u8)ny);
            queue_x[tail] = (u8)nx;
            queue_y[tail] = (u8)ny;
            tail++;
        }
    }

    /* Mark reachable tiles (exclude occupied by other units) */
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (bfs_cost[y * MAP_WIDTH + x] <= max_mov) {
                s8 occ = unit_at((u8)x, (u8)y);
                if (occ < 0 || occ == unit_id) {
                    highlight_map[y * MAP_WIDTH + x] = HIGHLIGHT_MOVE;
                }
            }
        }
    }
}

void movement_calc_attack_range(s8 unit_id, u8 from_x, u8 from_y) {
    Unit *u = unit_get(unit_id);
    if (!u) return;

    u8 rng = u->rng;

    /* Clear old attack highlights */
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (highlight_map[y * MAP_WIDTH + x] == HIGHLIGHT_ATTACK)
                highlight_map[y * MAP_WIDTH + x] = HIGHLIGHT_NONE;
        }
    }

    /* Mark all tiles within range that have an enemy */
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            s16 dist = MANHATTAN(from_x, from_y, (u8)x, (u8)y);
            if (dist >= 1 && dist <= (s16)rng) {
                s8 occ = unit_at((u8)x, (u8)y);
                if (occ >= 0) {
                    Unit *target = unit_get(occ);
                    if (target && target->faction != u->faction) {
                        highlight_map[y * MAP_WIDTH + x] = HIGHLIGHT_ATTACK;
                    }
                }
            }
        }
    }

    /* Also highlight allies within heal range for medics */
    if (u->class_id == CLASS_MEDIC) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                s16 dist = MANHATTAN(from_x, from_y, (u8)x, (u8)y);
                if (dist >= 1 && dist <= (s16)rng) {
                    s8 occ = unit_at((u8)x, (u8)y);
                    if (occ >= 0) {
                        Unit *target = unit_get(occ);
                        if (target && target->faction == u->faction && target->hp < target->max_hp) {
                            highlight_map[y * MAP_WIDTH + x] = HIGHLIGHT_MOVE; /* Use blue for heal targets */
                        }
                    }
                }
            }
        }
    }
}

bool movement_in_range(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return FALSE;
    return highlight_map[y * MAP_WIDTH + x] == HIGHLIGHT_MOVE;
}

bool movement_in_attack_range(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return FALSE;
    return highlight_map[y * MAP_WIDTH + x] == HIGHLIGHT_ATTACK;
}

u8 movement_get_highlight(u8 x, u8 y) {
    if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return HIGHLIGHT_NONE;
    return highlight_map[y * MAP_WIDTH + x];
}

u8 movement_reachable_count(void) {
    u8 count = 0;
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        if (highlight_map[i] == HIGHLIGHT_MOVE) count++;
    }
    return count;
}

void movement_get_reachable(u8 index, u8 *x, u8 *y) {
    u8 count = 0;
    for (int ty = 0; ty < MAP_HEIGHT && count <= index; ty++) {
        for (int tx = 0; tx < MAP_WIDTH && count <= index; tx++) {
            if (highlight_map[ty * MAP_WIDTH + tx] == HIGHLIGHT_MOVE) {
                if (count == index) {
                    *x = (u8)tx;
                    *y = (u8)ty;
                    return;
                }
                count++;
            }
        }
    }
    *x = 0; *y = 0;
}

/* Render movement highlights to BG1 */
void movement_render(s16 cam_x, s16 cam_y) {
    u16 *sbb = BG_SCREENBLOCK(29); /* BG1 screenblock */

    for (u8 ty = 0; ty < 8; ty++) {
        for (u8 tx = 0; tx < 15; tx++) {
            u8 mx = (u8)(cam_x / 16) + tx;
            u8 my = (u8)((cam_y + HUD_HEIGHT) / 16) + ty;

            if (mx >= MAP_WIDTH || my >= MAP_HEIGHT) {
                sbb[ty * 32 + tx] = 0;
                continue;
            }

            u8 hl = highlight_map[my * MAP_WIDTH + mx];
            u16 entry = 0;
            if (hl == HIGHLIGHT_MOVE) {
                entry = 1 | (9 << 12); /* tile 1, palette 9 (blue) */
            } else if (hl == HIGHLIGHT_ATTACK) {
                entry = 1 | (10 << 12); /* tile 1, palette 10 (red) */
            }
            sbb[ty * 32 + tx] = entry;
        }
    }
}