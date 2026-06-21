/*
 * Iron Harvest: Advance — GBA Register Definitions
 * Game Boy Advance hardware register addresses and bit definitions
 */

#ifndef GBA_HEADER_H
#define GBA_HEADER_H

#include <stdint.h>

/* Memory-mapped I/O base */
#define REG_BASE  0x04000000

/* Display registers */
#define REG_DISPCNT   (*(volatile u16 *)(REG_BASE + 0x000))
#define REG_DISPSTAT  (*(volatile u16 *)(REG_BASE + 0x004))
#define REG_VCOUNT    (*(volatile u16 *)(REG_BASE + 0x006))

/* Background control registers */
#define REG_BG0CNT    (*(volatile u16 *)(REG_BASE + 0x008))
#define REG_BG1CNT    (*(volatile u16 *)(REG_BASE + 0x00A))
#define REG_BG2CNT    (*(volatile u16 *)(REG_BASE + 0x00C))
#define REG_BG3CNT    (*(volatile u16 *)(REG_BASE + 0x00E))

/* Background scroll registers */
#define REG_BG0HOFS   (*(volatile u16 *)(REG_BASE + 0x010))
#define REG_BG0VOFS   (*(volatile u16 *)(REG_BASE + 0x012))
#define REG_BG1HOFS   (*(volatile u16 *)(REG_BASE + 0x014))
#define REG_BG1VOFS   (*(volatile u16 *)(REG_BASE + 0x016))
#define REG_BG2HOFS   (*(volatile u16 *)(REG_BASE + 0x018))
#define REG_BG2VOFS   (*(volatile u16 *)(REG_BASE + 0x01A))
#define REG_BG3HOFS   (*(volatile u16 *)(REG_BASE + 0x01C))
#define REG_BG3VOFS   (*(volatile u16 *)(REG_BASE + 0x01E))

/* Window registers */
#define REG_WIN0H     (*(volatile u16 *)(REG_BASE + 0x040))
#define REG_WIN1H     (*(volatile u16 *)(REG_BASE + 0x042))
#define REG_WIN0V     (*(volatile u16 *)(REG_BASE + 0x044))
#define REG_WIN1V     (*(volatile u16 *)(REG_BASE + 0x046))
#define REG_WININ     (*(volatile u16 *)(REG_BASE + 0x048))
#define REG_WINOUT    (*(volatile u16 *)(REG_BASE + 0x04A))

/* MOSAIC, BLEND control */
#define REG_MOSAIC    (*(volatile u16 *)(REG_BASE + 0x04C))
#define REG_BLDCNT    (*(volatile u16 *)(REG_BASE + 0x050))
#define REG_BLDALPHA  (*(volatile u16 *)(REG_BASE + 0x052))
#define REG_BLDY      (*(volatile u16 *)(REG_BASE + 0x054))

/* DMA registers */
#define REG_DMA0SAD   (*(volatile u32 *)(REG_BASE + 0x0B0))
#define REG_DMA0DAD   (*(volatile u32 *)(REG_BASE + 0x0B4))
#define REG_DMA0CNT   (*(volatile u16 *)(REG_BASE + 0x0B8))
#define REG_DMA1SAD   (*(volatile u32 *)(REG_BASE + 0x0BC))
#define REG_DMA1DAD   (*(volatile u32 *)(REG_BASE + 0x0C0))
#define REG_DMA1CNT   (*(volatile u16 *)(REG_BASE + 0x0C4))
#define REG_DMA2SAD   (*(volatile u32 *)(REG_BASE + 0x0C8))
#define REG_DMA2DAD   (*(volatile u32 *)(REG_BASE + 0x0CC))
#define REG_DMA2CNT   (*(volatile u16 *)(REG_BASE + 0x0D0))
#define REG_DMA3SAD   (*(volatile u32 *)(REG_BASE + 0x0D4))
#define REG_DMA3DAD   (*(volatile u32 *)(REG_BASE + 0x0D8))
#define REG_DMA3CNT   (*(volatile u16 *)(REG_BASE + 0x0DC))

