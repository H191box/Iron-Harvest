/* Iron Harvest: Advance - Linker Script */
/* GBA memory map layout */

OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    rom    (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
    ewram  (rwx) : ORIGIN = 0x02000000, LENGTH = 256K
    iwram  (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
}

/* IWRAM section for performance-critical code */
SECTIONS
{
    .text 0x08000000 :
    {
        *(.text.entry)
        *(.text .text.*)
    } > rom

    .rodata :
    {
        *(.rodata .rodata.*)
    } > rom

    .data :
    {
        *(.data .data.*)
    } > ewram AT > rom

    .bss :
    {
        __bss_start = .;
        *(.bss .bss.*)
        *(COMMON)
        __bss_end = .;
    } > ewram

    /* IWRAM section - place critical code here */
    .iwram 0x03000000 :
    {
        __iwram_start = .;
        *(.iwram .iwram.*)
        __iwram_end = .;
    } > iwram AT > rom

    __data_lma = LOADADDR(.data);
    __data_start = ADDR(.data);
    __data_end = ADDR(.data) + SIZEOF(.data);

    /DISCARD/ :
    {
        *(.ARM.attributes)
        *(.comment)
        *(.note*)
    }
}