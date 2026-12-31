#ifndef FT_GRAPHICS_CAMERA2D_HPP
# define FT_GRAPHICS_CAMERA2D_HPP

#include "../Renderer/renderer.hpp"

struct ft_camera2d
{
    ft_render_rect world;
    ft_render_size viewport;
    double x;
    double y;
    double follow = 1.0;
    uint32_t shake_ticks = 0U;
    uint32_t amplitude = 0U;
    uint32_t seed = 1U;
};

int32_t camera2d_step(ft_camera2d &camera, double focus_x, double focus_y,
    ft_render_rect &visible) noexcept;

#endif
