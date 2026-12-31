#include "shadow.hpp"
#include <cmath>
#include <algorithm>

int32_t shadow_visibility(ft_depth_buffer map, ft_render_size size,
    ft_camera_sample receiver, double bias, uint32_t radius, double &visibility) noexcept
{
    if (!map.values || size.width <= 0 || size.height <= 0
        || !std::isfinite(receiver.x) || !std::isfinite(receiver.y)
        || !std::isfinite(receiver.depth) || receiver.depth <= 0.0
        || !std::isfinite(bias) || bias < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t width = static_cast<ft_size_t>(size.width);
    if (map.count > PTRDIFF_MAX / sizeof(double)
        || static_cast<ft_size_t>(size.height) > map.count / width
        || receiver.x < 0.0 || receiver.y < 0.0
        || receiver.x >= size.width || receiver.y >= size.height)
        return (FT_ERR_OUT_OF_RANGE);
    const int64_t x = static_cast<int64_t>(receiver.x);
    const int64_t y = static_cast<int64_t>(receiver.y);
    const int64_t left = (std::max<int64_t>)(0, x - radius);
    const int64_t right = (std::min<int64_t>)(size.width - 1, x + radius);
    const int64_t bottom = (std::min<int64_t>)(size.height - 1, y + radius);
    int64_t row = (std::max<int64_t>)(0, y - radius);
    ft_size_t lit = 0U;
    ft_size_t samples = 0U;
    while (row <= bottom)
    {
        int64_t column = left;
        while (column <= right)
        {
            const double depth = map.values[static_cast<ft_size_t>(row) * width
                + static_cast<ft_size_t>(column)];
            if (!std::isfinite(depth) || depth < 0.0)
                return (FT_ERR_INVALID_ARGUMENT);
            if (depth <= 0.0 || receiver.depth - depth <= bias)
                ++lit;
            ++samples;
            ++column;
        }
        ++row;
    }
    visibility = static_cast<double>(lit) / static_cast<double>(samples);
    return (FT_ERR_SUCCESS);
}
