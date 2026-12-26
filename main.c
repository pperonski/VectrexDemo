/*

Plans for demos:

1. Rotating and squashing cube - done

2. Wave lines - done

3. Moving through tunnel - started

4. Moving through asteroid field - done

5. Planet with orbiting moon

6. Saturn with dotted rings - started

7. Rotating 3D Rat model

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

    // It works but I need to think it through

    const int8_t sinsoidal_wave[255] = {
        0,
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        6,
        7,
        8,
        9,
        10,
        11,
        11,
        12,
        13,
        14,
        15,
        15,
        16,
        17,
        18,
        18,
        19,
        20,
        20,
        21,
        22,
        22,
        23,
        24,
        24,
        25,
        26,
        26,
        27,
        27,
        28,
        28,
        29,
        29,
        30,
        30,
        30,
        31,
        31,
        32,
        32,
        32,
        33,
        33,
        33,
        33,
        33,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        34,
        33,
        33,
        33,
        33,
        32,
        32,
        32,
        31,
        31,
        31,
        30,
        30,
        29,
        29,
        28,
        28,
        27,
        27,
        26,
        26,
        25,
        25,
        24,
        23,
        23,
        22,
        21,
        21,
        20,
        19,
        19,
        18,
        17,
        16,
        16,
        15,
        14,
        13,
        13,
        12,
        11,
        10,
        9,
        8,
        8,
        7,
        6,
        5,
        4,
        3,
        3,
        2,
        1,
        0,
        0,
        -1,
        -2,
        -3,
        -3,
        -4,
        -5,
        -6,
        -7,
        -8,
        -8,
        -9,
        -10,
        -11,
        -12,
        -13,
        -13,
        -14,
        -15,
        -16,
        -16,
        -17,
        -18,
        -19,
        -19,
        -20,
        -21,
        -21,
        -22,
        -23,
        -23,
        -24,
        -25,
        -25,
        -26,
        -26,
        -27,
        -27,
        -28,
        -28,
        -29,
        -29,
        -30,
        -30,
        -31,
        -31,
        -31,
        -32,
        -32,
        -32,
        -33,
        -33,
        -33,
        -33,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -34,
        -33,
        -33,
        -33,
        -33,
        -33,
        -32,
        -32,
        -32,
        -31,
        -31,
        -30,
        -30,
        -30,
        -29,
        -29,
        -28,
        -28,
        -27,
        -27,
        -26,
        -26,
        -25,
        -24,
        -24,
        -23,
        -22,
        -22,
        -21,
        -20,
        -20,
        -19,
        -18,
        -18,
        -17,
        -16,
        -15,
        -15,
        -14,
        -13,
        -12,
        -11,
        -11,
        -10,
        -9,
        -8,
        -7,
        -6,
        -6,
        -5,
        -4,
        -3,
        -2,
        -1,
        0};

    uint16_t start = VEC_LOOP_COUNT;

    uint8_t ang = 0;
    int8_t y_values[13];

    int8_t side;
    int8_t half;
    int8_t dy;

    while (1)
    {
        for (uint8_t i = 0; i < 13; i++)
        {
            y_values[i] = sinsoidal_wave[(uint8_t)(ang + i * 16)] - 50 - i * 2;
        }

        refresh();
        intensity(0x7f);
        set_scale(0x7f);
        reset_beam();

        side = 5;
        move(y_values[0], side * 10);

        for (uint8_t i = 1; i < 13; i++)
        {
            dy = y_values[i] - y_values[i - 1];
            half = side * (i + 11);

            // moves with zig zag pattern
            set_scale(0x7f);
            move(dy, side); // to this row's outer edge

            // allow to make wider lines
            set_scale(0xFE);
            line_pat(-half, 0, DOTTED_PATTERN);

            side = -side; // next row goes the other way
        }

        for (uint8_t i = 0; i < 13; i++)
        {
            y_values[i] = -sinsoidal_wave[(uint8_t)(ang + i * 16)] + 80 - i * 2;
        }

        set_scale(0x7f);
        reset_beam();

        side = 5;
        move(y_values[0], side * 10);

        for (uint8_t i = 1; i < 13; i++)
        {
            dy = y_values[i] - y_values[i - 1];
            half = side * (i + 11);

            // moves with zig zag pattern
            set_scale(0x7f);
            move(dy, side); // to this row's outer edge

            // allow to make wider lines
            set_scale(0xFE);
            line_pat(-half, 0, DOTTED_PATTERN);

            side = -side; // next row goes the other way
        }

        ang++;

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(600))
        {
            return;
        }
    }
}

void saturn_demo()
{
    /*
    I have an idea.
    Let it be a saturn for a few moments, but then its rings squish
    and it would act as an eye.

    We should make planet scale dependent on rings scales, to make
    animation better.
    */

    const int8_t saturn[][2] = {
        {0, 100},
        {-17, -1},
        {-16, -4},
        {-15, -7},
        {-14, -9},
        {-12, -12},
        {-9, -14},
        {-7, -15},
        {-4, -16},
        {-1, -17},
        {1, -17},
        {4, -16},
        {7, -15},
        {9, -14},
        {12, -12},
        {14, -9},
        {15, -7},
        {16, -4},
        {17, -1},
        {17, 1},
        {16, 4},
        {15, 7},
        {14, 9},
        {12, 12},
        {9, 14},
        {7, 15},
        {4, 16},
        {1, 17},
        {-1, 17},
        {-4, 16},
        {-7, 15},
        {-9, 14},
        {-12, 12},
        {-14, 9},
        {-15, 7},
        {-16, 4},
        {-17, 1}};