/* Timer registers */
#define REG_TM0CNT    (*(volatile u16 *)(REG_BASE + 0x100))
#define REG_TM0D      (*(volatile u16 *)(REG_BASE + 0x102))
#define REG_TM1CNT    (*(volatile u16 *)(REG_BASE + 0x104))
#define REG_TM1D      (*(volatile u16 *)(REG_BASE + 0x106))
#define REG_TM2CNT    (*(volatile u16 *)(REG_BASE + 0x108))
#define REG_TM2D      (*(volatile u16 *)(REG_BASE + 0x10A))
#define REG_TM3CNT    (*(volatile u16 *)(REG_BASE + 0x10C))
#define REG_TM3D      (*(volatile u16 *)(REG_BASE + 0x10E))

/* Input registers */
#define REG_KEYINPUT  (*(volatile u16 *)(REG_BASE + 0x130))
#define REG_KEYCNT    (*(volatile u16 *)(REG_BASE + 0x132))

/* Sound registers (brief) */
#define REG_SND1CNT_L (*(volatile u16 *)(REG_BASE + 0x060))
#define REG_SND1CNT_H (*(volatile u16 *)(REG_BASE + 0x062))
#define REG_SND1CNT_X (*(volatile u16 *)(REG_BASE + 0x064))
#define REG_SND2CNT_L (*(volatile u16 *)(REG_BASE + 0x068))
#define REG_SND2CNT_H (*(volatile u16 *)(REG_BASE + 0x06C))
#define REG_SND3CNT_L (*(volatile u16 *)(REG_BASE + 0x070))
#define REG_SND3CNT_H (*(volatile u16 *)(REG_BASE + 0x072))
#define REG_SND3CNT_X (*(volatile u16 *)(REG_BASE + 0x074))
#define REG_SND4CNT_L (*(volatile u16 *)(REG_BASE + 0x078))
#define REG_SND4CNT_H (*(volatile u16 *)(REG_BASE + 0x07C))
#define REG_SND4CNT_F (*(volatile u16 *)(REG_BASE + 0x07E))
#define REG_SNDCNT    (*(volatile u16 *)(REG_BASE + 0x080))
#define REG_SNDSTAT   (*(volatile u16 *)(REG_BASE + 0x084))
#define REG_SNDBIAS   (*(volatile u16 *)(REG_BASE + 0x088))
#define REG_FIFO_A    (*(volatile u32 *)(REG_BASE + 0x0A0))
#define REG_FIFO_B    (*(volatile u32 *)(REG_BASE + 0x0A4))

/* Interrupt registers */
#define REG_IE        (*(volatile u16 *)(REG_BASE + 0x200))
#define REG_IF        (*(volatile u16 *)(REG_BASE + 0x202))
#define REG_IME       (*(volatile u16 *)(REG_BASE + 0x208))

/* ---- DISPCNT bits ---- */
#define MODE_0     (0)
#define MODE_1     (1)
#define MODE_2     (2)
#define MODE_3     (3)
#define MODE_4     (4)
#define MODE_5     (5)
#define BG0_ENABLE (1 << 0)
#define BG1_ENABLE (1 << 1)
#define BG2_ENABLE (1 << 2)
#define BG3_ENABLE (1 << 3)
#define OBJ_ENABLE (1 << 4)
#define WIN0_ENABLE (1 << 13)
#define WIN1_ENABLE (1 << 14)
#define OBJ_WIN_ENABLE (1 << 15)

/* ---- DISPSTAT bits ---- */
#define VBLANK_FLAG    (1 << 0)
#define HBLANK_FLAG    (1 << 1)
#define VCOUNT_FLAG    (1 << 2)
#define VBLANK_IRQ     (1 << 3)
#define HBLANK_IRQ     (1 << 4)
#define VCOUNT_IRQ     (1 << 5)

/* ---- BGCNT bits ---- */
#define BG_16COLOR      (0 << 7)
#define BG_256COLOR     (1 << 7)
#define BG_SCRENBASE_31 (0 << 8)
#define BG_SCRENBASE_28 (1 << 8)
#define BG_SCRENBASE_25 (2 << 8)
#define BG_SCRENBASE_22 (3 << 8)
#define BG_CHARBASE_0   (0 << 2)
#define BG_CHARBASE_1   (1 << 2)
#define BG_CHARBASE_2   (2 << 2)
#define BG_CHARBASE_3   (3 << 2)
#define BG_WRAP         (1 << 13)
#define BG_SIZE_256x256 (0 << 14)
#define BG_SIZE_512x256 (1 << 14)
#define BG_SIZE_256x512 (2 << 14)
#define BG_SIZE_512x512 (3 << 14)

