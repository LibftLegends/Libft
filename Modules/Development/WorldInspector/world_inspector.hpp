#ifndef FT_DEVELOPMENT_WORLD_INSPECTOR_HPP
# define FT_DEVELOPMENT_WORLD_INSPECTOR_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/EntityStreaming/entity_streaming.hpp"

struct ft_world_report
{
    ft_size_t resident;
    ft_size_t pending;
    ft_size_t dirty;
    ft_size_t actors;
    ft_size_t active;
    ft_size_t detached;
};

int32_t inspect_world(const ft_region_pool &pool, const ft_actor_set &actors,
    ft_world_report &report) noexcept;

#endif
