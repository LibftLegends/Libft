#ifndef FT_GRAPHICS_SHADOW_HPP
# define FT_GRAPHICS_SHADOW_HPP

#include "../Render3D/render3d.hpp"

int32_t shadow_visibility(ft_depth_buffer map, ft_render_size size,
    ft_camera_sample receiver, double bias, uint32_t radius, double &visibility) noexcept;

struct ft_shadow_view
{
    ft_camera camera;
    ft_render_size size;
    ft_depth_buffer depth;
};

// Tightly packed ARGB visibility, one pixel per receiver. Empty cells are lit.
int32_t shadow_project(const ft_shadow_view &light, const ft_shadow_view &scene,
    double bias, uint32_t radius, uint32_t *pixels, ft_size_t count) noexcept;

#endif
