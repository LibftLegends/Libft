#ifndef FT_GRAPHICS_POST_PROCESSING_HPP
# define FT_GRAPHICS_POST_PROCESSING_HPP

#include "../Render2D/render2d.hpp"

// RGB rows with an additive offset in byte units. Alpha is preserved.
struct ft_color_matrix
{
    double rows[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};
};

int32_t post_process_color(uint32_t *pixels, ft_size_t count, ft_render_size size,
    ft_size_t stride, ft_color_matrix matrix) noexcept;

#endif
