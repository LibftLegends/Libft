#include "environment.hpp"

static int32_t climate_mix(int32_t first, int32_t second, uint32_t progress) noexcept
{
    int64_t total = static_cast<int64_t>(first) * (1000U - progress)
        + static_cast<int64_t>(second) * progress;
    return (static_cast<int32_t>(total / 1000));
}

int32_t climate_transition(ft_climate first, ft_climate second, uint32_t progress,
    ft_climate &current) noexcept
{
    if (progress > 1000 || first.precipitation > 1000 || second.precipitation > 1000
        || first.fog > 1000 || second.fog > 1000)
        return (FT_ERR_INVALID_ARGUMENT);
    current = {climate_mix(first.temperature, second.temperature, progress),
        climate_mix(first.wind, second.wind, progress),
        (first.precipitation * (1000U - progress) + second.precipitation * progress) / 1000U,
        (first.fog * (1000U - progress) + second.fog * progress) / 1000U};
    return (FT_ERR_SUCCESS);
}
