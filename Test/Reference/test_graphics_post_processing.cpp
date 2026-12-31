#include "../../Modules/Graphics/PostProcessing/post_processing.hpp"
#include <cstdio>

int main()
{
    uint32_t pixels[257] = {};
    const ft_color_matrix matrix = {{{0.25, 0.5, 0.25, 0}, {0, 0, -1, 255}, {1, 0, 0, 0}}};
    uint32_t row = 0U;
    while (row < 256U)
    {
        uint32_t column = 0U;
        while (column < 256U)
        {
            pixels[column] = (row << 24U) | (column << 16U) | (row << 8U) | (column ^ row);
            ++column;
        }
        pixels[256] = 0x12345678U;
        if (post_process_color(pixels, 257U, {256, 1}, 257U, matrix) != FT_ERR_SUCCESS
            || pixels[256] != 0x12345678U)
            return (1);
        column = 0U;
        while (column < 256U)
        {
            const uint32_t blue = column ^ row;
            const uint32_t gray = (column + 2U * row + blue + 2U) / 4U;
            const uint32_t expected = (row << 24U) | (gray << 16U) | ((255U - blue) << 8U) | column;
            if (pixels[column] != expected)
                return (1);
            ++column;
        }
        ++row;
    }
    std::printf("65536 post-processed colors verified\n");
    return (0);
}
