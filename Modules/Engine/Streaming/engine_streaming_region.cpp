#include "streaming.hpp"

static int32_t region_axis(int32_t value, int32_t extent) noexcept
{
    int32_t cell = value / extent;

    if (value % extent < 0)
        cell--;
    return (cell);
}

int32_t stream_region_at(const ft_region_key &position, const ft_region_key &extent,
    ft_region_key &key) noexcept
{
    if (extent.x <= 0 || extent.y <= 0 || extent.z <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    key = {region_axis(position.x, extent.x), region_axis(position.y, extent.y),
        region_axis(position.z, extent.z)};
    return (FT_ERR_SUCCESS);
}

static int32_t lead_axis(int32_t speed, uint32_t ticks, int32_t extent,
    int32_t limit) noexcept
{
    int64_t distance = static_cast<int64_t>(speed) * ticks;
    int64_t cells = distance / extent;

    if (distance % extent > 0)
        cells++;
    if (distance % extent < 0)
        cells--;
    if (cells > limit)
        return (limit);
    if (cells < -limit)
        return (-limit);
    return (static_cast<int32_t>(cells));
}

int32_t stream_predict(const ft_region_key &velocity, uint32_t ticks,
    const ft_region_key &extent, uint32_t limit, ft_region_key &ahead) noexcept
{
    if (extent.x <= 0 || extent.y <= 0 || extent.z <= 0 || limit > INT32_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t cap = static_cast<int32_t>(limit);
    ahead = {lead_axis(velocity.x, ticks, extent.x, cap),
        lead_axis(velocity.y, ticks, extent.y, cap),
        lead_axis(velocity.z, ticks, extent.z, cap)};
    return (FT_ERR_SUCCESS);
}

static int64_t axis_distance(int32_t first, int32_t second) noexcept
{
    if (first < second)
        return (static_cast<int64_t>(second) - first);
    return (static_cast<int64_t>(first) - second);
}

int32_t stream_simulation_due(const ft_region_policy &policy,
    const ft_region_key &observer, const ft_region_key &actor, ft_bool loaded,
    uint64_t last_tick, uint64_t tick, ft_region_update &update) noexcept
{
    if (tick < last_tick || policy.full_radius > policy.near_radius
        || !policy.near_interval || policy.far_interval < policy.near_interval
        || policy.dormant_interval < policy.far_interval)
        return (FT_ERR_INVALID_ARGUMENT);
    int64_t distance = axis_distance(observer.x, actor.x);
    if (axis_distance(observer.y, actor.y) > distance)
        distance = axis_distance(observer.y, actor.y);
    if (axis_distance(observer.z, actor.z) > distance)
        distance = axis_distance(observer.z, actor.z);
    uint32_t interval = 1U;
    update.detail = FT_REGION_FULL;
    if (!loaded)
    {
        update.detail = FT_REGION_DORMANT;
        interval = policy.dormant_interval;
    }
    else if (distance > policy.near_radius)
    {
        update.detail = FT_REGION_FAR;
        interval = policy.far_interval;
    }
    else if (distance > policy.full_radius)
    {
        update.detail = FT_REGION_NEAR;
        interval = policy.near_interval;
    }
    update.ticks = tick - last_tick;
    if (update.ticks < interval)
        update.ticks = 0U;
    return (FT_ERR_SUCCESS);
}
