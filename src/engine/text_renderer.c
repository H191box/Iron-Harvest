/*
 * Iron Harvest: Advance — Text Renderer Implementation
 * Renders 8×8 font characters to BG3 layer
 */

#include "text_renderer.h"
#include "gba_header.h"
#include "dma.h"
#include "font.h"

/* Text rendering writes to BG3 screenblock */
/* Characters are ASCII 32-126, mapped to tile IDs starting from 0 */

void text_init(void) {
    /* Load font graphics into CharBase 3 (BG3 character data) */
    /* Font data is 95 chars × 8 rows × 1 byte per row = 760 bytes */
    /* Each char is 1 tile = 32 bytes (4bpp 8x8), but our font is 1bpp */
    /* We expand 1bpp → 4bpp at load time */
    u16 *charbase = BG_CHARBLOCK(TEXT_CBBLOCK);

    for (int c = 0; c < 95; c++) {
        const u8 *glyph = font_get_glyph(c);
        for (int row = 0; row < 8; row++) {
            u8 bits = glyph[row];
            /* Expand 1bpp to 4bpp (2 pixels per byte) */
            u16 lo = 0, hi = 0;
            for (int p = 0; p < 4; p++) {
                if (bits & (0x80 >> p))     lo |= (1 << (p * 4));
                if (bits & (0x08 >> p))     hi |= (1 << (p * 4));
            }
            charbase[c * 32 + row * 4 + 0] = lo;
            charbase[c * 32 + row * 4 + 1] = lo >> 8;
            charbase[c * 32 + row * 4 + 2] = hi;
            charbase[c * 32 + row * 4 + 3] = hi >> 8;
        }
    }

    /* Clear BG3 screenblock */
    text_clear_all();
}

void text_draw(u8 x, u8 y, const char *str) {
    text_draw_colored(x, y, str, 0);
}

void text_draw_colored(u8 x, u8 y, const char *str, u8 palette) {
    u16 *sbb = BG_SCREENBLOCK(TEXT_SBBLOCK);
    u16 pal_shift = (palette & 0xF) << 12;

    while (*str) {
        u8 ch = (u8)*str;
        if (ch >= 32 && ch <= 126) {
            u16 tile_id = ch - 32; /* tile 0 = space, tile 1 = '!', etc. */
            sbb[y * 32 + x] = tile_id | pal_shift;
        } else {
            sbb[y * 32 + x] = 0 | pal_shift; /* space for unknown chars */
        }
        str++;
        x++;
    }
}

void text_draw_int(u8 x, u8 y, s32 num) {
    text_draw_int_colored(x, y, num, 0);
}

void text_draw_int_colored(u8 x, u8 y, s32 num, u8 palette) {
    char buf[12];
    int i = 0;
    bool neg = FALSE;

    if (num < 0) {
        neg = TRUE;
        num = -num;
    }

    /* Handle zero */
    if (num == 0) {
        buf[i++] = '0';
    }

    /* Convert to string (reversed) */
    while (num > 0 && i < 11) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }

    /* Reverse */
    int start = 0, end = i - 1;
    while (start < end) {
        char t = buf[start]; buf[start] = buf[end]; buf[end] = t;
        start++; end--;
    }

    /* Add negative sign */
    if (neg) {
        for (int j = 11; j > 0; j--) buf[j] = buf[j-1];
        buf[0] = '-';
        i++;
    }
    buf[i] = '\0';

    text_draw_colored(x, y, buf, palette);
}

void text_clear(u8 x, u8 y, u8 w, u8 h) {
    u16 *sbb = BG_SCREENBLOCK(TEXT_SBBLOCK);
    for (u8 row = y; row < y + h && row < 32; row++) {
        for (u8 col = x; col < x + w && col < 32; col++) {
            sbb[row * 32 + col] = 0;
        }
    }
}

void text_clear_all(void) {
    u16 *sbb = BG_SCREENBLOCK(TEXT_SBBLOCK);
    for (int i = 0; i < 1024; i++) {
        sbb[i] = 0;
    }
}