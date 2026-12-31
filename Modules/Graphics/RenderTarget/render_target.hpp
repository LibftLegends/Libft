#ifndef FT_GRAPHICS_RENDER_TARGET_HPP
# define FT_GRAPHICS_RENDER_TARGET_HPP

#include "../PostProcessing/post_processing.hpp"
#include <cmath>
#include <limits>

struct ft_render_target
{
    uint32_t *pixels;
    ft_size_t count;
    ft_render_size size;
    ft_size_t stride;
};

inline int32_t render_target_validate_matrix(const ft_color_matrix &matrix) noexcept
{
    uint32_t row = 0U;
    while (row < 3U)
    {
        uint32_t column = 0U;
        while (column < 4U)
        {
            const double value = matrix.rows[row][column++];
            if (!std::isfinite(value))
                return (FT_ERR_INVALID_ARGUMENT);
            if (std::abs(value) > std::numeric_limits<float>::max() / 1024.0)
                return (FT_ERR_OUT_OF_RANGE);
        }
        ++row;
    }
    return (FT_ERR_SUCCESS);
}

int32_t render_target_resolve(const ft_sprite_view &source, ft_render_target destination,
    const ft_color_matrix &matrix = {}) noexcept;

#endif
