#pragma once

#include <vectrex/stdlib.h>

const int8_t hexagon[][2] = {
    {50, 0},
    {25, 43},
    {-25, 43},
    {-50, 0},
    {-25, -43},
    {25, -43}};

const int8_t tunnel_outlines[][2][2] = {
    {{16, 0}, {84, 0}},
    {{8, 13}, {42, 73}},
    {{-7, 13}, {-42, 73}},
    {{-16, 0}, {-84, 0}},
    {{-8, -13}, {-42, -73}},
    {{8, -13}, {42, -73}}};

const uint8_t hexagon_path[] = {
    PATH_MOVE | 0, 1, 2, 3, 4, 5, 0, PATH_END};