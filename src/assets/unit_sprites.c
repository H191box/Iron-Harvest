/*
 * Iron Harvest: Tactics — Unit Sprite Graphics Implementation
 * Generates class-based sprites programmatically
 * 6 classes × 2 factions × 4 sub-tiles (16×16 each) = 48 OBJ tiles
 * Plus HP bar tiles at 120-122, cursor at 44-47
 */

#include "unit_sprites.h"
#include "gba_header.h"
#include "gba_types.h"

static void spx(u8 *t, u8 x, u8 y, u8 c) {
    if (x > 7 || y > 7) return;
    u16 idx = y * 4 + (x >> 1);
    if (x & 1) t[idx] = (t[idx] & 0x0F) | (c << 4);
    else       t[idx] = (t[idx] & 0xF0) | c;
}

static void write_st(u16 *obj, u16 tid, u8 *d) {
    u16 *dst = obj + tid * 16;
    for (int i = 0; i < 16; i++) dst[i] = ((u16)d[i*2+1] << 8) | d[i*2];
}

/* Draw a humanoid figure — base for soldier/knight/thief */
static void draw_humanoid(u8 tiles[4][32], u8 head, u8 body, u8 legs, u8 weapon_c) {
    for (int s = 0; s < 4; s++) for (int i = 0; i < 32; i++) tiles[s][i] = 0;

    /* All 4 sub-tiles form 16×16 sprite — but for simplicity, draw on first 2 tiles */
    /* Head */
    spx(tiles[0], 3, 1, head); spx(tiles[0], 4, 1, head);
    /* Body */
    spx(tiles[0], 3, 2, body); spx(tiles[0], 4, 2, body);
    spx(tiles[0], 2, 3, body); spx(tiles[0], 3, 3, head); spx(tiles[0], 4, 3, head); spx(tiles[0], 5, 3, body);
    spx(tiles[0], 2, 4, body); spx(tiles[0], 3, 4, head); spx(tiles[0], 4, 4, head); spx(tiles[0], 5, 4, body);
    /* Weapon arm */
    spx(tiles[0], 6, 2, weapon_c); spx(tiles[0], 6, 3, weapon_c); spx(tiles[0], 7, 2, weapon_c);
    /* Legs */
    spx(tiles[0], 3, 5, legs); spx(tiles[0], 4, 5, legs);
    spx(tiles[0], 2, 6, legs); spx(tiles[0], 5, 6, legs);
    spx(tiles[0], 2, 7, legs); spx(tiles[0], 5, 7, legs);
    /* Shield arm */
    spx(tiles[0], 1, 3, weapon_c); spx(tiles[0], 1, 4, weapon_c);
}

/* Draw archer (bow on back) */
static void draw_archer(u8 tiles[4][32], u8 head, u8 body, u8 legs) {
    draw_humanoid(tiles, head, body, legs, 6);
    /* Bow */
    spx(tiles[0], 0, 2, 7); spx(tiles[0], 0, 3, 7); spx(tiles[0], 0, 4, 7);
}

/* Draw mage (hat + staff) */
static void draw_mage(u8 tiles[4][32], u8 head, u8 body, u8 legs) {
    draw_humanoid(tiles, head, body, legs, 8);
    /* Pointed hat */
    spx(tiles[0], 3, 0, 8); spx(tiles[0], 4, 0, 8);
    /* Staff */
    spx(tiles[0], 7, 0, 9); spx(tiles[0], 7, 1, 9); spx(tiles[0], 7, 2, 9);
    spx(tiles[0], 7, 3, 8); /* orb */
}

/* Draw medic (cross symbol) */
static void draw_medic(u8 tiles[4][32], u8 head, u8 body, u8 legs) {
    draw_humanoid(tiles, head, body, legs, 10);
    /* Cross on body */
    spx(tiles[0], 3, 3, 11); spx(tiles[0], 4, 3, 11); spx(tiles[0], 4, 2, 11); spx(tiles[0], 4, 4, 11);
}

void unit_sprites_load(void) {
    u16 *obj = (u16 *)VRAM_OBJ;
    u8 tiles[4][32];

    /* --- Player Faction (palette 0) --- */
    /* Colors: 0=transparent, 1=skin, 2=dark blue uniform, 3=boots, 6=gray metal, 7=brown */

    /* CLASS_SOLDIER — tiles 48-51 */
    draw_humanoid(tiles, 1, 2, 3, 6);
    for (int i = 0; i < 4; i++) write_st(obj, 48 + i, tiles[i]);

    /* CLASS_KNIGHT — tiles 52-55 */
    draw_humanoid(tiles, 1, 5, 6, 7); /* heavier armor */
    spx(tiles[0], 1, 3, 7); spx(tiles[0], 1, 4, 7); /* shield */
    for (int i = 0; i < 4; i++) write_st(obj, 52 + i, tiles[i]);

    /* CLASS_ARCHER — tiles 56-59 */
    draw_archer(tiles, 1, 2, 3);
    for (int i = 0; i < 4; i++) write_st(obj, 56 + i, tiles[i]);

    /* CLASS_MAGE — tiles 60-63 */
    draw_mage(tiles, 1, 8, 3); /* purple robe */
    for (int i = 0; i < 4; i++) write_st(obj, 60 + i, tiles[i]);

    /* CLASS_THIEF — tiles 64-67 */
    draw_humanoid(tiles, 1, 9, 3, 10); /* dark outfit */
    for (int i = 0; i < 4; i++) write_st(obj, 64 + i, tiles[i]);

    /* CLASS_MEDIC — tiles 68-71 */
    draw_medic(tiles, 1, 11, 3); /* white coat */
    for (int i = 0; i < 4; i++) write_st(obj, 68 + i, tiles[i]);

    /* --- Enemy Faction (palette 1) — tiles 72-95 --- */
    /* Same shapes but will use enemy palette (red/dark) */

    /* CLASS_SOLDIER — tiles 72-75 */
    draw_humanoid(tiles, 1, 12, 13, 14);
    for (int i = 0; i < 4; i++) write_st(obj, 72 + i, tiles[i]);

    /* CLASS_KNIGHT — tiles 76-79 */
    draw_humanoid(tiles, 1, 12, 14, 13);
    spx(tiles[0], 1, 3, 13); spx(tiles[0], 1, 4, 13);
    for (int i = 0; i < 4; i++) write_st(obj, 76 + i, tiles[i]);

    /* CLASS_ARCHER — tiles 80-83 */
    draw_archer(tiles, 1, 12, 13);
    for (int i = 0; i < 4; i++) write_st(obj, 80 + i, tiles[i]);

    /* CLASS_MAGE — tiles 84-87 */
    draw_mage(tiles, 1, 15, 13);
    for (int i = 0; i < 4; i++) write_st(obj, 84 + i, tiles[i]);

    /* CLASS_THIEF — tiles 88-91 */
    draw_humanoid(tiles, 1, 13, 14, 15);
    for (int i = 0; i < 4; i++) write_st(obj, 88 + i, tiles[i]);

    /* CLASS_MEDIC — tiles 92-95 */
    draw_medic(tiles, 1, 15, 13);
    for (int i = 0; i < 4; i++) write_st(obj, 92 + i, tiles[i]);
}