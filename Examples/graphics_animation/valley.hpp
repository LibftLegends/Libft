#pragma once

#include <cstdint>
#include <cstdlib>

constexpr int32_t WIDTH = 320;
constexpr int32_t HEIGHT = 180;
using landscape = uint32_t[HEIGHT * WIDTH];

static void box(landscape &pixels, int32_t left, int32_t top, int32_t width,
    int32_t height, uint32_t color) noexcept
{
    int32_t row = top;

    while (row < top + height && row < HEIGHT)
    {
        int32_t column = left;
        while (column < left + width && column < WIDTH)
        {
            if (column >= 0 && row >= 0)
                pixels[row * WIDTH + column] = color;
            ++column;
        }
        ++row;
    }
    return ;
}

static void pine(landscape &pixels, int32_t center, int32_t base, int32_t height,
    uint32_t color) noexcept
{
    box(pixels, center - 1, base - height, 3, height, color);
    int32_t row = 0;

    while (row < height - 4)
    {
        const int32_t radius = row / 7 + row % 11 / 2;
        box(pixels, center - radius, base - height + row, 2 * radius + 1, 1, color);
        ++row;
    }
    return ;
}

static void backdrop(landscape &pixels) noexcept
{
    constexpr uint32_t SKY[] = {0xFF221D49U, 0xFF312759U, 0xFF462F6BU,
        0xFF653675U, 0xFF903F79U, 0xFFC44F78U, 0xFFF07172U, 0xFFFFA06EU,
        0xFFFFCF85U};
    int32_t row = 0;

    while (row < 144)
    {
        box(pixels, 0, row, WIDTH, 1, SKY[row / 16]);
        ++row;
    }
    int32_t star = 0;
    while (star < 60)
    {
        const int32_t left = (star * 137 + 5) % WIDTH;
        const int32_t top = (star * star * 13 + 19 * star + 3) % 69;

        box(pixels, left, top, 1, 1, 0xFFFFD6B2U);
        if (star % 9 == 0)
        {
            box(pixels, left - 1, top, 3, 1, 0xFFFFECE0U);
            box(pixels, left, top - 2, 1, 5, 0xFFFFECE0U);
        }
        ++star;
    }
    row = -33;
    while (row <= 33)
    {
        int32_t radius = 33;
        while (radius * radius + row * row > 33 * 33)
            --radius;
        box(pixels, 221 - radius, 76 + row, radius * 2 + 1, 1, 0xFFFFDF97U);
        ++row;
    }
    box(pixels, 169, 79, 45, 2, 0xFFFF9C80U);
    box(pixels, 229, 87, 67, 2, 0xFFFFAB7EU);
    box(pixels, 240, 84, 34, 3, 0xFFFFAB7EU);
    int32_t column = 0;
    while (column < WIDTH)
    {
        const int32_t ridge = std::abs(column % 116 - 58);
        const int32_t slope = std::abs((column + 35) % 164 - 82);
        const int32_t top = 67 + ridge * 3 / 4 + column % 7 / 3;
        box(pixels, column, top, 1, 146 - top, 0xFF884074U);
        if (ridge < 15)
            box(pixels, column, top, 1, 1 + (15 - ridge) % 6, 0xFFF3938DU);
        const int32_t hill_top = 89 + slope / 2;
        box(pixels, column, hill_top, 1, 150 - hill_top, 0xFF503264U);
        ++column;
    }
    return ;
}

static void foreground(landscape &pixels, int32_t tick) noexcept
{
    int32_t tree = -1;
    while (tree < 13)
    {
        const int32_t center = tree * 40 - tick;
        pine(pixels, center, 150, 43 + ((tree + 3) % 3) * 17, 0xFF302653U);
        pine(pixels, center + 16, 150, 28 + ((tree + 4) % 3) * 8, 0xFF302653U);
        ++tree;
    }
    tree = -1;
    while (tree < 10)
    {
        const int32_t center = tree * 80 - tick * 2;
        pine(pixels, center, 152, 49 + ((tree + 5) % 3) * 19, 0xFF171D3EU);
        pine(pixels, center + 27, 154, 38, 0xFF171D3EU);
        ++tree;
    }
    box(pixels, 0, 150, WIDTH, 30, 0xFF17142DU);
    box(pixels, 0, 150, WIDTH, 3, 0xFFFFAB67U);
    box(pixels, 0, 153, WIDTH, 4, 0xFFAE5068U);
    int32_t tile = -1;

    while (tile < 35)
    {
        const int32_t left = tile * 24 - tick * 4;
        box(pixels, left, 157, 22, 7, 0xFF4D2B51U);
        box(pixels, left + 9, 165, 22, 6, 0xFF302340U);
        box(pixels, left + 2, 147, 2, 3, 0xFFE97464U);
        box(pixels, left + 4, 145, 1, 5, 0xFFFFAB67U);
        ++tile;
    }
    // A fallen log passes under the midpoint of the jump.
    int32_t log_left = 299 - tick * 4;
    if (log_left < -32)
        log_left += 480;
    box(pixels, log_left, 132, 32, 18, 0xFF29182EU);
    box(pixels, log_left + 2, 134, 28, 12, 0xFF904157U);
    box(pixels, log_left + 2, 132, 28, 4, 0xFFFFB15DU);
    box(pixels, log_left + 6, 139, 16, 2, 0xFF5C2C47U);
    box(pixels, log_left + 24, 136, 3, 12, 0xFF482039U);
    return ;
}
