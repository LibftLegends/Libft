#include "post_processing.hpp"
#include <cmath>
#include <limits>

static uint32_t transform_color(uint32_t color, const ft_color_matrix &matrix) noexcept
{
    const double red = (color >> 16U) & 255U;
    const double green = (color >> 8U) & 255U;
    const double blue = color & 255U;
    uint32_t result = color & 0xff000000U;
    uint32_t row = 0U;
    while (row < 3U)
    {
        const double *weights = matrix.rows[row];
        double value = weights[0] * red + weights[1] * green + weights[2] * blue + weights[3];
        if (value < 0.0)
            value = 0.0;
        if (value > 255.0)
            value = 255.0;
        result |= static_cast<uint32_t>(value + 0.5) << (16U - 8U * row);
        ++row;
    }
    return (result);
}

int32_t post_process_color(uint32_t *pixels, ft_size_t count, ft_render_size size,
    ft_size_t stride, ft_color_matrix matrix) noexcept
{
    const int32_t status = render2d_validate_image({pixels, count, size, stride});
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint32_t row = 0U;
    while (row < 3U)
    {
        uint32_t column = 0U;
        while (column < 4U)
        {
            const double coefficient = matrix.rows[row][column++];
            if (!std::isfinite(coefficient))
                return (FT_ERR_INVALID_ARGUMENT);
            if (std::abs(coefficient) > std::numeric_limits<double>::max() / 1024.0)
                return (FT_ERR_OUT_OF_RANGE);
        }
        ++row;
    }
    ft_size_t y = 0U;
    while (y < static_cast<ft_size_t>(size.height))
    {
        uint32_t *line = pixels + y * stride;
        int32_t x = 0;
        while (x < size.width)
        {
            line[x] = transform_color(line[x], matrix);
            ++x;
        }
        ++y;
    }
    return (FT_ERR_SUCCESS);
}
