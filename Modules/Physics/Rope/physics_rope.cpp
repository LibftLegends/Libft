#include "rope.hpp"

#include <cmath>
#include <algorithm>

int32_t rope_step(ft_rope_node *nodes, ft_size_t count, double length,
    double gravity, double damping, uint32_t iterations) noexcept
{
    if (!nodes || count < 2 || !iterations || iterations > 256
        || !(length > 0.0 && length <= 1e9 && std::abs(gravity) <= 1e9
            && damping >= 0.0 && damping <= 1.0))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_rope_node &node = nodes[index++];
        if (!(std::abs(node.x) <= 1e12 && std::abs(node.y) <= 1e12
            && std::abs(node.previous_x) <= 1e12 && std::abs(node.previous_y) <= 1e12)
            || node.fixed > 1)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0;
    while (index < count)
    {
        ft_rope_node &node = nodes[index++];
        if (!node.fixed)
            node = {node.x + (node.x - node.previous_x) * damping,
                node.y + (node.y - node.previous_y) * damping + gravity, node.x, node.y, FT_FALSE};
    }
    while (iterations--)
    {
        index = 1;
        while (index < count)
        {
            ft_rope_node &first = nodes[index - 1];
            ft_rope_node &second = nodes[index++];
            double dx = second.x - first.x;
            double dy = second.y - first.y;
            double distance = std::hypot(dx, dy);
            if (distance <= length || (first.fixed && second.fixed))
                continue;
            double factor = (distance - length) / distance;
            if (!first.fixed && !second.fixed)
                factor *= 0.5;
            if (!first.fixed)
            {
                first.x += dx * factor;
                first.y += dy * factor;
            }
            if (!second.fixed)
            {
                second.x -= dx * factor;
                second.y -= dy * factor;
            }
        }
    }
    return (FT_ERR_SUCCESS);
}
