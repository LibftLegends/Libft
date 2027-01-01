#include "world_simulation.hpp"

int32_t ai_population_step(ft_population *groups, ft_size_t count,
    const ft_population_flow *flows, ft_size_t flow_count, uint32_t ticks) noexcept
{
    if (!groups || !count || (!flows && flow_count))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        if (groups[index].size > groups[index].capacity)
            return (FT_ERR_OUT_OF_RANGE);
        index++;
    }
    index = 0;
    while (index < flow_count)
    {
        const ft_population_flow &flow = flows[index++];
        if (flow.source >= count || flow.destination >= count || flow.source == flow.destination)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0;
    while (index < count)
    {
        ft_population &group = groups[index++];
        int64_t next = group.size + static_cast<int64_t>(group.growth) * ticks;
        if (next < 0)
            next = 0;
        if (next > group.capacity)
            next = group.capacity;
        group.size = static_cast<uint32_t>(next);
    }
    index = 0;
    while (index < flow_count)
    {
        const ft_population_flow &flow = flows[index++];
        ft_population &source = groups[flow.source];
        ft_population &destination = groups[flow.destination];
        uint64_t amount = static_cast<uint64_t>(flow.per_tick) * ticks;
        if (amount > source.size)
            amount = source.size;
        if (amount > destination.capacity - destination.size)
            amount = destination.capacity - destination.size;
        source.size -= static_cast<uint32_t>(amount);
        destination.size += static_cast<uint32_t>(amount);
    }
    return (FT_ERR_SUCCESS);
}
