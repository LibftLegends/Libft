#include "../../Modules/Graphics/Renderer/renderer.hpp"
#include <cstdio>

static int32_t check_grid(ft_renderer &renderer, int32_t width, int32_t height)
{
    const ft_render_surface surface = {{7, 5}, {width, height}, {width, height}};
    ft_render_frame frame = {};

    if (renderer.resize(surface) != FT_ERR_SUCCESS || renderer.begin(0U, 99U) != FT_ERR_SUCCESS)
        return (1);
    int32_t tile = 0;

    while (tile < 35)
    {
        if (renderer.fill({tile % 7, tile / 7, 1, 1}, static_cast<uint32_t>(tile + 1))
            != FT_ERR_SUCCESS)
            return (2);
        ++tile;
    }
    if (renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS)
        return (3);
    int32_t columns = width;
    int32_t rows = height;

    if (width * 5 > height * 7)
        columns = height * 7 / 5;
    else
        rows = width * 5 / 7;
    if (rows < 1)
        rows = 1;
    int32_t index = 0;

    while (index < width * height)
    {
        const ft_render_point pixel = {index % width, index / width};
        const int32_t column = pixel.x - (width - columns) / 2;
        const int32_t row = pixel.y - (height - rows) / 2;
        ft_render_point canvas = {-1, -1};
        const int32_t status = renderer.window_to_canvas(pixel, canvas);

        if (column < 0 || column >= columns || row < 0 || row >= rows)
        {
            if (frame.pixels[index] != 99U || status != FT_ERR_OUT_OF_RANGE)
                return (4);
        }
        else
        {
            // Search for the containing tile by testing its rational upper edge.
            int32_t horizontal = 0;
            int32_t vertical = 0;

            while ((horizontal + 1) * columns <= column * 7)
                ++horizontal;
            while ((vertical + 1) * rows <= row * 5)
                ++vertical;
            if (status != FT_ERR_SUCCESS || canvas.x != horizontal || canvas.y != vertical
                || frame.pixels[index] != static_cast<uint32_t>(1 + vertical * 7 + horizontal))
                return (5);
        }
        ++index;
    }
    return (0);
}

int main()
{
    ft_renderer renderer;
    int32_t width = 1;

    if (renderer.initialize({{7, 5}, {}, {}}) != FT_ERR_SUCCESS)
        return (1);
    while (width <= 64)
    {
        int32_t height = 1;

        while (height <= 64)
        {
            const int32_t result = check_grid(renderer, width, height);

            if (result != 0)
            {
                std::fprintf(stderr, "Grid %dx%d failed check %d\n", width, height, result);
                return (result);
            }
            ++height;
        }
        ++width;
    }
    return (0);
}