/* ---- DMA control bits ---- */
#define DMA_ENABLE       (1 << 15)
#define DMA_IRQ          (1 << 14)
#define DMA_16BIT        (0 << 10)
#define DMA_32BIT        (1 << 10)
#define DMA_REPEAT       (1 << 9)
#define DMA_NOW          (1 << 28)
#define DMA_AT_VBLANK    (0 << 12)
#define DMA_AT_HBLANK    (1 << 12)
#define DMA_AT_FIFO      (2 << 12)
#define DMA_SRC_INC      (0 << 7)
#define DMA_SRC_DEC      (1 << 7)
#define DMA_SRC_FIXED    (2 << 7)
#define DMA_DST_INC      (0 << 5)
#define DMA_DST_DEC      (1 << 5)
#define DMA_DST_FIXED    (2 << 5)

/* ---- Timer bits ---- */
#define TIMER_ENABLE    (1 << 7)
#define TIMER_IRQ       (1 << 6)
#define TIMER_CASCADE   (1 << 2)
#define TIMER_FREQ_1    (0)
#define TIMER_FREQ_64   (1)
#define TIMER_FREQ_256  (2)
#define TIMER_FREQ_1024 (3)

/* ---- Keypad bits ---- */
#define KEY_A      (1 << 0)
#define KEY_B      (1 << 1)
#define KEY_SELECT (1 << 2)
#define KEY_START  (1 << 3)
#define KEY_RIGHT  (1 << 4)
#define KEY_LEFT   (1 << 5)
#define KEY_UP     (1 << 6)
#define KEY_DOWN   (1 << 7)
#define KEY_R      (1 << 8)
#define KEY_L      (1 << 9)

/* ---- Interrupt flags ---- */
#define IRQ_VBLANK  (1 << 0)
#define IRQ_HBLANK  (1 << 1)
#define IRQ_VCOUNT  (1 << 2)
#define IRQ_TIMER0  (1 << 3)
#define IRQ_TIMER1  (1 << 4)
#define IRQ_TIMER2  (1 << 5)
#define IRQ_TIMER3  (1 << 6)
#define IRQ_SERIAL  (1 << 7)
#define IRQ_DMA0    (1 << 8)
#define IRQ_DMA1    (1 << 9)
#define IRQ_DMA2    (1 << 10)
#define IRQ_DMA3    (1 << 11)
#define IRQ_KEYPAD  (1 << 12)
#define IRQ_GAMEPAK (1 << 13)

/* ---- Memory addresses ---- */
#define VRAM        ((u16 *)0x06000000)
#define VRAM_BG     ((u16 *)0x06000000)
#define VRAM_OBJ    ((u16 *)0x06010000)
#define OAM         ((u32 *)0x07000000)
#define PAL_BG      ((u16 *)0x05000000)
#define PAL_OBJ     ((u16 *)0x05000200)
#define EWRAM       ((u8  *)0x02000000)
#define IWRAM       ((u8  *)0x03000000)
#define SRAM        ((u8  *)0x0E000000)

/* VRAM layout for our 4-layer text mode */
#define BG_CHARBLOCK(n) ((u16 *)(VRAM + ((n) * 0x4000)))
#define BG_SCREENBLOCK(n) ((u16 *)(VRAM + 0x8000 + ((n) * 0x800)))

/* Screen dimensions */
#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 160
#define TILE_SIZE     16
#define TILES_X       15  /* visible tiles horizontally */
#define TILES_Y       10  /* visible tiles vertically */

/* Sprite info */
#define MAX_SPRITES 128
#define OBJ_SIZE_16x16 (0)
#define OBJ_SIZE_32x32 (2)
#define OBJ_SIZE_32x16 (4)
#define OBJ_SIZE_16x32 (6)
#define OBJ_4BPP       (0 << 13)
#define OBJ_8BPP       (1 << 13)
#define OBJ_NORMAL     (0 << 10)
#define OBJ_SEMITRANS  (1 << 10)
#define OBJ_HIDE       (2 << 10)

#endif /* GBA_HEADER_H */