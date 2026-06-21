/*
 * Iron Harvest: Advance — System Implementation
 */

#include "system.h"
#include "gba_header.h"

/* Frame counter (incremented each VBlank) */
static u32 frame_count ALIGN4 = 0;

/* VBlank interrupt handler */
void sys_vblank_handler(void) {
    frame_count++;
    /* Acknowledge VBlank interrupt */
    REG_IF |= IRQ_VBLANK;
}

u32 sys_get_frame(void) {
    return frame_count;
}

void sys_enable_irq(u16 flags) {
    REG_IE |= flags;
    REG_IME = 1;
}

void sys_rom_header(void) {
    /* Real ROM header is handled by gbafix tool post-build.
     * We just need to make sure _start is at 0x08000000. */
}

void sys_init(void) {
    /* Disable interrupts during setup */
    REG_IME = 0;
    REG_IE  = 0;

    /* Initialize display - Mode 0: 4 text BG layers */
    REG_DISPCNT = MODE_0 | BG0_ENABLE | BG1_ENABLE | BG2_ENABLE | BG3_ENABLE | OBJ_ENABLE;

    /* BG0 — Terrain layer (16-color, ScreenBlock 31, CharBase 0) */
    REG_BG0CNT = BG_16COLOR | BG_SIZE_256x256 | BG_SCRENBASE_28 | BG_CHARBASE_0 | 0;

    /* BG1 — Building overlay (16-color, ScreenBlock 30, CharBase 1) */
    REG_BG1CNT = BG_16COLOR | BG_SIZE_256x256 | BG_SCREENBASE_25 | BG_CHARBASE_1 | 1;

    /* BG2 — Unit sprites layer (16-color, ScreenBlock 29, CharBase 2) */
    REG_BG2CNT = BG_16COLOR | BG_SIZE_256x256 | BG_SCREENBASE_22 | BG_CHARBASE_2 | 2;

    /* BG3 — UI/HUD layer (16-color, ScreenBlock 28, CharBase 3) */
    REG_BG3CNT = BG_16COLOR | BG_SIZE_256x256 | BG_SCREENBASE_31 | BG_CHARBASE_3 | 3;

    /* Clear BG scroll offsets */
    REG_BG0HOFS = 0; REG_BG0VOFS = 0;
    REG_BG1HOFS = 0; REG_BG1VOFS = 0;
    REG_BG2HOFS = 0; REG_BG2VOFS = 0;
    REG_BG3HOFS = 0; REG_BG3VOFS = 0;

    /* Window 0 for HUD overlay at bottom */
    REG_WIN0H = 0;           /* disabled horizontally */
    REG_WIN0V = (160 << 8) | 0;
    REG_WININ  = (1 << 0) | (1 << 3) | (1 << 4); /* BG0+BG3+OBJ in window */

    /* Enable VBlank interrupt */
    REG_DISPSTAT = VBLANK_IRQ;
    REG_IE = IRQ_VBLANK;
    REG_IME = 1;

    /* Clear OAM */
    u32 *oam = (u32 *)OAM;
    for (int i = 0; i < 128; i++) {
        oam[i * 4 + 0] = 0x0200; /* attr0: hidden */
        oam[i * 4 + 1] = 0;
        oam[i * 4 + 2] = 0;
        oam[i * 4 + 3] = 0;
    }

    /* Wait for first VBlank to ensure stable state */
    wait_vblank();
}