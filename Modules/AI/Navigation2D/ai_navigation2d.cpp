#include "navigation2d.hpp"

int32_t ai_platform_route(const ft_platform_link *links, ft_size_t count,
    ft_route_cost *scratch, ft_size_t nodes, ft_size_t start, ft_size_t goal,
    uint32_t abilities, ft_route_cost &result) noexcept
{
    if ((!links && count) || !scratch || start >= nodes || goal >= nodes
        || nodes > UINT32_MAX || abilities > 15)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_platform_link &link = links[index++];
        if (!link.ticks || link.from >= nodes || link.to >= nodes || !link.action
            || link.action > FT_DROP || (link.action & (link.action - 1)))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0;
    while (index < nodes)
        scratch[index++] = {UINT64_MAX, SIZE_MAX, FT_FALSE};
    scratch[start].ticks = 0;
    while (true)
    {
        ft_size_t current = nodes;
        index = 0;
        while (index < nodes)
        {
            if (!scratch[index].visited && scratch[index].ticks != UINT64_MAX
                && (current == nodes || scratch[index].ticks < scratch[current].ticks))
                current = index;
            index++;
        }
        if (current == nodes)
            return (FT_ERR_NOT_FOUND);
        scratch[current].visited = FT_TRUE;
        if (current == goal)
        {
            result = scratch[current];
            return (FT_ERR_SUCCESS);
        }
        index = 0;
        while (index < count)
        {
            const ft_platform_link &link = links[index];
            if (link.from == current && (link.action & abilities)
                && scratch[current].ticks + link.ticks < scratch[link.to].ticks)
            {
                scratch[link.to].ticks = scratch[current].ticks + link.ticks;
                scratch[link.to].first = scratch[current].first;
                if (current == start)
                    scratch[link.to].first = index;
            }
            index++;
        }
    }
}
