#ifndef FT_GAME_ABILITY_HPP
# define FT_GAME_ABILITY_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ability
{
    uint64_t required;
    uint64_t blocked;
    uint64_t ready;
    uint64_t cooldown;
    uint32_t cost;
    uint32_t charges;
    ft_bool unlocked;
};

int32_t game_unlock(ft_ability &ability, uint64_t flags, uint32_t &points) noexcept;
int32_t game_activate(ft_ability &ability, uint64_t tick) noexcept;

#endif
