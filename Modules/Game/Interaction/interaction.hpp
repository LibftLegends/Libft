#ifndef FT_GAME_INTERACTION_HPP
# define FT_GAME_INTERACTION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_interaction
{
    uint64_t id;
    uint64_t required;
    uint64_t blocked;
    int32_t priority;
    uint32_t distance;
    uint32_t reach;
};

int32_t game_interaction(const ft_interaction *offers, ft_size_t count,
    uint64_t context, ft_size_t &selected) noexcept;

#endif
