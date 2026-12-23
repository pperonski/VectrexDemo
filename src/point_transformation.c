#include <vectrex/stdlib.h>

#include "point_transformation.h"
#include "trig.h"

void translate(const int8_t x, const int8_t y, const int8_t z, int16_t points[][3], int16_t output[][3], const uint16_t num_points)
{
    for (uint16_t i = 0; i < num_points; i++)
    {
        output[i][0] = points[i][0] + x;
        output[i][1] = points[i][1] + y;
        output[i][2] = points[i][2] + z;
    }
}

static const uint8_t rot_pairs[3][2] =
    {
        {1, 2}, /* X axis: (y, z) */
        {2, 0}, /* Y axis: (z, x) */
        {0, 1}  /* Z axis: (x, y) */
};

void rotate_point(const rot_axis_t axis, const uint8_t angle,
                  const int16_t cx, const int16_t cy, const int16_t cz,
                  int16_t input[][3], int16_t output[][3],
                  const uint16_t num_points)
{
    const int16_t sin_a = sin_table[angle];
    const int16_t cos_a = cos_table[angle];

    const uint8_t a_idx = rot_pairs[axis][0];
    const uint8_t b_idx = rot_pairs[axis][1];
    const uint8_t keep_idx = (uint8_t)axis; /* the component on the rotation axis */

    const int16_t pivot[3] = {cx, cy, cz};

    for (uint16_t i = 0; i < num_points; i++)
    {
        const int32_t a = (int32_t)input[i][a_idx] - pivot[a_idx];
        const int32_t b = (int32_t)input[i][b_idx] - pivot[b_idx];

        output[i][a_idx] = (int16_t)(((a * cos_a) - (b * sin_a)) >> TRIG_SCALE_SHIFT);
        output[i][b_idx] = (int16_t)(((a * sin_a) + (b * cos_a)) >> TRIG_SCALE_SHIFT);
        output[i][keep_idx] = (int16_t)(input[i][keep_idx] - pivot[keep_idx]);
    }
}