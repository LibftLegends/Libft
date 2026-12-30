#pragma once

#include "../../Modules/Graphics/Animation/animation.hpp"

// Nine 32 x 22 cells, six strides followed by takeoff, flight and landing.
constexpr ft_animation_frame STRIDE[] = {
    {{0, 0, 32, 22}, 2U}, {{32, 0, 32, 22}, 2U}, {{64, 0, 32, 22}, 2U},
    {{96, 0, 32, 22}, 2U}, {{128, 0, 32, 22}, 2U}, {{160, 0, 32, 22}, 2U}
};
constexpr ft_animation_frame LEAP[] = {
    {{192, 0, 32, 22}, 7U}, {{224, 0, 32, 22}, 10U}, {{256, 0, 32, 22}, 7U}
};
constexpr ft_animation_clip RUN = {1U, STRIDE, 6U, FT_TRUE};
constexpr ft_animation_clip JUMP = {2U, LEAP, 3U, FT_FALSE};

static constexpr uint32_t COAT[] = {
    0U, 0xFF251A35U, 0xFF9D3940U, 0xFFF56726U, 0xFFFFB23EU, 0xFFFFF1C7U,
    0xFF13849AU, 0xFF50F8E2U
};

static constexpr const char *FOX[] = {
    "                   11     1",
    "                   141   141",
    "                   134111341",
    "                   133444331",
    " 11                1233333331",
    " 1511               133313431",
    " 155511             13331355511",
    "  15553111          12235555511",
    "  154333331  1661111677555551",
    "   143333331   1777766677711",
    "    143333331114444416661",
    "     12333333333333331551",
    "      1122333333333331551",
    "        1112333333323551",
    "           122322225551",
    "            1122111111"
};

static void make_atlas(uint32_t *pixels) noexcept
{
    constexpr int32_t BOB[] = {1, 0, 0, 1, 2, 1, 1, 0, 1};
    constexpr int32_t REAR[] = {-4, -5, -2, 1, 3, 0, -4, -3, 2};
    constexpr int32_t FRONT[] = {4, 2, -1, -3, -2, 2, 1, 4, 3};
    constexpr int32_t TOE[] = {18, 19, 21, 21, 20, 19, 18, 17, 21};
    int32_t pose = 0;

    while (pose < 9)
    {
        uint32_t *cell = pixels + pose * 32;
        int32_t leg = 0;

        while (leg < 4)
        {
            int32_t phase = pose;
            if (leg < 2 && pose < 6)
                phase = (pose + 2) % 6;
            int32_t root = 14;
            int32_t reach = REAR[phase];
            if (leg % 2)
            {
                root = 21;
                reach = FRONT[phase];
            }
            const int32_t top = 13 + BOB[pose];
            const int32_t end = TOE[phase];
            int32_t row = top;

            while (row <= end)
            {
                const int32_t offset = row * 288 + root + reach * (row - top) / (end - top);
                uint32_t color = COAT[1];
                if (leg >= 2 && row < end - 1)
                    color = COAT[3];
                cell[offset] = color;
                cell[offset + 1] = color;
                cell[offset + 2] = color;
                ++row;
            }
            ++leg;
        }
        int32_t row = 0;

        while (row < 16)
        {
            int32_t column = 0;

            while (FOX[row][column])
            {
                if (FOX[row][column] != ' ')
                {
                    int32_t lift = BOB[pose];
                    if (column < 10 && row < 8)
                        lift = BOB[(pose + 2) % 6];
                    cell[(row + lift) * 288 + column] = COAT[FOX[row][column] - '0'];
                }
                ++column;
            }
            ++row;
        }
        ++pose;
    }
    return ;
}
