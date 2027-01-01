#ifndef FT_GRAPHICS_WEATHER_HPP
# define FT_GRAPHICS_WEATHER_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Environment/environment.hpp"
#include "../../Graphics/Particle2D/particle2d.hpp"

struct ft_weather_layer
{
    ft_spark particle;
    uint32_t amount;
    uint8_t fog_alpha;
};

int32_t weather_layer(ft_climate climate, ft_render_point origin, uint32_t density,
    ft_weather_layer &layer) noexcept;

#endif
