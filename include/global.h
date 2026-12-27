#pragma once

#include <vectrex/stdlib.h>

typedef struct
{
    /* music player (instead of the WP_RAM addresses) */
    uint8_t regs[14];
    uint16_t wp_acc;
    uint8_t wp_fi, wp_step;
    uint16_t wp_bar;
    uint8_t cur_bass, cur_lead, cur_drum, cur_loud;
} Globals;

// Make sure that all globals variables are stored in RAM
#define STATE_ADDR 0xC880
#define GLOBALS (*(Globals *)STATE_ADDR)

#define VEC_LOOP_COUNT (*(uint16_t *)0xC825)
// 0.2 ms seconds is one frame so 1/0.2 = 5
#define SECONDS_TO_TICKS(x) (x * 5)