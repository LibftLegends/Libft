#include "projectile.hpp"
#include <algorithm>
#include <cmath>

static ft_bool slab(double origin, double speed, double low, double high,
    double &enter, double &exit_time, int32_t &normal, int32_t &other) noexcept
{
    if (std::fpclassify(speed) == FP_ZERO)
        return (origin > low && origin < high);
    double first = (low - origin) / speed;
    double last = (high - origin) / speed;
    int32_t sign = -1;
    if (speed < 0.0)
    {
        std::swap(first, last);
        sign = 1;
    }
    if (first >= enter)
    {
        if (first > enter)
            other = 0;
        normal = sign;
        enter = first;
    }
    exit_time = (std::min)(exit_time, last);
    return (enter < exit_time && enter <= 1.0);
}

int32_t projectile_step(ft_projectile &shot, const ft_box2d *targets,
    ft_size_t count, ft_projectile_impact &impact) noexcept
{
    if (!shot.ticks)
        return (FT_ERR_INVALID_STATE);
    if ((!targets && count) || !box2d_valid(shot.body) || !std::isfinite(shot.vx)
        || !std::isfinite(shot.vy) || !std::isfinite(shot.gravity))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(*targets) || !std::isfinite(shot.vy + shot.gravity))
        return (FT_ERR_OUT_OF_RANGE);
    const ft_box2d body = shot.body;
    ft_projectile_impact best = {};
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_box2d &target = targets[index];
        if (!box2d_valid(target))
            return (FT_ERR_INVALID_ARGUMENT);
        double enter = 0.0;
        double leave = 2.0;
        int32_t normal_x = 0;
        int32_t normal_y = 0;
        if (slab(body.x, shot.vx, target.x - body.width, target.x + target.width, enter, leave, normal_x, normal_y)
            && slab(body.y, shot.vy, target.y - body.height, target.y + target.height, enter, leave, normal_y, normal_x)
            && (best.target == SIZE_MAX || enter < best.fraction))
            best = {index, enter, normal_x, normal_y};
        ++index;
    }
    ft_projectile next = shot;
    next.body.x += shot.vx * best.fraction;
    next.body.y += shot.vy * best.fraction;
    if (!box2d_valid(next.body))
        return (FT_ERR_OUT_OF_RANGE);
    next.vy += shot.gravity * best.fraction;
    --next.ticks;
    if (best.target != SIZE_MAX)
        next.ticks = 0U;
    shot = next;
    impact = best;
    return (FT_ERR_SUCCESS);
}
