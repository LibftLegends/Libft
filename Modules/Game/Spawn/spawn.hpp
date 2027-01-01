#ifndef FT_GAME_SPAWN_HPP
# define FT_GAME_SPAWN_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_spawn_site
{
    uint32_t live;
    uint32_t capacity;
    uint64_t delay;
    uint64_t ready;
};

typedef int32_t (*ft_spawn_action)(void *) noexcept;

int32_t game_despawn(ft_spawn_site &site, uint64_t tick) noexcept;
int32_t game_spawn(ft_spawn_site &site, uint64_t tick, ft_spawn_action action,
    void *context) noexcept;

#endif
