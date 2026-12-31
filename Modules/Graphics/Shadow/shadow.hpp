#ifndef FT_GRAPHICS_SHADOW_HPP
# define FT_GRAPHICS_SHADOW_HPP

#include "../Render3D/render3d.hpp"

int32_t shadow_visibility(ft_depth_buffer map, ft_render_size size,
    ft_camera_sample receiver, double bias, uint32_t radius, double &visibility) noexcept;

#endif
