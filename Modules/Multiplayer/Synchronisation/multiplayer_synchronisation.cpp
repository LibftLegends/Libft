#include "synchronisation.hpp"

int32_t sync_observe(ft_tick_sync &clock, uint64_t sent, uint64_t received,
    uint64_t server_tick) noexcept
{
    if (received < sent || (clock.valid && clock.round_trip > clock.received))
        return (FT_ERR_INVALID_ARGUMENT);
    if (clock.valid && (received <= clock.received || sent < clock.received - clock.round_trip))
        return (FT_ERR_INVALID_STATE);
    const uint64_t round_trip = received - sent;
    if (server_tick > UINT64_MAX - round_trip / 2U)
        return (FT_ERR_OUT_OF_RANGE);
    const uint64_t estimated = server_tick + round_trip / 2U;
    if (clock.valid && estimated < clock.estimated)
        return (FT_ERR_INVALID_STATE);
    clock = {received, estimated, round_trip, FT_TRUE};
    return (FT_ERR_SUCCESS);
}

int32_t sync_playback(const ft_tick_sync &clock, uint64_t now, uint64_t delay,
    const uint64_t *ticks, ft_size_t count, ft_tick_pair &output) noexcept
{
    if (!clock.valid || now < clock.received)
        return (FT_ERR_INVALID_STATE);
    if (!ticks || count == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(uint64_t))
        return (FT_ERR_OUT_OF_RANGE);
    const uint64_t elapsed = now - clock.received;
    if (elapsed > UINT64_MAX - clock.estimated)
        return (FT_ERR_OUT_OF_RANGE);
    uint64_t target = clock.estimated + elapsed;
    if (delay > target)
        target = 0U;
    else
        target -= delay;
    ft_size_t index = 1U;
    ft_size_t lower = 0U;
    while (index < count)
    {
        if (ticks[index] <= ticks[index - 1U])
            return (FT_ERR_INVALID_ARGUMENT);
        if (ticks[index] <= target)
            lower = index;
        ++index;
    }
    ft_tick_pair pair = {lower, lower, 0.0};
    if (target > ticks[lower] && lower + 1U < count)
    {
        pair.second = lower + 1U;
        pair.fraction = static_cast<double>(target - ticks[lower])
            / static_cast<double>(ticks[pair.second] - ticks[lower]);
    }
    output = pair;
    return (FT_ERR_SUCCESS);
}
