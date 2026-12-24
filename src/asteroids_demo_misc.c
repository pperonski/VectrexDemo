#include "asteroids_demo_misc.h"

#include <vectrex/bios.h>

static const int16_t stone1[][2] = {
    {6, 51},
    {23, -34},
    {31, 5},
    {33, 20},
    {-15, 26},
    {-20, -10},
    {-32, 14},
    {-20, -21}};

static const int16_t stone2[][2] = {
    {33, 0},
    {-4, 24},
    {-21, 14},
    {-23, -12},
    {-29, -9},
    {4, -29},
    {21, -14},
    {21, -21},
    {30, 47}};

static const int16_t stone3[][2] = {
    {36, 0},
    {-6, 22},
    {-18, 22},
    {-33, -6},
    {-11, -25},
    {-7, -26},
    {15, -25},
    {29, -9},
    {33, 47}};

static const int16_t stone4[][2] = {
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

static void draw_stone1()
{
    for (uint8_t i = 1; i < 8; i++)
    {
        line((int8_t)stone1[i][1], (int8_t)stone1[i][0]);
    }
}

static void draw_stone2()
{
    for (uint8_t i = 1; i < 9; i++)
    {
        line((int8_t)stone2[i][1], (int8_t)stone2[i][0]);
    }
}

static void draw_stone3()
{
    for (uint8_t i = 1; i < 9; i++)
    {
        line((int8_t)stone3[i][1], (int8_t)stone3[i][0]);
    }
}

static void draw_stone4()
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