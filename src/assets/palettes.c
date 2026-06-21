/*
 * Iron Harvest: Tactics — Palette Data Implementation
 * 5 BG sub-palettes (terrain, water, fort, hq, text)
 * 12 OBJ sub-palettes (2 factions × 6 classes + UI)
 */

#include "palettes.h"
#include "gba_header.h"
#include "dma.h"

/* BG Palette 0: Terrain (greens, browns, grays) */
static const u16 pal_terrain[16] = {
    0x7FFF, /* 0: white/transparent (grass base) */
    0x5E7C, /* 1: dark green (grass detail) */
    0x7BE0, /* 2: medium green */
    0x4A7A, /* 3: dark grass */
    0x8C20, /* 4: brown/dirt */
    0xA644, /* 5: light brown */
    0x6B4A, /* 6: dark brown */
    0x0000, /* 7: black */
    0x39C0, /* 8: concrete gray */
    0x5294, /* 9: brick gray */
    0xF800, /* 10: red (fort) */
    0x3180, /* 11: yellow (geo 0) */
    0x739C, /* 12: purple (geo 1) */
    0x7BEF, /* 13: road color */
    0x7FFF, /* 14: snow white */
    0x4210, /* 15: shadow */
};

/* BG Palette 1: Water */
static const u16 pal_water[16] = {
    0x0000,
    0x03FF, /* 1: dark blue */
    0x1B5F, /* 2: medium blue */
    0x4BFF, /* 3: bright blue */
    0x7FFF, /* 4: foam white */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* BG Palette 2: Fort/Structure */
static const u16 pal_fort[16] = {
    0x0000,
    0x39C0, /* 1: concrete */
    0x5294, /* 2: steel */
    0x2945, /* 3: dark */
    0xF800, /* 4: red banner */
    0x7FFF, /* 5: white */
    0x7BEF, /* 6: light gray */
    0x4210, /* 7: medium gray */
    0x6320, /* 8: concrete dark */
    0x5294, /* 9: steel */
    0xF800, /* 10: red */
    0x7FFF, /* 11: white */
    0x0000,0x0000,0x0000,0x0000,
};

/* BG Palette 3: HQ */
static const u16 pal_hq[16] = {
    0x0000,
    0x4210, /* 1: dark gray */
    0x5294, /* 2: steel */
    0x739C, /* 3: chrome */
    0xF800, /* 4: red */
    0x7FFF, /* 5: white */
    0x03FF, /* 6: blue */
    0x001F, /* 7: navy */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* BG Palette 4: Text/UI */
static const u16 pal_text[16] = {
    0x0000, /* 0: black (transparent for text) */
    0x7FFF, /* 1: white */
    0xF800, /* 2: red */
    0x07E0, /* 3: green */
    0xFFE0, /* 4: yellow */
    0x001F, /* 5: blue */
    0x7BEF, /* 6: light gray */
    0x4208, /* 7: dark gray */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* OBJ Palette 0: Player faction units */
static const u16 pal_player[16] = {
    0x0000,  /* 0: transparent */
    0xF5C0,  /* 1: skin tone */
    0x1B5F,  /* 2: dark blue uniform */
    0x2104,  /* 3: dark boots */
    0x5294,  /* 4: silver */
    0x6B4A,  /* 5: dark brown */
    0x39C0,  /* 6: gray armor */
    0x8C20,  /* 7: brown */
    0x7C00,  /* 8: purple robe (mage) */
    0x4BFF,  /* 9: blue orb */
    0x2945,  /* 10: dark outfit (thief) */
    0x7FFF,  /* 11: white cross (medic) */
    0x7BEF,  /* 12: white coat (medic) */
    0x0000, 0x0000, 0x0000,
};

/* OBJ Palette 1: Enemy faction units */
static const u16 pal_enemy[16] = {
    0x0000,  /* 0: transparent */
    0xE8A0,  /* 1: darker skin */
    0x6000,  /* 2: dark red uniform */
    0x1800,  /* 3: black boots */
    0x8C20,  /* 4: rust metal */
    0x4208,  /* 5: dark gray */
    0x5294,  /* 6: steel armor */
    0x6B4A,  /* 7: brown */
    0x8000,  /* 8: dark purple */
    0xF800,  /* 9: red orb */
    0x2945,  /* 10: dark outfit */
    0xF100,  /* 11: orange */
    0x6300,  /* 12: dark red coat */
    0x0000, 0x0000, 0x0000,
};

/* OBJ Palette 8-10: Cursor colors */
static const u16 pal_cursor_y[16] = { 0x0000, 0xFFE0, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };
static const u16 pal_cursor_b[16] = { 0x0000, 0x4BFF, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };
static const u16 pal_cursor_r[16] = { 0x0000, 0xF800, 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000 };

/* BG Palette 9: Blue highlight (for BG1 move overlay) */
static const u16 pal_highlight_b[16] = {
    0x0000, 0x1B5F, /* semi-transparent blue */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* BG Palette 10: Red highlight (for BG1 attack overlay) */
static const u16 pal_highlight_r[16] = {
    0x0000, 0xF800, /* semi-transparent red */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

/* OBJ Palette 8: HP bar colors */
static const u16 pal_hpbar[16] = {
    0x0000,
    0x07E0, /* 1: green */
    0xF800, /* 2: red */
    0xFFE0, /* 3: yellow */
    0x4208, /* 4: dark gray (bar bg) */
    0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,
};

void palettes_load(void) {
    u16 bg_pal[256];
    u16 obj_pal[256];

    for (int i = 0; i < 256; i++) { bg_pal[i] = 0; obj_pal[i] = 0; }

    /* BG sub-palettes */
    for (int i = 0; i < 16; i++) bg_pal[0 * 16 + i] = pal_terrain[i];
    for (int i = 0; i < 16; i++) bg_pal[1 * 16 + i] = pal_water[i];
    for (int i = 0; i < 16; i++) bg_pal[2 * 16 + i] = pal_fort[i];
    for (int i = 0; i < 16; i++) bg_pal[3 * 16 + i] = pal_hq[i];
    for (int i = 0; i < 16; i++) bg_pal[4 * 16 + i] = pal_text[i];
    for (int i = 0; i < 16; i++) bg_pal[9 * 16 + i] = pal_highlight_b[i];
    for (int i = 0; i < 16; i++) bg_pal[10 * 16 + i] = pal_highlight_r[i];

    /* OBJ sub-palettes */
    for (int i = 0; i < 16; i++) obj_pal[0 * 16 + i] = pal_player[i];
    for (int i = 0; i < 16; i++) obj_pal[1 * 16 + i] = pal_enemy[i];
    for (int i = 0; i < 16; i++) obj_pal[8 * 16 + i] = pal_cursor_y[i];
    for (int i = 0; i < 16; i++) obj_pal[9 * 16 + i] = pal_cursor_b[i];
    for (int i = 0; i < 16; i++) obj_pal[10 * 16 + i] = pal_cursor_r[i];

    dma_copy16(bg_pal, PAL_BG, 256);
    dma_copy16(obj_pal, PAL_OBJ, 256);
}