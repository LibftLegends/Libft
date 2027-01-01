#ifndef FT_GPU_PROJECTION_HPP
# define FT_GPU_PROJECTION_HPP

#include "render3d.hpp"

struct ft_clip_matrix
{
    float values[16];
};

int32_t render3d_projection(const ft_camera &camera, ft_render_size size,
    ft_clip_matrix &matrix) noexcept;

#endif
