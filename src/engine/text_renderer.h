/*
 * Iron Harvest: Advance — Text Renderer
 * 8×8 bitmap font rendering to BG3 (UI layer)
 */

#ifndef TEXT_RENDERER_H
#define TEXT_RENDERER_H

#include "gba_types.h"

/* Initialize text system — loads font to CharBase */
void text_init(void);

/* Draw a string at BG3 tile position (x, y) in tiles (8×8 each) */
void text_draw(u8 x, u8 y, const char *str);

/* Draw a string with specific palette */
void text_draw_colored(u8 x, u8 y, const char *str, u8 palette);

/* Draw an integer at position */
void text_draw_int(u8 x, u8 y, s32 num);

/* Draw an integer with palette */
void text_draw_int_colored(u8 x, u8 y, s32 num, u8 palette);

/* Clear a region of BG3 */
void text_clear(u8 x, u8 y, u8 w, u8 h);

/* Clear entire BG3 */
void text_clear_all(void);

/* BG3 screenblock and charbase for text */
#define TEXT_SBBLOCK 27
#define TEXT_CBBLOCK 3

#endif /* TEXT_RENDERER_H */