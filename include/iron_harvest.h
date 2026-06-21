/*
 * Iron Harvest: Advance — Master Header
 * Central include with all project constants and includes
 */

#ifndef IRON_HARVEST_H
#define IRON_HARVEST_H

/* Project info */
#define PROJECT_NAME "Iron Harvest: Advance"
#define PROJECT_VERSION "1.0"
#define PROJECT_YEAR "2024"

/* Game constants */
#define MAX_UNITS 30
#define MAX_BUILDINGS 20
#define MAP_WIDTH 64
#define MAP_HEIGHT 64
#define TILE_SIZE 16
#define SCREEN_W 240
#define SCREEN_H 160

/* Target FPS */
#define TARGET_FPS 20
#define FRAME_SKIP (60 / TARGET_FPS)

/* Resource constants */
#define STARTING_IRON 500
#define WORKER_CARRY 10
#define HARVEST_TIME 30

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
#include "minimap.h"
#include "text_renderer.h"

/* Game systems */
#include "pathfinding.h"
#include "unit_types.h"
#include "unit.h"
#include "building_types.h"
#include "building.h"
#include "resource.h"
#include "combat.h"
#include "selection.h"
#include "command_menu.h"
#include "hud.h"
#include "game_state.h"
#include "ai_controller.h"
#include "save.h"

/* Data */
#include "map_data.h"

/* Assets */
#include "font.h"
#include "palettes.h"
#include "tiles.h"
#include "unit_sprites.h"
#include "building_sprites.h"
#include "ui_sprites.h"

#endif /* IRON_HARVEST_H */