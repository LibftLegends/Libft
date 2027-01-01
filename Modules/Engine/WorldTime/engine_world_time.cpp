#include "world_time.hpp"

int32_t world_advance(ft_world_clock &clock, uint32_t steps) noexcept
{
    if (!clock.denominator || clock.remainder >= clock.denominator)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t scaled = static_cast<uint64_t>(steps) * clock.numerator + clock.remainder;
    uint64_t elapsed = scaled / clock.denominator;
    if (elapsed > UINT64_MAX - clock.ticks)
        return (FT_ERR_OUT_OF_RANGE);
    clock.ticks += elapsed;
    clock.remainder = static_cast<uint32_t>(scaled % clock.denominator);
    return (FT_ERR_SUCCESS);
}

int32_t world_calendar(uint64_t ticks, uint32_t day_length, uint32_t year_length,
    uint32_t sunrise, uint32_t sunset, ft_world_date &date) noexcept
{
    if (!day_length || !year_length || sunrise >= day_length || sunset > day_length)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t days = ticks / day_length;
    uint32_t phase = static_cast<uint32_t>(ticks % day_length);
    ft_bool light = phase >= sunrise && phase < sunset;
    if (sunrise > sunset)
        light = phase >= sunrise || phase < sunset;
    date = {days / year_length, static_cast<uint32_t>(days % year_length), phase, light};
    return (FT_ERR_SUCCESS);
}
