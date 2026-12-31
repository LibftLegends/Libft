#ifndef FT_MULTIPLAYER_SYNCHRONISATION_HPP
# define FT_MULTIPLAYER_SYNCHRONISATION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_tick_sync
{
    uint64_t received = 0U;
    uint64_t estimated = 0U;
    uint64_t round_trip = 0U;
    ft_bool valid = FT_FALSE;
};

struct ft_tick_pair
{
    ft_size_t first;
    ft_size_t second;
    double fraction;
};

int32_t sync_observe(ft_tick_sync &clock, uint64_t sent, uint64_t received,
    uint64_t server_tick) noexcept;
int32_t sync_playback(const ft_tick_sync &clock, uint64_t now, uint64_t delay,
    const uint64_t *ticks, ft_size_t count, ft_tick_pair &output) noexcept;

#endif
