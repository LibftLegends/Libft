#include "../../Modules/Graphics/Render2D/render2d.hpp"
#include <cstdio>

static constexpr uint32_t ATLAS[] = {
    0U, 0U, 0U, 0U, 0U,
    0U, 0xFF000001U, 0xFF000002U, 0xFF000003U, 0U,
    0U, 0xFF000004U, 0xFF000005U, 0xFF000006U
};

static uint32_t expected_color(ft_render_point cell, ft_render_rect destination)
{
    const int32_t horizontal = cell.x - destination.x;
    const int32_t vertical = cell.y - destination.y;

    if (horizontal < 0 || vertical < 0 || horizontal >= destination.width
        || vertical >= destination.height)
        return (7U);
    uint32_t color = 0xFF000001U;

    if (horizontal * 3 >= destination.width)
        ++color;
    if (horizontal * 3 >= 2 * destination.width)
        ++color;
    if (vertical * 2 >= destination.height)
        color += 3U;
    return (color);
}

static int32_t check_draw(ft_renderer &renderer, ft_render_size size,
    ft_render_rect destination)
{
    const ft_sprite_view atlas = {ATLAS, 14U, {4, 3}, 5U};
    ft_render_frame frame = {};

    if (renderer.begin(7U, 8U) != FT_ERR_SUCCESS
        || render2d_sprite(renderer, atlas, {1, 1, 3, 2}, destination) != FT_ERR_SUCCESS
        || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    int32_t index = 0;

    while (index < size.width * size.height)
    {
        ft_render_point cell = {};
        const ft_render_point pixel = {index % size.width, index / size.width};
        const int32_t status = renderer.window_to_canvas(pixel, cell);
        uint32_t expected = 8U;

        if (status == FT_ERR_SUCCESS)
            expected = expected_color(cell, destination);
        else if (status != FT_ERR_OUT_OF_RANGE)
            return (1);
        if (frame.pixels[index] != expected)
        {
            std::fprintf(stderr, "%dx%d at (%d,%d) expected %08x, got %08x\n",
                size.width, size.height, pixel.x, pixel.y, expected, frame.pixels[index]);
            return (1);
        }
        ++index;
    }
    return (0);
}

int main()
{
    ft_renderer renderer;
    const ft_render_rect destinations[] = {{0, 0, 7, 5}, {-2, -1, 8, 4},
        {2, 2, 6, 4}, {1, 1, 2, 1}, {6, 4, 1, 1}};
    int32_t width = 1;

    if (renderer.initialize({{7, 5}, {}, {}}) != FT_ERR_SUCCESS)
        return (1);
    while (width <= 64)
    {
        int32_t height = 1;

        while (height <= 64)
        {
            const ft_render_size size = {width, height};

            if (renderer.resize({{7, 5}, size, size}) != FT_ERR_SUCCESS)
                return (1);
            ft_size_t index = 0U;

            while (index < sizeof(destinations) / sizeof(destinations[0]))
            {
                if (check_draw(renderer, size, destinations[index]) != 0)
                    return (1);
                ++index;
            }
            ++height;
        }
        ++width;
    }
    return (0);
}
