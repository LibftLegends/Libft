#ifndef FT_ENGINE_ORIGIN_HPP
# define FT_ENGINE_ORIGIN_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Streaming/streaming.hpp"

struct ft_world_point
{
    int64_t x;
    int64_t y;
    int64_t z;
};

int32_t world_local(const ft_world_point &point, const ft_world_point &origin,
    ft_region_key &local) noexcept;
int32_t world_absolute(const ft_region_key &local, const ft_world_point &origin,
    ft_world_point &point) noexcept;

#endif
