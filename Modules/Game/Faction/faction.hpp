#ifndef FT_GAME_FACTION_HPP
# define FT_GAME_FACTION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_faction_link
{
    uint64_t observer;
    uint64_t subject;
    int32_t standing;
};

int32_t game_standing(ft_faction_link *links, ft_size_t count,
    uint64_t observer, uint64_t subject, int32_t delta, ft_bool mutual) noexcept;

#endif
