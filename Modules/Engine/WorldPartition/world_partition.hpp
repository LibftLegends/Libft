#ifndef FT_ENGINE_WORLD_PARTITION_HPP
# define FT_ENGINE_WORLD_PARTITION_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Streaming/streaming.hpp"

struct ft_partition
{
    ft_region_key extent;
    ft_region_key radius;
    uint32_t lookahead;
    uint32_t limit;
};

int32_t partition_window(const ft_partition &partition, const ft_region_key &position,
    const ft_region_key &velocity, ft_region_window &target) noexcept;
int32_t partition_local(const ft_region_key &position, const ft_region_key &extent,
    ft_region_key &region, ft_region_key &offset) noexcept;

#endif
