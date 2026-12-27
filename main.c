/*

Plans for demos:

1. Rotating and squashing cube - done

2. Wave lines - done

3. Moving through tunnel - done

4. Moving through asteroid field - done

5. Saturn with dotted rings - done

6. Rotating 3D Rat model - done
*/

#pragma vx_copyright "2026"
#pragma vx_title "DEMO RAT"

#include <vectrex/bios.h>
#include "draw.h"
#include "point_transformation.h"
#include "audio.h"
#include "config.h"
#include "global.h"

/*
 * Synchronization and audio pipeline.
 */
void refresh()
{
    if (!wp_frame()) /* fill the BIOS music work buffer */
        wp_init();
    wait_retrace();
    vx_do_sound();
}

/**
 * A demo showing a 3D cube squashing and poping up, while
 * doing rotation.
 *
 * In that demo I was playing around with 3D transformation, which
 * are quite demanding for the hardware.
 */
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

#include "tunnel_demo_misc.h"

/**
 * A demo simulating moving through warp
 * tunnel.
 */
void tunnel_demo()
{
    int16_t transformed_hexagon[6][3];

    uint16_t start = VEC_LOOP_COUNT;

    uint8_t angle = 0;
    uint16_t scale[3] = {60, 140, 220};
    int8_t x;
    int8_t y;

    uint8_t pattern = 0x80;

    while (1)
    {
        refresh();
        intensity(0x7f);
        set_scale(0x7f);

        // draw tunnel outline
        for (uint8_t i = 0; i < 6; i++)
        {
            reset_beam();
            x = tunnel_outlines[i][0][0];
            y = tunnel_outlines[i][0][1];
            move(y, x);
            x = tunnel_outlines[i][1][0];
            y = tunnel_outlines[i][1][1];
            line_pat(x, y, pattern);
        }

        for (uint8_t i = 0; i < 3; i++)
        {
            set_scale((uint8_t)scale[i]);
            draw_figure_2d(hexagon, hexagon_path);

            scale[i] += 8;

            if (scale[i] >= 254)
            {
                scale[i] = 40;
            }
        }

        pattern = pattern >> 2;

        if (pattern == 0)
        {
            pattern = 0x80;
        }

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(60))
        {
            return;
        }
    }
}

#include "asteroids_demo_misc.h"

/**
 * Demo simulating moving through filed of asteroids.
 */
void asteroids_demo()
{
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
                // select random asteroid type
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

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(60))
        {
            return;
        }
    }
}

#include "wave_demo_misc.h"

/**
 * A demo showing a points moving in
 * sinusoidal pattern.
 */
void wave_demo()
{
    uint16_t start = VEC_LOOP_COUNT;

    uint8_t ang = 0;

    int8_t side;
    int8_t half;
    int8_t dy;
    int8_t y_values[13];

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

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(60))
        {
            return;
        }
    }
}

#include "saturn_demo_misc.h"

/**
 * Demo showing Saturn with rings, with a little suprise.
 */
void saturn_demo()
{
    uint8_t pattern = 0x80;

    int8_t scale_offset = 0;
    int16_t scale = 0;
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

        // draw rings

        reset_beam();
        set_scale(0x48);
        move(scaled_rings[scale][0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = scaled_rings[scale][i];
            line_pat(x, y, pattern);
        }

        reset_beam();
        set_scale(0x56);
        move(scaled_rings[scale][0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = scaled_rings[scale][i];
            line_pat(x, y, pattern);
        }

        reset_beam();
        set_scale(0x64);
        move(scaled_rings[scale][0], (int8_t)ring[0][0]);
        for (uint8_t i = 1; i < 37; i++)
        {
            const int8_t x = (int8_t)ring[i][0];
            const int8_t y = scaled_rings[scale][i];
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
            if (frames == 100)
            {
                step = 1;
                frames = 0;
                scale_offset = 0;
            }
            break;

        case 1:

            scale++;

            if (scale == 16)
            {
                step = 2;
                frames = 0;
                scale_offset = -0x28;
            }
            else if (scale == 10)
            {
                hide_planet = 1;
            }
            else if (scale < 10)
            {
                scale_offset -= 4;
            }
            break;
        case 2:

            frames++;

            if (frames == 50)
            {
                frames = 0;
                step = 3;
                hide_planet = 0;
                hide_eye = 0;
            }

            break;

        case 3:

            scale--;
            scale_offset += 2;

            if (scale == 0)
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
                scale = 0;
            }

            break;

        case 5:
            scale++;
            scale_offset -= 4;

            if (scale == 16)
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

#include "rat_anim.h"

typedef const char Point2D[2];

/**
 * Demo showing rat spinning horizontally.
 */
void spinning_rat_demo()
{
    uint16_t start = VEC_LOOP_COUNT;

    uint8_t frame = 0;

    while (1)
    {
        refresh();
        intensity(0x7f);
        set_scale(0x7f);
        reset_beam();

        const int8_t *points = anim_get_points(frame);
        const uint8_t *path = anim_get_path(frame);

        draw_figure_2d((const Point2D *)points, path);

        frame++;

        if (frame >= 127)
        {
            frame = 0;
        }

        if (VEC_LOOP_COUNT - start > SECONDS_TO_TICKS(30))
        {
            return;
        }
    }
}

int main()
{
    while (1)
    {
        cude_demo();

        spinning_rat_demo();

        tunnel_demo();

        spinning_rat_demo();

        wave_demo();

        asteroids_demo();

        saturn_demo();

        spinning_rat_demo();
    }

    return 0;
}