#define SATURN_SCALE 4

    const int16_t ring[][2] = {
        {0, 50 << SATURN_SCALE},
        {-17, 0},
        {-16, (2 << SATURN_SCALE) * -1},
        {-15, (3 << SATURN_SCALE) * -1},
        {-14, (4 << SATURN_SCALE) * -1},
        {-12, (6 << SATURN_SCALE) * -1},
        {-9, (7 << SATURN_SCALE) * -1},
        {-7, (7 << SATURN_SCALE) * -1},
        {-4, (8 << SATURN_SCALE) * -1},
        {-1, (8 << SATURN_SCALE) * -1},
        {1, (8 << SATURN_SCALE) * -1},
        {4, (8 << SATURN_SCALE) * -1},
        {7, (7 << SATURN_SCALE) * -1},
        {9, (7 << SATURN_SCALE) * -1},
        {12, (6 << SATURN_SCALE) * -1},
        {14, (4 << SATURN_SCALE) * -1},
        {15, (3 << SATURN_SCALE) * -1},
        {16, (2 << SATURN_SCALE) * -1},
        {17, 0},
        {17, 0},
        {16, 2 << SATURN_SCALE},
        {15, 3 << SATURN_SCALE},
        {14, 4 << SATURN_SCALE},
        {12, 6 << SATURN_SCALE},
        {9, 7 << SATURN_SCALE},
        {7, 7 << SATURN_SCALE},
        {4, 8 << SATURN_SCALE},
        {1, 8 << SATURN_SCALE},
        {-1, 8 << SATURN_SCALE},
        {-4, 8 << SATURN_SCALE},
        {-7, 7 << SATURN_SCALE},
        {-9, 7 << SATURN_SCALE},
        {-12, 6 << SATURN_SCALE},
        {-14, 4 << SATURN_SCALE},
        {-15, 3 << SATURN_SCALE},
        {-16, 2 << SATURN_SCALE},
        {-17, 0}};

    const int8_t eye[][2] = {
        {0, 95},
        {-50, -94},
        {49, -95},
        {50, 94},
        {-50, 95}};

    int8_t ring_y[37];

    uint8_t pattern = 0x80;
    uint8_t _pattern;

    int8_t scale_offset = 0;

    int8_t ring_y_offset = 0;

    int16_t scale = 1 << SATURN_SCALE;
    int8_t scale_dir = 1;

    uint16_t start = VEC_LOOP_COUNT;

    uint16_t frames = 0;
    uint8_t step = 0;

    int8_t hide_planet = 0;
    int8_t hide_eye = 1;

    int8_t pupil_x = 0;
    int8_t pupil_dir = -1;

    while (1)
    {
        refresh();
        intensity(0x7f);

        for (uint8_t i = 0; i < 37; i++)
        {
            int16_t val = ring[i][1];
            // get absolute value
            if (val < 0)
            {
                val = -val;
            }

            val = (val * scale) >> (SATURN_SCALE * 2);

            if (ring[i][1] < 0)
            {
                val = -val;
            }

            ring_y[i] = (int8_t)val;
        }

        // draw rings
        set_scale(0x40);
        reset_beam();
        move(ring_y[0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = ring_y[i];
            line_pat(x, y, pattern);
        }

        reset_beam();
        set_scale(0x48);
        move(ring_y[0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = ring_y[i];
            line_pat(x, y, pattern);
        }

        reset_beam();
        set_scale(0x56);
        move(ring_y[0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = ring_y[i];
            line_pat(x, y, pattern);
        }

        reset_beam();
        set_scale(0x64);
        move(ring_y[0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = ring_y[i];
            line_pat(x, y, pattern);
        }

        if (!hide_planet)
        {

            // draw a planet
            reset_beam();
            set_scale(0x28 + scale_offset);
            move(saturn[0][1], saturn[0][0]);
            for (uint8_t i = 1; i < 37; i++)
            {
                const int8_t x = saturn[i][0];
                const int8_t y = saturn[i][1];
                line(y, x);
            }
        }

        if (!hide_eye)
        {
            // draw an eye
            reset_beam();
            set_scale(0x28 + scale_offset);
            move(eye[0][1] + 5, eye[0][0]);
            for (uint8_t i = 1; i < 5; i++)
            {
                const int8_t x = eye[i][0];
                const int8_t y = eye[i][1];
                line(y, x);
            }
            move(-75, pupil_x);
            line(-50, 0);
        }

        pattern = pattern >> 1;

        if (pattern == 0)
        {
            pattern = 0x80;
        }

        frames++;

        switch (step)
        {
        case 0:
            if (frames == 200)
            {
                step = 1;
                frames = 0;
                scale_offset = 0;
            }
            break;

        case 1:

            scale--;
            scale_offset -= 4;

            if (scale == 0)
            {
                step = 2;
                frames = 0;
                scale_offset = -0x28;
            }
            else if (scale < 6)
            {
                hide_planet = 1;
            }
            break;
        case 2:

            frames++;

            if (frames == 100)
            {
                frames = 0;
                step = 3;
                hide_planet = 0;
                hide_eye = 0;
            }

            break;

        case 3:

            scale++;
            scale_offset += 2;

            if (scale_offset >= 0)
            {
                scale_offset = 0;
            }

            if (scale == (1 << SATURN_SCALE))
            {
                step = 4;
                scale_offset = 0;
                frames = 0;
                pupil_dir = -1;
                pupil_x = 0;
            }

            break;

        case 4:

            pupil_x += pupil_dir;

            if (pupil_x == -10)
            {
                pupil_dir = 1;
            }
            else if (pupil_x == 10)
            {
                pupil_dir = -1;
            }

            if (frames == 100)
            {
                step = 5;
                frames = 0;
            }

            break;

        case 5:
            scale--;
            scale_offset -= 4;

            if (scale == 0)
            {
                step = 2;
                frames = 0;
                scale_offset = -0x28;
                return;
            }
            else if (scale < 6)
            {
                hide_planet = 1;
                hide_eye = 1;
            }

            break;

        default:
            break;
        }

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(600))
        {
            return;
        }
    }
}

int main()
{
    saturn_demo();
    wave_demo();
    asteroids_demo();
    wp_init();
    tunnel_demo();
    cude_demo();
    return 0;
}