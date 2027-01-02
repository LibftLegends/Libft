#include "../../Modules/AI/WorldSimulation/world_simulation.hpp"
#include "../../Modules/Engine/Streaming/streaming.hpp"
#include <cstdio>

namespace
{
constexpr uint32_t REGIONS = 32;
constexpr uint32_t TICKS = 100000;

static int32_t check_population(ft_bool growth)
{
    ft_population live[REGIONS]{};
    ft_population delayed[REGIONS]{};
    ft_population_flow routes[REGIONS]{};
    uint32_t index = 0;
    while (index < REGIONS)
    {
        int32_t rate = 0;
        if (growth)
            rate = static_cast<int32_t>(index % 5) - 2;
        live[index] = {13U + index, 40U + index, rate};
        delayed[index] = live[index];
        routes[index] = {index, (index + 7U) % REGIONS, 1U + index % 4};
        ++index;
    }
    const ft_region_policy policy{1, 4, 5, 23, 97};
    const ft_region_key observer{};
    uint64_t last = 0;
    uint64_t tick = 0;
    uint32_t wakes = 0;
    while (tick < TICKS)
    {
        ++tick;
        uint64_t expected = 0;
        index = 0;
        while (index < REGIONS)
        {
            const ft_population &group = live[index++];
            int64_t next = static_cast<int64_t>(group.size) + group.growth;
            if (next > group.capacity)
                next = group.capacity;
            if (next > 0)
                expected += static_cast<uint64_t>(next);
        }
        if (ai_population_step(live, REGIONS, routes, REGIONS, 1))
            return (1);
        uint64_t actual = 0;
        index = 0;
        while (index < REGIONS)
        {
            if (live[index].size > live[index].capacity)
                return (2);
            actual += live[index++].size;
        }
        if (actual != expected)
            return (3);
        // A shared migration network advances on one clock, even when unloaded.
        const uint32_t phase = static_cast<uint32_t>((tick / 401U) % 4U);
        const ft_region_key location{static_cast<int32_t>(phase * 3U), 0, 0};
        ft_region_update update{};
        if (stream_simulation_due(policy, observer, location, phase != 3U, last, tick, update))
            return (4);
        if (!update.ticks && tick != TICKS)
            continue ;
        ++wakes;
        while (last < tick)
        {
            const uint64_t before = last;
            if (ai_population_catch_up(delayed, REGIONS, routes, REGIONS, tick, 7, last)
                || last <= before || last - before > 7 || last > tick)
                return (5);
        }
        index = 0;
        while (index < REGIONS)
        {
            if (delayed[index].size != live[index].size)
                return (6);
            ++index;
        }
    }
    std::printf("Growth %u, %u ticks, %u wakeups, %u regions matched\n",
        static_cast<unsigned>(growth), TICKS, wakes, REGIONS);
    return (0);
}
}

int main()
{
    int32_t status = check_population(FT_FALSE);
    if (!status)
        status = check_population(FT_TRUE);
    return (status);
}
