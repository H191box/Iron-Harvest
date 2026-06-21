/*
 * Iron Harvest: Advance — System Initialization
 * GBA hardware init, VBlank handler, frame counting
 */

#ifndef SYSTEM_H
#define SYSTEM_H

#include "gba_types.h"

/* Initialize GBA hardware for Mode 0 */
void sys_init(void);

/* VBlank ISR — called automatically */
void sys_vblank_handler(void);

/* Get current frame count */
u32 sys_get_frame(void);

/* Set IRQ enable */
void sys_enable_irq(u16 flags);

/* Set up GBA ROM header (stub for now - gbafix handles real one) */
void sys_rom_header(void);

#endif /* SYSTEM_H */