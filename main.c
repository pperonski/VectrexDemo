/*

To do:

- add vertical scalling to the cube
- tilt the view of the cube

Plans for demos:

1. Rotating and squashing cube

2. Wave lines

3. Moving through tunnel

4. Moving through asteroid field

5. Planet with orbiting moon

*/

#include <vectrex/bios.h>
#include "draw.h"
#include "point_transformation.h"
#include "config.h"

int main()
{
    int16_t rectangle[8][3] =
        {
            {-32, -32, -32}, /* 0 */
            {32, -32, -32},  /* 1 */
            {32, 32, -32},   /* 2 */
            {-32, 32, -32},  /* 3 */
            {-32, -32, 32},  /* 4 */
            {32, -32, 32},   /* 5 */
            {32, 32, 32},    /* 6 */
            {-32, 32, 32}    /* 7 */
    };

    /* Pairs of vertex indices to draw as lines */
    static const uint8_t cube_path[] =
        {
            PATH_MOVE | 0, 1, 2, 3, 0, 4, 5, 6, 7, 4, /* back face, down, front face */
            PATH_MOVE | 1, 5,
            PATH_MOVE | 2, 6,
            PATH_MOVE | 3, 7,
            PATH_END};

    int16_t transformed_rectangle[8][3];
    int16_t translated_rectangle[8][3];

    uint8_t angle = 0;

    while (1)
    {
        wait_retrace();
        intensity(0x7f);
        set_scale(0x7f);

        rotate_point(AXIS_Y, angle, 0, 0, 0, rectangle, transformed_rectangle, 8);

        rotate_point(AXIS_X, 12, 0, 0, -16, transformed_rectangle, translated_rectangle, 8);

        draw_figure(translated_rectangle, cube_path);

        angle += 4;
    }

    return 0;
}