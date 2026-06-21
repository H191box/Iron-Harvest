/*
 * Iron Harvest: Advance — Main Entry Point
 * ROM entry: _start → main
 *
 * Game loop: init → input → update → render → vblank → repeat
 */

#include "iron_harvest.h"

/* Stack top in IWRAM — 32KB IWRAM, leave room for IWRAM code section */
#define STACK_TOP 0x03007F00

/* ROM entry point — must be at 0x08000000 */
__attribute__((section(".text.entry"), naked))
void _start(void) {
    /* Set up stack pointer in IWRAM */
    asm volatile (
        "ldr r0, =0x03007F00\n"
        "mov sp, r0\n"
        "bl main\n"
        "1: b 1b\n" /* infinite loop if main returns */
    );
}

/* Frame counter for frame skipping */
static u32 frame_counter ALIGN4 = 0;

/* Main game loop */
int main(void) {
    /* Initialize all systems */
    sys_init();
    input_init();
    timer_init();
    spr_init();
    text_init();
    game_state_init();

    /* Main loop */
    while (1) {
        /* Wait for VBlank */
        wait_vblank();

        /* Read input */
        input_update();

        /* Frame skipping for target FPS */
        frame_counter++;
        if (frame_counter % FRAME_SKIP != 0) {
            /* Still render, but don't update game logic */
            game_state_render();
            continue;
        }

        /* Update game state */
        game_state_update();

        /* Render */
        game_state_render();
    }

    return 0; /* never reached */
}