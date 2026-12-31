#include "../../Modules/Multiplayer/Synchronisation/synchronisation.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const uint64_t ticks[] = {7U, 15U, 51U, 60U, 101U, 225U, 300U};
    ft_tick_sync clock = {};
    if (sync_observe(clock, 40U, 60U, 90U) != FT_ERR_SUCCESS)
        return (1);
    int32_t index = 0;
    while (index < 65536)
    {
        const int32_t elapsed = index / 256;
        const int32_t delay = index % 256;
        ft_tick_pair pair = {};
        if (sync_playback(clock, 60U + static_cast<uint64_t>(elapsed), static_cast<uint64_t>(delay),
            ticks, 7U, pair) != FT_ERR_SUCCESS || pair.first > pair.second || pair.second >= 7U
            || pair.second > pair.first + 1U || pair.fraction < 0 || pair.fraction > 1)
            return (1);
        const double actual = static_cast<double>(ticks[pair.first]) * (1 - pair.fraction)
            + static_cast<double>(ticks[pair.second]) * pair.fraction;
        const double expected = std::fmax(7.0, std::fmin(300.0, 100 + elapsed - delay));
        if (!(std::abs(actual - expected) < 1e-10))
            return (1);
        ++index;
    }
    std::printf("65536 playback times verified\n");
    return (0);
}
