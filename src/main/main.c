/*
 * Iron Harvest: Tactics — Main Entry Point
 */

#include "iron_harvest.h"

#define STACK_TOP 0x03007F00

__attribute__((section(".text.entry"), naked))
void _start(void) {
    asm volatile (
        "ldr r0, =0x03007F00\n"
        "mov sp, r0\n"
        "bl main\n"
        "1: b 1b\n"
    );
}

static u32 frame_counter ALIGN4 = 0;

int main(void) {
    sys_init();
    input_init();
    timer_init();
    spr_init();
    text_init();
    game_state_init();

    while (1) {
        wait_vblank();
        input_update();

        frame_counter++;
        if (frame_counter % FRAME_SKIP != 0) {
            game_state_render();
            continue;
        }

        game_state_update();
        game_state_render();
    }

    return 0;
}