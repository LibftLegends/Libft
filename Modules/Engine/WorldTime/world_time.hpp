#ifndef FT_ENGINE_WORLD_TIME_HPP
# define FT_ENGINE_WORLD_TIME_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_world_clock
{
    uint64_t ticks;
    uint32_t remainder;
    uint32_t numerator;
    uint32_t denominator;
};

struct ft_world_date
{
    uint64_t year;
    uint32_t day;
    uint32_t tick;
    ft_bool daylight;
};

int32_t world_advance(ft_world_clock &clock, uint32_t steps) noexcept;
int32_t world_calendar(uint64_t ticks, uint32_t day_length, uint32_t year_length,
    uint32_t sunrise, uint32_t sunset, ft_world_date &date) noexcept;

#endif
