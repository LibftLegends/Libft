#ifndef GRAPHICS_CAMERA_INTERNAL_HPP
# define GRAPHICS_CAMERA_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "Internal Graphics header"
#endif

#include "camera.hpp"

struct ft_camera_view
{
    ft_camera camera;
    double center_x;
    double center_y;
    double scale;
};

int32_t camera_prepare(const ft_camera &camera, ft_render_size canvas,
    ft_camera_view &output) noexcept;
int32_t camera_to_view(const ft_camera_view &view, ft_render_position point,
    ft_render_position &output) noexcept;
int32_t camera_from_canvas(const ft_camera_view &view, ft_camera_sample sample,
    ft_render_position &output) noexcept;
int32_t camera_to_canvas(const ft_camera_view &view, ft_render_position point,
    ft_camera_sample &output) noexcept;

#endif
