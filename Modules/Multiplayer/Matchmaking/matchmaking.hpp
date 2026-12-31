#ifndef FT_MULTIPLAYER_MATCHMAKING_HPP
# define FT_MULTIPLAYER_MATCHMAKING_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_match_ticket
{
    uint64_t player;
    uint64_t queued;
    uint32_t mode;
    uint32_t rating;
    uint32_t tolerance;
};

struct ft_match_pair
{
    uint64_t first;
    uint64_t second;
};

int32_t matchmaking_select(const ft_match_ticket *tickets, ft_size_t count,
    ft_match_pair &output) noexcept;

#endif
