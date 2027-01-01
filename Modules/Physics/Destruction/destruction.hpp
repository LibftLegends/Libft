#ifndef FT_PHYSICS_DESTRUCTION_HPP
# define FT_PHYSICS_DESTRUCTION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_breakable
{
    uint64_t id;
    uint32_t durability;
    uint32_t material;
};

typedef int32_t (*ft_break_action)(void *, const ft_breakable &) noexcept;

int32_t damage_terrain(ft_breakable &part, uint32_t amount,
    ft_break_action remove, void *context) noexcept;

#endif
