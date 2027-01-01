#include "origin.hpp"

static ft_bool fits_axis(int64_t absolute, int64_t origin) noexcept
{
    if (origin <= INT64_MAX - INT32_MAX && absolute > origin + INT32_MAX)
        return (FT_FALSE);
    if (origin >= INT64_MIN - INT32_MIN && absolute < origin + INT32_MIN)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t world_local(const ft_world_point &point, const ft_world_point &origin,
    ft_region_key &local) noexcept
{
    if (!fits_axis(point.x, origin.x) || !fits_axis(point.y, origin.y)
        || !fits_axis(point.z, origin.z))
        return (FT_ERR_OUT_OF_RANGE);
    local = {static_cast<int32_t>(point.x - origin.x),
        static_cast<int32_t>(point.y - origin.y), static_cast<int32_t>(point.z - origin.z)};
    return (FT_ERR_SUCCESS);
}

static ft_bool can_shift(int64_t origin, int32_t offset) noexcept
{
    if (offset > 0)
        return (origin <= INT64_MAX - offset);
    return (origin >= INT64_MIN - offset);
}

int32_t world_absolute(const ft_region_key &local, const ft_world_point &origin,
    ft_world_point &point) noexcept
{
    if (!can_shift(origin.x, local.x) || !can_shift(origin.y, local.y)
        || !can_shift(origin.z, local.z))
        return (FT_ERR_OUT_OF_RANGE);
    point = {origin.x + local.x, origin.y + local.y, origin.z + local.z};
    return (FT_ERR_SUCCESS);
}
