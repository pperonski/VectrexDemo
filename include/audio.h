#pragma once

#include <vectrex/stdlib.h>

#define vx_music_flag(f) (*(volatile unsigned char *)0xC856 = (f))

void vx_do_sound();

void wp_init();

uint8_t wp_frame();