#pragma once

#include <vectrex/bios.h>

#define DOTTED_PATTERN 0x80

void lines_pat(int8_t *list, uint8_t nr_lines, uint8_t pattern);

void line_pat(int8_t x, int8_t y, uint8_t pattern);

void line_ex(int8_t x, int8_t y);

void draw2d(int16_t points[][2], const uint16_t num_points, uint8_t scale);

void draw_lines(const int16_t points[][2], const uint16_t num_points);

void draw_figure(int16_t points[][3], const uint8_t *path);

void draw_figure_2d(const int8_t points[][2], const uint8_t *path);