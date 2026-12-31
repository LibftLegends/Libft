#include "../../Modules/Development/Profiler/profiler.hpp"
#include <cstdio>

int main()
{
    ft_profile_stats stats = {};
    uint64_t phase = 0U;
    while (phase < 256U)
    {
        uint64_t tick = 0U;
        while (tick < 256U)
        {
            if (profile_record(stats, (tick + phase) % 256U, phase) != FT_ERR_SUCCESS)
                return (1);
            ++tick;
        }
        if (stats.minimum != 0U || stats.maximum != 255U || stats.total != 32640U
            || stats.samples != 256U || stats.over_budget != 255U - phase)
            return (1);
        stats = {};
        ++phase;
    }
    std::printf("65536 profile samples verified\n");
    return (0);
}
