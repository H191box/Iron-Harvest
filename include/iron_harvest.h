/*
 * Iron Harvest: Tactics — Master Header
 * Central include with all project constants and includes
 * Tactical RPG inspired by Advance Wars, Fire Emblem, FFT, Disgaea
 */

#ifndef IRON_HARVEST_H
#define IRON_HARVEST_H

/* Project info */
#define PROJECT_NAME "Iron Harvest: Tactics"
#define PROJECT_VERSION "1.0"
#define PROJECT_YEAR "2024"

/* Game constants — 20x15 tactical grid */
#define MAX_UNITS 16
#define MAP_WIDTH 20
#define MAP_HEIGHT 15
#define MAP_TILES  (MAP_WIDTH * MAP_HEIGHT)
#define TILE_SIZE  16
#define SCREEN_W 240
#define SCREEN_H 160
#define HUD_HEIGHT 32   /* top HUD bar */
#define INFO_HEIGHT 24  /* bottom info bar */
#define GAME_AREA_H (SCREEN_H - HUD_HEIGHT - INFO_HEIGHT) /* 104px = 6.5 tiles */

/* Target FPS */
#define TARGET_FPS 20
#define FRAME_SKIP (60 / TARGET_FPS)

/* Turn constants */
#define MAX_TURN 99
#define MAX_ACTIONS_PER_TURN 16

/* Campaign */
#define MAX_CHAPTERS 8
#define MAX_PARTY_SIZE 8
#define MAX_ENEMIES 10

/* Support */
#define MAX_SUPPORTS 10
#define SUPPORT_LEVEL_C  50
#define SUPPORT_LEVEL_B  100
#define SUPPORT_LEVEL_A  200

/* Geo Panels */
#define MAX_GEO_COLORS  2
#define MAX_GEO_SYMBOLS 2

/* Inventory */
#define MAX_ITEMS 16
#define MAX_SHOP_ITEMS 8

/* Damage constants */
#define CRIT_BASE_CHANCE 5     /* 5% base crit */
#define COUNTER_DAMAGE_MULT 50 /* 50% counter-attack damage */
#define WEAPON_TRIANGLE_BONUS 3

/* Status effects */
#define STATUS_NONE     0
#define STATUS_POISON   (1 << 0)
#define STATUS_SLEEP    (1 << 1)
#define STATUS_BOOST    (1 << 2)
#define STATUS_BURN     (1 << 3)
#define STATUS_SHIELD   (1 << 4)
#define STATUS_RALLY    (1 << 5)
#define STATUS_IRONWALL (1 << 6)

/* All system headers */
#include "gba_types.h"
#include "gba_header.h"

/* Engine */
#include "system.h"
#include "input.h"
#include "dma.h"
#include "timer.h"
#include "tilemap.h"
#include "sprite_manager.h"
#include "cursor.h"
#include "text_renderer.h"

/* Game systems */
#include "terrain.h"
#include "class_data.h"
#include "unit.h"
#include "movement.h"
#include "combat.h"
#include "weapon_triangle.h"
#include "co_power.h"
#include "support.h"
#include "geo_panels.h"
#include "enemy_ai.h"
#include "battle_system.h"
#include "level_up.h"
#include "inventory.h"
#include "base_camp.h"
#include "hud.h"
#include "game_state.h"
#include "save.h"

/* Data */
#include "chapter_data.h"
#include "map_data.h"

/* Assets */
#include "font.h"
#include "palettes.h"
#include "terrain_tiles.h"
#include "unit_sprites.h"
#include "ui_tactical.h"

#endif /* IRON_HARVEST_H */