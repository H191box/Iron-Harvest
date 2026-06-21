/*
 * Iron Harvest: Advance — Palette Data Implementation
 * All colors defined as RGB555 (u16)
 */

#include "palettes.h"
#include "gba_header.h"
#include "dma.h"

/* BG Palette: 16 sub-palettes × 16 colors each
 * Sub-pal 0: Terrain (greens, browns, grays)
 * Sub-pal 1: Water (blues)
 * Sub-pal 2: Iron deposit (grays with sparkle)
 * Sub-pal 3-7: Reserved for text/UI
 * Sub-pal 8-15: More UI colors
 */

/* Terrain palette (sub-palette 0) */
static const u16 pal_terrain[16] = {
    0x7FFF, /* 0: transparent white — actually grass bg */
    0x5E7C, /* 1: dark green */
    0x7BE0, /* 2: medium green */
    0x4A7A, /* 3: dark grass */
    0x8C20, /* 4: brown/dirt */
    0xA644, /* 5: light brown */
    0x6B4A, /* 6: dark brown */
    0x2945, /* 7: very dark green */
    0x0000, /* 8: black */
    0x4210, /* 9: shadow green */
    0x3180, /* 10: olive */
    0x52A2, /* 11: lime */
    0x7FFF, /* 12: white (highlight) */
    0x39C0, /* 13: concrete gray */
    0x6320, /* 14: road brown */
    0x4E35, /* 15: mud */
};

