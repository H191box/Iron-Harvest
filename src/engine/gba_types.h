/*
 * Iron Harvest: Advance — Type Definitions
 * Basic types, fixed-point math, and utility macros
 */

#ifndef GBA_TYPES_H
#define GBA_TYPES_H

#include "gba_header.h"

/* Basic types */
typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef signed char        s8;
typedef signed short       s16;
typedef signed int         s32;
typedef volatile unsigned char  vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int   vu32;
typedef int                bool;
#define TRUE  1
#define FALSE 0

/* 8.8 fixed-point (for sub-pixel positioning) */
typedef s16 fixed8_8;
#define FIXED_SHIFT 8
#define INT_TO_FIXED(x)   ((fixed8_8)((x) << FIXED_SHIFT))
#define FIXED_TO_INT(x)   ((s16)((x) >> FIXED_SHIFT))
#define FIXED_ONE         INT_TO_FIXED(1)
#define FIXED_HALF        INT_TO_FIXED(1) / 2
#define FIXED_MUL(a, b)   (((s32)(a) * (s32)(b)) >> FIXED_SHIFT)
#define FIXED_DIV(a, b)   (((s32)(a) << FIXED_SHIFT) / (s32)(b))
#define FIXED_LERP(a, b, t) (a + FIXED_MUL(b - a, t))

/* 4.4 fixed-point (for simple fractions) */
typedef u8 fixed4_4;
#define FIXED4_SHIFT 4
#define INT_TO_FIXED4(x) ((fixed4_4)((x) << FIXED4_SHIFT))
#define FIXED4_TO_INT(x) ((u8)((x) >> FIXED4_SHIFT))

/* Utility macros */
#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#define MAX(a, b)  ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX(x, lo), hi)
#define ABS(x)     ((x) < 0 ? -(x) : (x))
#define SWAP(a, b) do { typeof(a) _t = a; a = b; b = _t; } while(0)

/* Array size */
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

/* Bit manipulation */
#define BIT(n)  (1 << (n))
#define SET_BIT(reg, bit)   ((reg) |= (bit))
#define CLR_BIT(reg, bit)   ((reg) &= ~(bit))
#define TOG_BIT(reg, bit)   ((reg) ^= (bit))

/* Unused variable suppression */
#define UNUSED(x) (void)(x)

/* Alignment for GBA hardware */
#define ALIGN4 __attribute__((aligned(4)))
#define ALIGN8 __attribute__((aligned(8)))

/* IWRAM placement macro */
#define IWRAM_CODE __attribute__((section(".iwram")))

/* Fast register access */
#define REG_WRITE(addr, val) (*(vu16 *)(addr) = (val))
#define REG_READ(addr)       (*(vu16 *)(addr))

/* Tile coordinate to pixel */
#define TILE_TO_PX(t) ((t) * TILE_SIZE)
#define PX_TO_TILE(p) ((p) / TILE_SIZE)

/* Distance squared (avoid sqrt) */
#define DIST_SQ(x1, y1, x2, y2) (((s32)(x2)-(s32)(x1))*((s32)(x2)-(s32)(x1)) + ((s32)(y2)-(s32)(y1))*((s32)(y2)-(s32)(y1)))

/* Manhattan distance */
#define MANHATTAN(x1, y1, x2, y2) (ABS((s16)(x2)-(s16)(x1)) + ABS((s16)(y2)-(s16)(y1)))

/* Simple RNG - xorshift */
static inline u16 rng_next(u16 *seed) {
    *seed ^= *seed << 7;
    *seed ^= *seed >> 9;
    *seed ^= *seed << 8;
    return *seed;
}

/* Wait for VBlank */
static inline void wait_vblank(void) {
    while (!(REG_DISPSTAT & VBLANK_FLAG));
    while (REG_DISPSTAT & VBLANK_FLAG);
}

/* Internal ROM header - placed at start of ROM */
typedef struct {
    u32  entry_point;       /* ARM branch to ROM code */
    u8   logo[156];         /* Nintendo logo (verified by BIOS) */
    char game_title[12];    /* Uppercase ASCII title */
    char game_code[4];      /* Game code */
    char maker_code[2];     /* Maker code */
    u8   fixed_96;          /* Always 0x96 */
    u8   main_unit_code;    /* 0x00 */
    u8   device_type;       /* 0x00 */
    u8   reserved_7[7];     /* Zeroes */
    u8   game_version;      /* 0x00 */
    u8   hw_compat;         /* 0x00 */
    u8   reserved_8[1];     /* Zero */
    u8   maker_code_ext;    /* Maker code (extended) */
    u8   reserved_9;        /* Zero */
    u8   reserved_A;        /* Zero */
    u32  joybus_entry;      /* 0x00 for normal games */
    u8   padding[56];       /* Zero padding to 0xC0 */
    u8   complement;        /* Checksum of 0xA0-0xBC */
    u16  checksum;          /* Header checksum */
} GBAHeader;

#endif /* GBA_TYPES_H */