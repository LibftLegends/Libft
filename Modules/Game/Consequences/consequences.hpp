#ifndef FT_GAME_CONSEQUENCES_HPP
# define FT_GAME_CONSEQUENCES_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_consequence
{
    uint64_t action;
    uint64_t required;
    uint64_t blocked;
    uint64_t grant;
    uint64_t remove;
    int32_t reputation;
};

struct ft_outcome
{
    uint64_t flags;
    int32_t reputation;
};

int32_t game_apply_choice(ft_outcome &state, uint64_t action,
    const ft_consequence *rules, ft_size_t count) noexcept;

#endif
