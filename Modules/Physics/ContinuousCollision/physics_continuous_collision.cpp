#include "continuous_collision.hpp"

#include <cmath>

static ft_bool sweep_interval_2d(double position, double velocity, double low,
    double high, double &entry, double &exit, int32_t &normal) noexcept
{
    entry = -INFINITY;
    exit = INFINITY;
    normal = 0;
    if (velocity > 0.0)
    {
        entry = (low - position) / velocity;
        exit = (high - position) / velocity;
        normal = -1;
    }
    else if (velocity < 0.0)
    {
        entry = (high - position) / velocity;
        exit = (low - position) / velocity;
        normal = 1;
    }
    else if (position <= low || position >= high)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t sweep_tiles(ft_box2d body, double dx, double dy, const ft_collision_tile *tiles,
    ft_size_t count, ft_sweep_hit &hit) noexcept
{
    if (!box2d_valid(body) || !std::isfinite(dx) || !std::isfinite(dy) || (count && !tiles))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_sweep_hit best{SIZE_MAX, 1.0, 0, 0};
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_collision_tile &tile = tiles[index++];
        const ft_box2d &box = tile.box;
        if (!box2d_valid(box) || !std::isfinite(dx - tile.dx) || !std::isfinite(dy - tile.dy))
            return (FT_ERR_INVALID_ARGUMENT);
        if (tile.type != FT_TILE_SOLID && tile.type != FT_TILE_PLATFORM)
            continue;
        if (box2d_overlap(body, box))
        {
            if (best.fraction > 0.0)
                best = {index - 1, 0.0, 0, 0};
            continue;
        }
        double left, right, top, bottom;
        int32_t horizontal, vertical;
        if (!sweep_interval_2d(body.x, dx - tile.dx, box.x - body.width,
                box.x + box.width, left, right, horizontal)
            || !sweep_interval_2d(body.y, dy - tile.dy, box.y - body.height,
                box.y + box.height, top, bottom, vertical))
            continue;
        double entry = std::fmax(left, top);
        if (entry < 0.0 || entry > best.fraction || entry >= std::fmin(right, bottom)
            || (best.index != SIZE_MAX && entry >= best.fraction))
            continue;
        if (left < top)
            horizontal = 0;
        if (top < left)
            vertical = 0;
        best = {index - 1, entry, horizontal, vertical};
    }
    hit = best;
    return (FT_ERR_SUCCESS);
}
