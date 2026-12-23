#pragma once

#include <vectrex/stdlib.h>

typedef enum
{
    AXIS_X = 0,
    AXIS_Y = 1,
    AXIS_Z = 2
} rot_axis_t;

void translate(const int8_t x, const int8_t y, const int8_t z, int16_t points[][3], int16_t output[][3], const uint16_t num_points);

void rotate_point(const rot_axis_t axis, const uint8_t angle,
                  const int16_t cx, const int16_t cy, const int16_t cz,
                  int16_t input[][3], int16_t output[][3],
                  const uint16_t num_points);