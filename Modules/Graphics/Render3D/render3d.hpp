#ifndef FT_RENDER3D_HPP
# define FT_RENDER3D_HPP

#include "../Camera/camera.hpp"

struct ft_render_triangle
{
    ft_render_position vertices[3];
    uint32_t color;
};

// Borrowed, tightly packed canvas cells. Zero marks an empty cell.
struct ft_depth_buffer
{
    double *values;
    ft_size_t count;
};

int32_t render3d_clear(ft_renderer &renderer, ft_depth_buffer depth) noexcept;
int32_t render3d_batch(ft_renderer &renderer, const ft_camera &camera, ft_depth_buffer depth,
    const ft_render_triangle *triangles, ft_size_t count) noexcept;

// Replace the entire depth map after validating the camera and all triangles.
int32_t render3d_depth(const ft_camera &camera, ft_render_size size, ft_depth_buffer depth,
    const ft_render_triangle *triangles, ft_size_t count) noexcept;

#endif
