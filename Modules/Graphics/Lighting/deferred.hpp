#ifndef FT_DEFERRED_HPP
# define FT_DEFERRED_HPP

#include "lighting.hpp"

struct ft_deferred_light
{
    ft_directional_light light;
    float ambient;
    float bias;
    uint32_t radius;
};

int32_t lighting_validate_pass(const ft_deferred_light &light) noexcept;

#endif
