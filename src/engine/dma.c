/*
 * Iron Harvest: Advance — DMA Implementation
 * Uses DMA3 (highest priority) for fast transfers
 */

#include "dma.h"
#include "gba_header.h"

void dma_copy16(const void *src, void *dst, u32 count) {
    if (count == 0) return;
    REG_DMA3SAD = (u32)src;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = count | DMA_ENABLE | DMA_16BIT | DMA_NOW;
}

void dma_copy32(const void *src, void *dst, u32 count) {
    if (count == 0) return;
    REG_DMA3SAD = (u32)src;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = count | DMA_ENABLE | DMA_32BIT | DMA_NOW;
}

void dma_fill16(u16 val, void *dst, u32 count) {
    if (count == 0) return;
    REG_DMA3SAD = (u32)&val;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = count | DMA_ENABLE | DMA_16BIT | DMA_SRC_FIXED | DMA_NOW;
}

void dma_fill32(u32 val, void *dst, u32 count) {
    if (count == 0) return;
    REG_DMA3SAD = (u32)&val;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = count | DMA_ENABLE | DMA_32BIT | DMA_SRC_FIXED | DMA_NOW;
}

void dma_to_vram(const void *src, void *dst, u32 words) {
    /* Wait for any pending VRAM access */
    while (REG_DMA3CNT & DMA_ENABLE);
    dma_copy16(src, dst, words);
}

void dma_to_oam(const void *src, u32 words) {
    while (REG_DMA3CNT & DMA_ENABLE);
    dma_copy32(src, OAM, words);
}

void dma_clear_screenblock(u16 screenblock) {
    u16 *sb = BG_SCREENBLOCK(screenblock);
    dma_fill16(0, sb, 512);
}