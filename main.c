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

const int16_t stone1[][2] = {
    {6, 51},
    {23, -34},
    {31, 5},
    {33, 20},
    {-15, 26},
    {-20, -10},
    {-32, 14},
    {-20, -21}};

void draw_stone1()
{
    for (uint8_t i = 1; i < 8; i++)
    {
        line((int8_t)stone1[i][1], (int8_t)stone1[i][0]);
    }
}

const int16_t stone2[][2] = {
    {33, 0},
    {-4, 24},
    {-21, 14},
    {-23, -12},
    {-29, -9},
    {4, -29},
    {21, -14},
    {21, -21},
    {30, 47}};

void draw_stone2()
{
    for (uint8_t i = 1; i < 9; i++)
    {
        line((int8_t)stone2[i][1], (int8_t)stone2[i][0]);
    }
}

const int16_t stone3[][2] = {
    {36, 0},
    {-6, 22},
    {-18, 22},
    {-33, -6},
    {-11, -25},
    {-7, -26},
    {15, -25},
    {29, -9},
    {33, 47}};

void draw_stone3()
{
    for (uint8_t i = 1; i < 9; i++)
    {
        line((int8_t)stone3[i][1], (int8_t)stone3[i][0]);
    }
}

const int16_t stone4[][2] = {
    {45, 0},
    {-13, 15},
    {-12, 9},
    {-8, 23},
    {-21, -1},
    {-13, -15},
    {-14, -11},
    {-6, -19},
    {14, -13},
    {4, -16},
    {15, -11},
    {19, 0},
    {35, 42}};

void draw_stone4()
{
    for (uint8_t i = 1; i < 13; i++)
    {
        line((int8_t)stone4[i][1], (int8_t)stone4[i][0]);
    }
}

const int16_t *get_stone_coord(uint8_t i)
{
    switch (i)
    {
    case 0:
        return stone1[0];
        break;
    case 1:
        return stone2[0];
        break;
    case 2:
        return stone3[0];
        break;
    case 3:
        return stone4[0];
        break;
    default:
        return stone1[0];
        break;
    }
}

void draw_stone(uint8_t i)
{
    switch (i)
    {
    case 0:
        draw_stone1();
        break;
    case 1:
        draw_stone2();
        break;
    case 2:
        draw_stone3();
        break;
    case 3:
        draw_stone4();
        break;
    default:
        draw_stone1();
        break;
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
    // introduce several types of asteroids and I think we would go this way

    const int16_t points_count = 4;

    int16_t points[4][4] = {
        {-50, -50, 20, 0},
        {50, -50, 240, 1},
        {-50, 50, 190, 2},
        {50, 50, 80, 3}};

    // First point is starting coordinates
    // and other are difference for line call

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

            uint8_t stone_id = (uint8_t)p[3];

            const int16_t *coords = get_stone_coord(stone_id);

            int16_t x = coords[0] + p[0];
            int16_t y = coords[1] + p[1];

            p[2] -= 1;

            if (p[2] < 0)
            {
                // give random coordinates
                p[2] = 255;
                p[3] = random() % 4;
                continue;
            }

            if (p[2] > 127)
            {
                continue;
            }

            uint8_t scale = 127 - (uint8_t)p[2];

            set_scale(0x7f);
            reset_beam();
            move((int8_t)y, (int8_t)x);
            set_scale(scale);

            draw_stone(stone_id);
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