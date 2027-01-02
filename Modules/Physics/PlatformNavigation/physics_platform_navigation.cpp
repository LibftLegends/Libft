#include "platform_navigation.hpp"

#include <cmath>
#include <algorithm>

static uint32_t connection_actions(ft_box2d first, ft_box2d second,
    ft_platform_limits limits, const ft_box2d *ladders, ft_size_t count) noexcept
{
    uint32_t actions = 0;
    double left = std::max(first.x, second.x);
    double right = std::min(first.x + first.width, second.x + second.width);
    double gap = left - right;
    double rise = first.y - second.y;
    if (std::abs(rise) < 1e-8 && gap <= limits.walk_gap)
        actions |= 1U;
    if (std::abs(rise) >= 1e-8 && std::abs(rise) <= limits.climb && left < right)
    {
        ft_size_t index = 0;
        while (index < count)
        {
            const ft_box2d &ladder = ladders[index++];
            if (ladder.x < right && ladder.x + ladder.width > left
                && ladder.y <= std::min(first.y, second.y)
                && ladder.y + ladder.height >= std::max(first.y, second.y))
            {
                actions |= 4U;
                break ;
            }
        }
    }
    if (rise < 0 && -rise <= limits.drop && gap <= limits.walk_gap)
        actions |= 8U;
    if (gap <= limits.jump_gap && rise <= limits.rise && -rise <= limits.drop)
        actions |= 2U;
    return (actions);
}

static int32_t build_connections(const ft_box2d *surfaces, ft_size_t count,
    const ft_box2d *ladders, ft_size_t ladder_count, ft_platform_limits limits,
    ft_platform_connection *output, ft_size_t capacity, ft_size_t &written,
    ft_bool alternatives) noexcept
{
    if (!surfaces || (ladder_count && !ladders) || (!output && capacity)
        || !(limits.walk_gap >= 0 && limits.jump_gap >= limits.walk_gap
            && limits.rise >= 0 && limits.drop >= 0 && limits.climb >= 0)
        || !std::isfinite(limits.jump_gap + limits.rise + limits.drop + limits.climb))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        if (!box2d_valid(surfaces[index++]))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0;
    while (index < ladder_count)
    {
        if (!box2d_valid(ladders[index++]))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    const uint32_t priority[] = {1U, 4U, 8U, 2U};
    const ft_bool measure = alternatives && !output;
    uint32_t pass = 0;
    while (pass < 2)
    {
        ft_size_t used = 0;
        ft_size_t from = 0;
        while (from < count)
        {
            ft_size_t to = 0;
            while (to < count)
            {
                if (from != to)
                {
                    const uint32_t actions = connection_actions(surfaces[from], surfaces[to],
                        limits, ladders, ladder_count);
                    uint32_t index_action = 0;
                    while (actions && index_action < 4)
                    {
                        const uint32_t action = priority[index_action++];
                        if (!(actions & action))
                            continue ;
                        if (!measure && used == capacity)
                            return (FT_ERR_FULL);
                        if (used == UINT64_MAX)
                            return (FT_ERR_OUT_OF_RANGE);
                        if (pass)
                            output[used] = {from, to, action};
                        ++used;
                        if (!alternatives)
                            break ;
                    }
                }
                ++to;
            }
            ++from;
        }
        if (measure || pass || !used)
        {
            written = used;
            break ;
        }
        ++pass;
    }
    return (FT_ERR_SUCCESS);
}

int32_t platform_connections(const ft_box2d *surfaces, ft_size_t count,
    const ft_box2d *ladders, ft_size_t ladder_count, ft_platform_limits limits,
    ft_platform_connection *output, ft_size_t capacity, ft_size_t &written) noexcept
{
    return (build_connections(surfaces, count, ladders, ladder_count, limits,
        output, capacity, written, FT_FALSE));
}

int32_t platform_connection_options(const ft_box2d *surfaces, ft_size_t count,
    const ft_box2d *ladders, ft_size_t ladder_count, ft_platform_limits limits,
    ft_platform_connection *output, ft_size_t capacity, ft_size_t &written) noexcept
{
    return (build_connections(surfaces, count, ladders, ladder_count, limits,
        output, capacity, written, FT_TRUE));
}
