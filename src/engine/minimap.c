/*
 * Iron Harvest: Advance — Mini-map Implementation
 * Draws a simplified map view with unit dots and camera viewport
 */

#include "minimap.h"
#include "gba_header.h"
#include "tilemap.h"
#include "unit.h"
#include "building.h"

/* Minimap pixel buffer — we draw to BG3 screenblock */
/* BG3 uses CharBase 3, ScreenBlock 28 */
#define MM_SBBLOCK 28

/* Minimap tiles: 0=black, 1=green(grass), 2=brown(dirt), 3=blue(water), 4=gray(iron), 5=white(building) */
static u8 mm_tiles[MINIMAP_W * MINIMAP_H] ALIGN4;

void minimap_init(void) {
    for (int i = 0; i < MINIMAP_W * MINIMAP_H; i++) {
        mm_tiles[i] = 0;
    }
}

void minimap_update(s16 cam_x, s16 cam_y) {
    /* Sample the terrain map at reduced resolution */
    for (int my = 0; my < MINIMAP_H; my++) {
        for (int mx = 0; mx < MINIMAP_W; mx++) {
            u8 tx = (u8)(mx * MINIMAP_SCALE_X);
            u8 ty = (u8)(my * MINIMAP_SCALE_Y);
            u8 tile = tilemap_get_tile(tx, ty);

            /* Map tile type to minimap tile */
            switch (tile) {
                case TILE_GRASS:
                case TILE_GRASS_DARK:
                    mm_tiles[my * MINIMAP_W + mx] = 1; /* green */
                    break;
                case TILE_DIRT:
                case TILE_DIRT_ROAD:
                case TILE_CONCRETE:
                    mm_tiles[my * MINIMAP_W + mx] = 2; /* brown */
                    break;
                case TILE_WATER:
                    mm_tiles[my * MINIMAP_W + mx] = 3; /* blue */
                    break;
                case TILE_IRON_DEPOSIT:
                    mm_tiles[my * MINIMAP_W + mx] = 4; /* gray */
                    break;
                case TILE_WALL:
                default:
                    mm_tiles[my * MINIMAP_W + mx] = 0; /* black */
                    break;
            }
        }
    }

    /* Draw unit dots on minimap */
    /* Friendly units = tile 6 (bright green), enemy = tile 7 (bright red) */
    for (int i = 0; i < MAX_UNITS; i++) {
        Unit *u = unit_get(i);
        if (!u || u->state == UNIT_DEAD) continue;

        u8 mx = (u8)(u->x >> 1);  /* pixel pos / 2 / scale */
        u8 my = (u8)(u->y >> 1);
        mx = CLAMP(mx, 0, MINIMAP_W - 1);
        my = CLAMP(my, 0, MINIMAP_H - 1);

        mm_tiles[my * MINIMAP_W + mx] = (u->faction == 0) ? 6 : 7;
    }

    /* Draw building positions */
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        Building *b = building_get(i);
        if (!b || !b->active) continue;

        u8 bx = (u8)(b->x >> 1);
        u8 by = (u8)(b->y >> 1);
        bx = CLAMP(bx, 0, MINIMAP_W - 2);
        by = CLAMP(by, 0, MINIMAP_H - 2);

        /* 2x2 marker for buildings */
        u8 btile = (b->faction == 0) ? 6 : 7;
        for (int dy = 0; dy < 2; dy++) {
            for (int dx = 0; dx < 2; dx++) {
                mm_tiles[(by + dy) * MINIMAP_W + (bx + dx)] = btile;
            }
        }
    }

    /* Draw camera viewport rectangle */
    /* Convert camera pixel position to minimap coords */
    s16 mm_cx = (s16)(cam_x >> 1);
    s16 mm_cy = (s16)(cam_y >> 1);
    /* Draw border of viewport */
    s16 vw = SCREEN_WIDTH >> 1;   /* 120 pixels → 60 tiles */
    s16 vh = SCREEN_HEIGHT >> 1;  /* 80 pixels → 40 tiles */
    /* Scale to minimap */
    vw = MIN(vw, MINIMAP_W);
    vh = MIN(vh, MINIMAP_H);

    /* Top and bottom edges */
    for (s16 x = mm_cx; x < mm_cx + vw && x < MINIMAP_W; x++) {
        if (x < 0) continue;
        if (mm_cy >= 0 && mm_cy < MINIMAP_H) mm_tiles[mm_cy * MINIMAP_W + x] = 5;
        s16 bot = mm_cy + vh - 1;
        if (bot >= 0 && bot < MINIMAP_H) mm_tiles[bot * MINIMAP_W + x] = 5;
    }
    /* Left and right edges */
    for (s16 y = mm_cy; y < mm_cy + vh && y < MINIMAP_H; y++) {
        if (y < 0) continue;
        if (mm_cx >= 0 && mm_cx < MINIMAP_W) mm_tiles[y * MINIMAP_W + mm_cx] = 5;
        s16 right = mm_cx + vw - 1;
        if (right >= 0 && right < MINIMAP_W) mm_tiles[y * MINIMAP_W + right] = 5;
    }
}

void minimap_render(void) {
    /* Write minimap tiles into BG3 screenblock at the minimap position.
     * BG3 is our UI layer (fixed, not scrolling). */
    u16 *sbb = BG_SCREENBLOCK(MM_SBBLOCK);

    /* The minimap occupies the top-left 2x2 tile area of BG3.
     * Each minimap pixel = 1 BG tile (8x8). But we only have 32x32 pixels.
     * We use 4x4 BG tiles (32x32 pixels) with custom 8x8 tiles.
     * For simplicity, we draw the minimap using text characters at fixed positions. */

    /* Actually, let's use a simpler approach: draw the minimap to specific
     * BG3 tile positions. Each "pixel" is one 8x8 tile on BG3.
     * Minimap occupies tiles (0,0) to (3,3) in BG3 space = 32x32 pixels. */

    for (int my = 0; my < MINIMAP_H && my < 32; my++) {
        for (int mx = 0; mx < MINIMAP_W && mx < 32; mx++) {
            /* BG3 screenblock entry: tile_id in CharBase 3 + palette */
            /* We reserve CharBase 3 tiles for minimap (tiles 0-7 for different colors) */
            u16 tile = mm_tiles[my * MINIMAP_W + mx];
            u16 entry = tile; /* tile ID 0-7 in CharBase 3 */
            sbb[my * 32 + mx] = entry;
        }
    }
}