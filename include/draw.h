#pragma once

#include <vectrex/bios.h>

void line_ex(int8_t x, int8_t y);

void draw2d(int16_t points[][2], const uint16_t num_points, uint8_t scale);

void draw_lines(int16_t points[][2], const uint16_t num_points);

void draw_figure(int16_t points[][3], const uint8_t *path);