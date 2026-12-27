#include <vectrex/bios.h>

#include "draw.h"
#include "audio.h"
#include "config.h"

void lines_pat(int8_t *list, uint8_t nr_lines, uint8_t pattern)
{
    asm
    {
        jsr   $F1AA       ; DP_to_D0: BIOS drawing needs DP = $D0
        lda   :pattern
        sta   $C829       ; Vec_Pattern: the on/off bits
        lda   :nr_lines
        deca              ; BIOS wants the count minus 1
        ldx   :list       ; pairs of y, x (relative)
        jsr   $F434       ; Draw_Pat_VL_a
    }
}

void line_pat(int8_t x, int8_t y, uint8_t pattern)
{
    asm
    {
        lda   :y
        sta   $D001       ; Y speed into the DAC
        clr   $D000       ; connect the DAC to the Y sample-and-hold

        lda   :pattern    ; also gives Y time to settle
        ldb   :x

        inc   $D000       ; disconnect: Y is now held
        stb   $D001       ; the DAC now holds the X speed

        ldb   #$40        ; timer 1 "finished" flag
        sta   $D00A       ; first pattern byte to the shift register
        clr   $D005       ; start timer 1: the beam starts moving

pl_loop:
        lda   :pattern
        sta   $D00A       ; send the 8 bits again
        bitb  $D00D       ; has the timer finished?
        beq   pl_loop

        clr   $D00A       ; beam off
    }
}

void line_ex(int8_t x, int8_t y)
{
    line(y, x);
}

void draw2d(int16_t points[][2], const uint16_t num_points, uint8_t scale)
{
    reset_beam();
    move((int8_t)points[0][1], (int8_t)points[0][0]); // Move to the starting position
    set_scale(scale);
    for (uint16_t i = 1; i < num_points; i++)
    {
        // Draw a line from the current point to the next point
        line_ex((int8_t)(points[i][0] - points[i - 1][0]), (int8_t)(points[i][1] - points[i - 1][1]));
    }
    line_ex((int8_t)(points[0][0] - points[num_points - 1][0]), (int8_t)(points[0][1] - points[num_points - 1][1]));
}

void draw_lines(const int16_t points[][2], const uint16_t num_points)
{
    reset_beam();
    move((int8_t)points[0][1], (int8_t)points[0][0]); // Move to the starting position
    for (uint16_t i = 1; i < num_points; i++)
    {
        // Draw a line from the current point to the next point
        line_ex((int8_t)(points[i][0] - points[i - 1][0]), (int8_t)(points[i][1] - points[i - 1][1]));
    }
}

void draw_figure(int16_t points[][3], const uint8_t *path)
{
    reset_beam();
    int16_t cur_x = 0, cur_y = 0;
    uint8_t v;

    while ((v = *path++) != PATH_END)
    {
        // Remove move flag with 0x7F
        const int16_t *p = points[v & 0x7F];
        const int8_t dx = (int8_t)(p[0] - cur_x);
        const int8_t dy = (int8_t)(p[1] - cur_y);

        if (v & PATH_MOVE)
            move(dy, dx);
        else
            line_ex(dx, dy);

        cur_x = p[0];
        cur_y = p[1];
    }
}

void draw_figure_2d(const int8_t points[][2], const uint8_t *path)
{
    reset_beam();
    int8_t cur_x = 0, cur_y = 0;
    uint8_t v;

    while ((v = *path++) != PATH_END)
    {
        // Remove move flag with 0x7F
        const int8_t *p = points[v & 0x7F];
        const int8_t dx = (int8_t)(p[0] - cur_x);
        const int8_t dy = (int8_t)(p[1] - cur_y);

        if (v & PATH_MOVE)
            move(dy, dx);
        else
            line_ex(dx, dy);

        cur_x = p[0];
        cur_y = p[1];
    }
}