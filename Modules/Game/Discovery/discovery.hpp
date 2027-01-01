#ifndef FT_GAME_DISCOVERY_HPP
# define FT_GAME_DISCOVERY_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_exploration
{
    uint64_t *words;
    ft_size_t word_count;
    uint32_t width;
    uint32_t height;
};

int32_t game_known(const ft_exploration &map, uint32_t x, uint32_t y,
    ft_bool &known) noexcept;
int32_t game_discover(ft_exploration map, uint32_t x, uint32_t y,
    ft_bool &first_visit) noexcept;

#endif
