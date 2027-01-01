#ifndef FT_SHADOW_DEPTH_PASS_HPP
# define FT_SHADOW_DEPTH_PASS_HPP

#include "shadow.hpp"

struct ft_shadow_depth
{
    float scale;
    float offset;
    ft_bool perspective;
};

int32_t shadow_depth_parameters(const ft_camera &camera, ft_shadow_depth &depth) noexcept;

#endif
