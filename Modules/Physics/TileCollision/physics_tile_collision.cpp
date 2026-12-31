#include "tile_collision.hpp"
#include <algorithm>
#include <cmath>

ft_bool box2d_valid(ft_box2d box) noexcept
{
    return (std::abs(box.x) <= 1e9 && std::abs(box.y) <= 1e9
        && box.width > 0.0 && box.height > 0.0 && box.width <= 1e9 && box.height <= 1e9
        && box.x + box.width > box.x && box.y + box.height > box.y);
}

ft_bool box2d_overlap(ft_box2d first, ft_box2d second) noexcept
{
    return (box2d_valid(first) && box2d_valid(second) && first.x < second.x + second.width && second.x < first.x + first.width
        && first.y < second.y + second.height && second.y < first.y + first.height);
}

static double floor_at(const ft_collision_tile &tile, double position_x) noexcept
{
    const ft_box2d &box = tile.box;
    const double fraction = std::clamp((position_x - box.x) / box.width, 0.0, 1.0);
    if (tile.type == FT_TILE_RISE_RIGHT)
        return (box.y + (1.0 - fraction) * box.height);
    if (tile.type == FT_TILE_RISE_LEFT)
        return (box.y + fraction * box.height);
    return (box.y);
}

static int32_t carry(ft_box2d body, const ft_collision_tile *tiles, ft_size_t count,
    ft_bool drop, double &dx, double &dy) noexcept
{
    ft_size_t index = 0U;
    ft_bool riding = FT_FALSE;
    while (index < count)
    {
        const ft_collision_tile &tile = tiles[index++];
        const ft_box2d &box = tile.box;
        if (!box2d_valid(box) || !std::isfinite(tile.dx) || !std::isfinite(tile.dy)
            || tile.type < FT_TILE_SOLID || tile.type > FT_TILE_PLATFORM)
            return (FT_ERR_INVALID_ARGUMENT);
        if (!box2d_valid({box.x + tile.dx, box.y + tile.dy, box.width, box.height}))
            return (FT_ERR_OUT_OF_RANGE);
        if (tile.type != FT_TILE_PLATFORM && (std::abs(tile.dx) > 0.0 || std::abs(tile.dy) > 0.0))
            return (FT_ERR_INVALID_ARGUMENT);
        if (tile.type == FT_TILE_SOLID && box2d_overlap(body, box)
            && body.y + body.height - box.y > 1e-6 && box.y + box.height - body.y > 1e-6
            && body.x + body.width - box.x > 1e-6 && box.x + box.width - body.x > 1e-6)
            return (FT_ERR_INVALID_STATE);
        if (tile.type == FT_TILE_PLATFORM && !riding && !drop && dy >= 0.0
            && std::abs(body.y + body.height - box.y) <= 1e-6
            && body.x < box.x + box.width && body.x + body.width > box.x)
        {
            dx += tile.dx;
            dy += tile.dy;
            riding = FT_TRUE;
        }
    }
    return (FT_ERR_SUCCESS);
}

int32_t tile_move(ft_box2d body, double dx, double dy, const ft_collision_tile *tiles,
    ft_size_t count, ft_bool drop, ft_tile_motion &result) noexcept
{
    if (!box2d_valid(body) || !std::isfinite(dx) || !std::isfinite(dy) || (!tiles && count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(*tiles))
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t status = carry(body, tiles, count, drop, dx, dy);
    if (status)
        return (status);
    ft_tile_motion next = {body};
    double position_x = body.x + dx;
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_collision_tile &tile = tiles[index++];
        const ft_box2d &box = tile.box;
        if (tile.type != FT_TILE_SOLID || body.y >= box.y + box.height - 1e-6
            || body.y + body.height <= box.y + 1e-6)
            continue ;
        if (dx > 0.0 && body.x + body.width <= box.x + 1e-6 && position_x + body.width >= box.x)
        {
            position_x = box.x - body.width;
            next.wall = FT_TRUE;
        }
        if (dx < 0.0 && body.x >= box.x + box.width - 1e-6 && position_x <= box.x + box.width)
        {
            position_x = box.x + box.width;
            next.wall = FT_TRUE;
        }
    }
    next.box.x = position_x;
    double position_y = body.y + dy;
    const double feet = body.y + body.height;
    const double center = position_x + body.width * 0.5;
    index = 0U;
    while (index < count)
    {
        const ft_collision_tile &tile = tiles[index++];
        const ft_box2d &box = tile.box;
        if (tile.type == FT_TILE_LADDER || position_x >= box.x + tile.dx + box.width
            || position_x + body.width <= box.x + tile.dx)
            continue ;
        if (tile.type == FT_TILE_SOLID && dy < 0.0 && body.y >= box.y + box.height - 1e-6
            && position_y <= box.y + box.height)
        {
            position_y = box.y + box.height;
            next.ceiling = FT_TRUE;
            continue ;
        }
        if (drop && (tile.type == FT_TILE_ONE_WAY || tile.type == FT_TILE_PLATFORM))
            continue ;
        const double start = floor_at(tile, body.x + body.width * 0.5);
        const double end = floor_at(tile, center) + tile.dy;
        const ft_bool slope = tile.type == FT_TILE_RISE_LEFT || tile.type == FT_TILE_RISE_RIGHT;
        if (slope && (center < box.x || center >= box.x + box.width))
            continue ;
        if (feet > start + 1e-6 || dy < tile.dy - 1e-6)
            continue ;
        const ft_bool snap = slope && std::abs(feet - start) <= 1e-6;
        if (body.y + dy + body.height < end - 1e-6 && !snap)
            continue ;
        if (next.grounded && position_y + body.height <= end)
            continue ;
        position_y = end - body.height;
        next.grounded = FT_TRUE;
        next.support = index - 1U;
    }
    next.box.y = position_y;
    if (!box2d_valid(next.box))
        return (FT_ERR_OUT_OF_RANGE);
    index = 0U;
    while (index < count)
    {
        const ft_collision_tile &tile = tiles[index++];
        if (tile.type == FT_TILE_SOLID && box2d_overlap(next.box, tile.box)
            && next.box.y + body.height - tile.box.y > 1e-6
            && tile.box.y + tile.box.height - next.box.y > 1e-6
            && next.box.x + body.width - tile.box.x > 1e-6
            && tile.box.x + tile.box.width - next.box.x > 1e-6)
            return (FT_ERR_INVALID_STATE);
        if (tile.type == FT_TILE_LADDER && box2d_overlap(next.box, tile.box))
            next.ladder = FT_TRUE;
    }
    result = next;
    return (FT_ERR_SUCCESS);
}
