/*

To do:

- add vertical scalling to the cube
- tilt the view of the cube

Plans for demos:

1. Rotating and squashing cube - done

2. Wave lines

3. Moving through tunnel - started

4. Moving through asteroid field - started

5. Planet with orbiting moon

Now playing raw samples is not quite possible, so we are left
with synthesised sound. It is better than nothing I guess.

*/

#include <vectrex/bios.h>
#include "draw.h"
#include "point_transformation.h"
#include "audio.h"
#include "config.h"
#include "global.h"

void refresh()
{
    if (!wp_frame()) /* fill the BIOS music work buffer */
        wp_init();
    wait_retrace();
    vx_do_sound();
}

void cude_demo()
{
    static int16_t demo_counter = 0;

    int16_t plane[4][3] = {
        {-32, 0, -32},
        {32, 0, -32},
        {32, 0, 32},
        {-32, 0, 32}};

    int16_t cube[8][3] =
        {
            {-32, 0, -32},  /* 0 */
            {32, 0, -32},   /* 1 */
            {32, 64, -32},  /* 2 */
            {-32, 64, -32}, /* 3 */
            {-32, 0, 32},   /* 4 */
            {32, 0, 32},    /* 5 */
            {32, 64, 32},   /* 6 */
            {-32, 64, 32}   /* 7 */
    };

    /* Pairs of vertex indices to draw as lines */
    const uint8_t cube_path[] =
        {
            PATH_MOVE | 0, 1, 2, 3, 0, 4, 5, 6, 7, 4, /* back face, down, front face */
            PATH_MOVE | 1, 5,
            PATH_MOVE | 2, 6,
            PATH_MOVE | 3, 7,
            PATH_END};

    const uint8_t plane_path[] = {
        PATH_MOVE | 0, 1, 2, 3, 0, PATH_END};

    int16_t transformed_rectangle[8][3];
    int16_t translated_rectangle[8][3];

    uint8_t angle = 0;

    int16_t height = 64;

    int8_t forwad_backward = -4;

    uint8_t plane_draw = 0;

    uint16_t start = VEC_LOOP_COUNT;

    while (1)
    {
        refresh();

        intensity(0x7f);
        set_scale(0x7f);

        if (plane_draw)
        {
            plane[0][0] = -height;
            plane[0][2] = -height;
            plane[1][0] = height;
            plane[1][2] = -height;
            plane[2][0] = height;
            plane[2][2] = height;
            plane[3][0] = -height;
            plane[3][2] = height;

            rotate_point(AXIS_Y, angle, 0, 0, 0, plane, transformed_rectangle, 4);

            rotate_point(AXIS_X, 12, 0, 0, -16, transformed_rectangle, translated_rectangle, 4);

            draw_figure(translated_rectangle, plane_path);
        }
        else
        {
            cube[2][1] = height;
            cube[3][1] = height;
            cube[6][1] = height;
            cube[7][1] = height;

            rotate_point(AXIS_Y, angle, 0, 0, 0, cube, transformed_rectangle, 8);

            rotate_point(AXIS_X, 12, 0, 0, -16, transformed_rectangle, translated_rectangle, 8);

            draw_figure(translated_rectangle, cube_path);
        }

        angle += 4;

        demo_counter++;

        height += forwad_backward;

        if (plane_draw)
        {
            if (height <= 32)
            {
                forwad_backward = 1;
                plane_draw = 0;
                height = 0;
            }
            else if (height >= 64)
            {
                forwad_backward = -1;
            }
        }
        else
        {
            if (height <= 0)
            {
                forwad_backward = 4;
                plane_draw = 1;
                height = 32;
            }
            else if (height >= 64)
            {
                forwad_backward = -4;
            }
        }

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(30))
        {
            return;
        }
    }
}

void tunnel_demo()
{
    // I need to think it through
    int16_t hexagon[][3] = {
        {50, 0, 0},
        {25, 43, 0},
        {-25, 43, 0},
        {-50, 0, 0},
        {-25, -43, 0},
        {25, -43, 0}};

    int16_t tunnel_outlines[][2][2] = {
        {{16, 0}, {100, 0}},
        {{8, 13}, {50, 86}},
        {{-7, 13}, {-49, 86}},
        {{-16, 0}, {-100, 0}},
        {{-8, -13}, {-50, -86}},
        {{8, -13}, {50, -86}}};

    const uint8_t hexagon_path[] = {
        PATH_MOVE | 0, 1, 2, 3, 4, 5, 0, PATH_END};

    int16_t transformed_hexagon[6][3];

    uint16_t start = VEC_LOOP_COUNT;

    uint8_t angle = 0;
    uint8_t scale = 40;

    while (1)
    {
        refresh();
        intensity(0x7f);
        set_scale(0x7f);

        // draw tunnel outline
        for (uint8_t i = 0; i < 6; i++)
        {
            draw_lines(tunnel_outlines[i], 2);
        }

        set_scale(40);
        draw_figure(hexagon, hexagon_path);

        set_scale(scale);
        draw_figure(hexagon, hexagon_path);

        scale++;

        if (scale == 254)
        {
            scale = 40;
        }

        set_scale(254);
        draw_figure(hexagon, hexagon_path);

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(600))
        {
            return;
        }
    }
}

void asteroids_demo()
{
    // It works quite well
    // but it would be nice to avoid overlapps between
    // objects as much as possible.
    // maybe use smaller objects/smaller max scale to make
    // asteroids not too big
    //
    // we can also make fixed points for spawning points
    // or let's make asteroids fixed and only change thier z
    // coordinates
    //
    // We need decrease size of asteroids or increase spacing between
    // them
    // or increase distance between
    //
    // We can decrease its total amount on the screen and
    // introduce several types of asteroids

    const int16_t points_count = 16;

    int16_t points[16][3];

    for (uint8_t y = 0; y < 4; y++)
    {
        for (uint8_t x = 0; x < 4; x++)
        {
            uint16_t id = y * 4 + x;
            points[id][0] = -50 + x * 25;
            points[id][1] = -50 + y * 25;
            points[id][2] = (random() + 127) / 2;
        }
    }

    // First point is starting coordinates
    // and other are difference for line call
    const int16_t stone[][2] = {
        {50, 0},
        {-24, 43},
        {-50, 0},
        {-25, -43},
        {24, -43},
        {50, 0},
        {24, 43}};

    uint16_t start = VEC_LOOP_COUNT;

    int16_t z = 0;

    while (1)
    {
        refresh();
        intensity(0x7f);
        set_scale(0x7f);

        for (uint8_t i = 0; i < points_count; i++)
        {
            int16_t *p = points[i];

            int16_t x = stone[0][0] + p[0];
            int16_t y = stone[0][1] + p[1];

            p[2] -= 1;

            if (p[2] < 0 || p[2] > 127)
            {
                // give random coordinates
                p[2] = 127;
                continue;
            }

            uint8_t scale = 127 - (uint8_t)p[2];

            set_scale(0x7f);
            reset_beam();
            move((int8_t)y, (int8_t)x);
            set_scale(scale);

            for (uint8_t i = 1; i < 7; i++)
            {
                line_ex((int8_t)stone[i][0], (int8_t)stone[i][1]);
            }
        }

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(600))
        {
            return;
        }
    }
}

int main()
{
    asteroids_demo();
    wp_init();
    tunnel_demo();
    cude_demo();
    return 0;
}