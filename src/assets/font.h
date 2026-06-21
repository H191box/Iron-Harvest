/*
 * Iron Harvest: Advance — Font Data
 * 8×8 bitmap font, 95 printable ASCII characters (32-126)
 */

#ifndef FONT_H
#define FONT_H

#include "gba_types.h"

/* Get pointer to glyph data (8 bytes per character, 1bpp) */
const u8 *font_get_glyph(u8 char_index);

#endif /* FONT_H */