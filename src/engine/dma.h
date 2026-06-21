/*
 * Iron Harvest: Advance — DMA Utilities
 * Fast memory copies using GBA DMA channels
 */

#ifndef DMA_H
#define DMA_H

#include "gba_types.h"

/* 16-bit DMA copy (src → dst) */
void dma_copy16(const void *src, void *dst, u32 count);

/* 32-bit DMA copy (src → dst) */
void dma_copy32(const void *src, void *dst, u32 count);

/* 16-bit DMA fill (val → dst) — memset equivalent */
void dma_fill16(u16 val, void *dst, u32 count);

/* 32-bit DMA fill */
void dma_fill32(u32 val, void *dst, u32 count);

/* Copy tile data to VRAM char block (16-bit, safe) */
void dma_to_vram(const void *src, void *dst, u32 words);

/* Copy to OAM (32-bit) */
void dma_to_oam(const void *src, u32 words);

/* Fast clear of a BG screenblock (512 halfwords = 1KB) */
void dma_clear_screenblock(u16 screenblock);

#endif /* DMA_H */