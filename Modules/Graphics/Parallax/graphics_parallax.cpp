#include "parallax.hpp"
#include <cmath>

static int32_t phase(int32_t position, int32_t origin, double factor, int32_t size) noexcept
{
    const double scroll = std::floor(position * factor) - origin;
    int32_t value = static_cast<int32_t>(std::fmod(scroll, size));
    if (value < 0)
        value += size;
    return (value);
}

int32_t parallax_build(ft_render_rect camera, const ft_parallax_layer *layers,
    ft_size_t count, ft_sprite_instance *sprites, ft_size_t capacity, ft_size_t &written) noexcept
{
    if ((!layers && count) || camera.width <= 0 || camera.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(*layers) || capacity > PTRDIFF_MAX / sizeof(*sprites))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t total = 0U;
    uint32_t pass = 0U;
    while (pass < 2U)
    {
        ft_size_t index = 0U;
        total = 0U;
        while (index < count)
        {
            const ft_parallax_layer &layer = layers[index++];
            const ft_render_rect tile = layer.source;
            if (tile.x < 0 || tile.y < 0 || tile.width <= 0 || tile.height <= 0
                || !std::isfinite(layer.factor_x) || !std::isfinite(layer.factor_y)
                || std::abs(layer.factor_x) > 65536.0 || std::abs(layer.factor_y) > 65536.0)
                return (FT_ERR_INVALID_ARGUMENT);
            const int32_t offset_x = phase(camera.x, layer.origin.x, layer.factor_x, tile.width);
            const int32_t offset_y = phase(camera.y, layer.origin.y, layer.factor_y, tile.height);
            const ft_size_t columns = 1U + (static_cast<ft_size_t>(camera.width - 1) + offset_x) / tile.width;
            const ft_size_t rows = 1U + (static_cast<ft_size_t>(camera.height - 1) + offset_y) / tile.height;
            if (rows > (capacity - total) / columns)
                return (FT_ERR_OUT_OF_RANGE);
            if (!sprites)
                return (FT_ERR_INVALID_ARGUMENT);
            if (!pass)
            {
                total += rows * columns;
                continue ;
            }
            int64_t row = -offset_y;
            while (row < camera.height)
            {
                int64_t column = -offset_x;
                while (column < camera.width)
                {
                    sprites[total++] = {tile, {static_cast<int32_t>(column), static_cast<int32_t>(row),
                        tile.width, tile.height}};
                    column += tile.width;
                }
                row += tile.height;
            }
        }
        ++pass;
    }
    written = total;
    return (FT_ERR_SUCCESS);
}
