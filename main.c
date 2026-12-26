/*

Plans for demos:

1. Rotating and squashing cube - done

2. Wave lines - started

3. Moving through tunnel - started

4. Moving through asteroid field - done

5. Planet with orbiting moon

6. Something else?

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

#include "asteroids_demo_misc.h"

void asteroids_demo()
{
    // It works quite well
    // but it would be nice to avoid overlapps between
    // objects as much as possible.
    // maybe use smaller objects/smaller max scale to make
    // asteroids not too big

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

void wave_demo()
{
    // In this demo we would tunnel like structures that would wave
    // in sinusoidal patern

    // For x value we can simply, use differences between coordinates
    // avoiding need for calculating differences
    // For y value it would be more complicated since it is
    // a sinusoid
    // we could try to precalculate y values before drawing them on
    // screen

    const int8_t sinsoidal_wave[255] = {
        0,
        1,
        2,
        3,
        4,
        6,
        7,
        8,
        9,
        10,
        12,
        13,
        14,
        15,
        16,
        18,
        19,
        20,
        21,
        22,
        23,
        24,
        25,
        26,
        27,
        28,
        29,
        30,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        37,
        38,
        39,
        40,
        40,
        41,
        42,
        42,
        43,
        44,
        44,
        45,
        45,
        46,
        46,
        47,
        47,
        47,
        48,
        48,
        48,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        49,
        48,
        48,
        48,
        48,
        47,
        47,
        46,
        46,
        46,
        45,
        45,
        44,
        43,
        43,
        42,
        42,
        41,
        40,
        39,
        39,
        38,
        37,
        36,
        35,
        35,
        34,
        33,
        32,
        31,
        30,
        29,
        28,
        27,
        26,
        25,
        24,
        23,
        22,
        20,
        19,
        18,
        17,
        16,
        15,
        13,
        12,
        11,
        10,
        9,
        7,
        6,
        5,
        4,
        3,
        1,
        0,
        0,
        -1,
        -3,
        -4,
        -5,
        -6,
        -7,
        -9,
        -10,
        -11,
        -12,
        -13,
        -15,
        -16,
        -17,
        -18,
        -19,
        -20,
        -22,
        -23,
        -24,
        -25,
        -26,
        -27,
        -28,
        -29,
        -30,
        -31,
        -32,
        -33,
        -34,
        -35,
        -35,
        -36,
        -37,
        -38,
        -39,
        -39,
        -40,
        -41,
        -42,
        -42,
        -43,
        -43,
        -44,
        -45,
        -45,
        -46,
        -46,
        -46,
        -47,
        -47,
        -48,
        -48,
        -48,
        -48,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -49,
        -48,
        -48,
        -48,
        -47,
        -47,
        -47,
        -46,
        -46,
        -45,
        -45,
        -44,
        -44,
        -43,
        -42,
        -42,
        -41,
        -40,
        -40,
        -39,
        -38,
        -37,
        -37,
        -36,
        -35,
        -34,
        -33,
        -32,
        -31,
        -30,
        -29,
        -28,
        -27,
        -26,
        -25,
        -24,
        -23,
        -22,
        -21,
        -20,
        -19,
        -18,
        -16,
        -15,
        -14,
        -13,
        -12,
        -10,
        -9,
        -8,
        -7,
        -6,
        -4,
        -3,
        -2,
        -1};

    const int8_t x_tab_3[25] = {
        0 + 8,
        3 + 8,
        6 + 8,
        9 + 8,
        12 + 8,
        15 + 8,
        18 + 8,
        21 + 8,
        24 + 8,
        27 + 8,
        30 + 8,
        33 + 8,
        36 + 8,
        39 + 8,
        42 + 8,
        45 + 8,
        48 + 8,
        51 + 8,
        54 + 8,
        57 + 8,
        60 + 8,
        63 + 8,
        66 + 8,
        69 + 8,
        72 + 8};

    const int8_t x_tab_5[25] = {
        0 + 10,
        5 + 10,
        10 + 10,
        15 + 10,
        20 + 10,
        25 + 10,
        30 + 10,
        35 + 10,
        40 + 10,
        45 + 10,
        50 + 10,
        55 + 10,
        60 + 10,
        65 + 10,
        70 + 10,
        75 + 10,
        80 + 10,
        85 + 10,
        90 + 10,
        95 + 10,
        100 + 10,
        105 + 10,
        110 + 10,
        115 + 10,
        120 + 10};

    const int8_t x_tab_4[25] = {
        0 + 6,
        4 + 6,
        8 + 6,
        12 + 6,
        16 + 6,
        20 + 6,
        24 + 6,
        28 + 6,
        32 + 6,
        36 + 6,
        40 + 6,
        44 + 6,
        48 + 6,
        52 + 6,
        56 + 6,
        60 + 6,
        64 + 6,
        68 + 6,
        72 + 6,
        76 + 6,
        80 + 6,
        84 + 6,
        88 + 6,
        92 + 6,
        96 + 6};

    const int8_t x_tab_2[25] = {
        0 + 4,
        2 + 4,
        4 + 4,
        6 + 4,
        8 + 4,
        10 + 4,
        12 + 4,
        14 + 4,
        16 + 4,
        18 + 4,
        20 + 4,
        22 + 4,
        24 + 4,
        26 + 4,
        28 + 4,
        30 + 4,
        32 + 4,
        34 + 4,
        36 + 4,
        38 + 4,
        40 + 4,
        42 + 4,
        44 + 4,
        46 + 4,
        48 + 4};

    const int8_t x_tab_5_2[25] = {
        0 + 2,
        1 + 2,
        2 + 2,
        3 + 2,
        5 + 2,
        6 + 2,
        7 + 2,
        8 + 2,
        10 + 2,
        11 + 2,
        12 + 2,
        13 + 2,
        15 + 2,
        16 + 2,
        17 + 2,
        18 + 2,
        20 + 2,
        21 + 2,
        22 + 2,
        23 + 2,
        25 + 2,
        26 + 2,
        27 + 2,
        28 + 2,
        30 + 2};

    uint16_t start = VEC_LOOP_COUNT;

    uint8_t ang = 0;

    int8_t last_y = 0;
    int8_t last_x = 0;

    int8_t y_values[25];

    while (1)
    {
        for (uint8_t i = 0; i < 25; i++)
        {
            y_values[i] = sinsoidal_wave[ang + i * 2] - 50 - i * 2;
        }

        refresh();
        intensity(0x7f);
        set_scale(0x7f);

        last_y = 0;
        last_x = 0;

        reset_beam();

        for (uint8_t i = 0; i < 25; i++)
        {
            int8_t y = y_values[i];

            int8_t x = x_tab_2[i];

            move(y - last_y, x - last_x - 1);
            line(0, 1);

            last_y = y;
            last_x = x;
        }

        last_y = 0;
        last_x = 0;

        reset_beam();

        for (uint8_t i = 0; i < 25; i++)
        {
            int8_t y = y_values[i];

            int8_t x = x_tab_3[i];

            move(y - last_y, x - last_x - 1);
            line(0, 1);

            last_y = y;
            last_x = x;
        }

        last_y = 0;
        last_x = 0;

        reset_beam();

        for (uint8_t i = 0; i < 25; i++)
        {
            int8_t y = y_values[i];

            move(y - last_y, -1);
            line(0, 1);

            last_y = y;
        }

        last_y = 0;
        last_x = 0;

        reset_beam();

        for (uint8_t i = 0; i < 25; i++)
        {
            int8_t y = y_values[i];

            int8_t x = x_tab_4[i];

            move(y - last_y, x - last_x - 1);
            line(0, 1);

            last_y = y;
            last_x = x;
        }

        last_y = 0;
        last_x = 0;

        reset_beam();

        for (uint8_t i = 0; i < 25; i++)
        {
            int8_t y = y_values[i];

            int8_t x = x_tab_5[i];

            move(y - last_y, x - last_x - 1);
            line(0, 1);

            last_y = y;
            last_x = x;
        }

        ang++;

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(600))
        {
            return;
        }
    }
}

int main()
{
    wave_demo();
    asteroids_demo();
    wp_init();
    tunnel_demo();
    cude_demo();
    return 0;
}