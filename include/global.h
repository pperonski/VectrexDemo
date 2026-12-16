#pragma once

#include <vectrex/stdlib.h>

typedef struct
{
    /* music player (instead of the WP_RAM addresses) */
    uint8_t regs[14];
    uint8_t wp_acc, wp_fi, wp_step;
    uint16_t wp_bar;
    uint8_t cur_bass, cur_lead, cur_drum, cur_loud;
} Globals;

// Make sure that all globals variables are stored in RAM
#define STATE_ADDR 0xC880
#define GLOBALS (*(Globals *)STATE_ADDR)