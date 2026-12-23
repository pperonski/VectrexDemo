#include <vectrex/bios.h>

#include "draw.h"
#include "audio.h"
#include "config.h"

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

void draw_lines(int16_t points[][2], const uint16_t num_points)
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

void draw_figure_2d(int16_t points[][2], const uint8_t *path)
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