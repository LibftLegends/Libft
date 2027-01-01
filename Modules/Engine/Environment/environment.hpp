#ifndef FT_ENGINE_ENVIRONMENT_HPP
# define FT_ENGINE_ENVIRONMENT_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_climate
{
    int32_t temperature;
    int32_t wind;
    uint32_t precipitation;
    uint32_t fog;
};

int32_t climate_transition(ft_climate first, ft_climate second, uint32_t progress,
    ft_climate &current) noexcept;

#endif