/* Water palette (sub-palette 1) */
static const u16 pal_water[16] = {
    0x0000, /* 0: black (deep water edge) */
    0x03FF, /* 1: dark blue */
    0x1B5F, /* 2: medium blue */
    0x318F, /* 3: light blue */
    0x4BFF, /* 4: bright blue */
    0x7FFF, /* 5: white (foam) */
    0x200D, /* 6: dark teal */
    0x001F, /* 7: navy */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* Iron deposit palette (sub-palette 2) */
static const u16 pal_iron[16] = {
    0x7BE0, /* 0: grass base */
    0x5294, /* 1: silver */
    0x739C, /* 2: light silver */
    0x2945, /* 3: dark iron */
    0x4210, /* 4: gray */
    0x7FFF, /* 5: white sparkle */
    0x6B4A, /* 6: brown ore */
    0x8C20, /* 7: rust */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* Minimap tile palette (sub-palette 3) — for BG3 minimap tiles */
static const u16 pal_minimap[16] = {
    0x0000, /* 0: black (void/wall) */
    0x2460, /* 1: dark green (grass) */
    0x6B4A, /* 2: brown (dirt) */
    0x1B5F, /* 3: blue (water) */
    0x5294, /* 4: gray (iron) */
    0x7FFF, /* 5: white (building/viewport) */
    0x07E0, /* 6: bright green (friendly) */
    0xF800, /* 7: bright red (enemy) */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* Text/UI palette (sub-palette 4 for text) */
static const u16 pal_text[16] = {
    0x0000, /* 0: black (transparent for BG text) */
    0x7FFF, /* 1: white text */
    0xF800, /* 2: red text */
    0x07E0, /* 3: green text */
    0xFFE0, /* 4: yellow text */
    0x001F, /* 5: blue text */
    0x7BEF, /* 6: light gray */
    0x4208, /* 7: dark gray */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* OBJ Palette — Sprite colors
 * Pal 0: Iron Legion units (gray/red)
 * Pal 1: Iron Legion buildings
 * Pal 2: Solar Empire units (blue/white)
 * Pal 3: Solar Empire buildings
 * Pal 4: UI elements
 * Pal 5-7: misc
 * Pal 8-11: Cursor colors
 */

static const u16 pal_obj_legion[16] = {
    0x0000, /* 0: transparent */
    0x739C, /* 1: steel gray */
    0x4210, /* 2: dark gray */
    0x2104, /* 3: charcoal */
    0xF800, /* 4: red accent */
    0xC000, /* 5: dark red */
    0x7FFF, /* 6: white highlight */
    0x6B4A, /* 7: brown (worker) */
    0x8C20, /* 8: rust */
    0x5294, /* 9: silver */
    0x2945, /* 10: olive */
    0x3180, /* 11: dark olive */
    0x4208, /* 12: medium gray */
    0x7BEF, /* 13: light gray */
    0x0000, 0x0000,
};

static const u16 pal_obj_legion_bldg[16] = {
    0x0000, /* 0: transparent */
    0x6320, /* 1: concrete */
    0x4210, /* 2: dark concrete */
    0x2945, /* 3: dark green trim */
    0xF800, /* 4: red banner */
    0x7FFF, /* 5: white */
    0x5294, /* 6: steel */
    0x2104, /* 7: very dark */
    0x739C, /* 8: light steel */
    0x8C20, /* 9: rust */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

static const u16 pal_obj_empire[16] = {
    0x0000, /* 0: transparent */
    0x7FFF, /* 1: white */
    0x4BFF, /* 2: electric blue */
    0x001F, /* 3: navy */
    0x7BEF, /* 4: light blue */
    0x03FF, /* 5: medium blue */
    0x2104, /* 6: dark */
    0x739C, /* 7: chrome */
    0x001F, 0x0000, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

static const u16 pal_obj_empire_bldg[16] = {
    0x0000, /* 0: transparent */
    0x7BEF, /* 1: light blue concrete */
    0x03FF, /* 2: blue trim */
    0x001F, /* 3: navy */
    0x7FFF, /* 4: white */
    0x4BFF, /* 5: electric blue */
    0x2945, /* 6: teal */
    0x2104, /* 7: dark */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* Cursor palettes */
static const u16 pal_cursor_yellow[16] = { 0x0000, 0xFFE0, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };
static const u16 pal_cursor_blue[16]   = { 0x0000, 0x4BFF, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };
static const u16 pal_cursor_red[16]    = { 0x0000, 0xF800, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };
static const u16 pal_cursor_green[16]  = { 0x0000, 0x07E0, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };

void palettes_load(void) {
    /* Assemble full BG palette (256 colors) into a buffer then DMA once */
    u16 bg_pal[256];
    u16 obj_pal[256];

    /* Clear all */
    for (int i = 0; i < 256; i++) { bg_pal[i] = 0; obj_pal[i] = 0; }

    /* BG sub-palette 0: Terrain */
    for (int i = 0; i < 16; i++) bg_pal[0 * 16 + i] = pal_terrain[i];
    /* BG sub-palette 1: Water */
    for (int i = 0; i < 16; i++) bg_pal[1 * 16 + i] = pal_water[i];
    /* BG sub-palette 2: Iron deposit */
    for (int i = 0; i < 16; i++) bg_pal[2 * 16 + i] = pal_iron[i];
    /* BG sub-palette 3: Minimap */
    for (int i = 0; i < 16; i++) bg_pal[3 * 16 + i] = pal_minimap[i];
    /* BG sub-palette 4: Text/UI */
    for (int i = 0; i < 16; i++) bg_pal[4 * 16 + i] = pal_text[i];

    /* OBJ sub-palette 0: Iron Legion units */
    for (int i = 0; i < 16; i++) obj_pal[0 * 16 + i] = pal_obj_legion[i];
    /* OBJ sub-palette 1: Iron Legion buildings */
    for (int i = 0; i < 16; i++) obj_pal[1 * 16 + i] = pal_obj_legion_bldg[i];
    /* OBJ sub-palette 2: Solar Empire units */
    for (int i = 0; i < 16; i++) obj_pal[2 * 16 + i] = pal_obj_empire[i];
    /* OBJ sub-palette 3: Solar Empire buildings */
    for (int i = 0; i < 16; i++) obj_pal[3 * 16 + i] = pal_obj_empire_bldg[i];
    /* OBJ sub-palette 8-11: Cursor colors */
    for (int i = 0; i < 16; i++) obj_pal[8 * 16 + i] = pal_cursor_yellow[i];
    for (int i = 0; i < 16; i++) obj_pal[9 * 16 + i] = pal_cursor_blue[i];
    for (int i = 0; i < 16; i++) obj_pal[10 * 16 + i] = pal_cursor_red[i];
    for (int i = 0; i < 16; i++) obj_pal[11 * 16 + i] = pal_cursor_green[i];

    /* DMA to palette memory */
    dma_copy16(bg_pal, PAL_BG, 256);
    dma_copy16(obj_pal, PAL_OBJ, 256);
}