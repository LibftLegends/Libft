#include "world_partition.hpp"

int32_t partition_window(const ft_partition &partition, const ft_region_key &position,
    const ft_region_key &velocity, ft_region_window &target) noexcept
{
    ft_region_window result{};
    result.radius = partition.radius;
    if (result.radius.x < 0 || result.radius.y < 0 || result.radius.z < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = stream_region_at(position, partition.extent, result.center);
    if (status == FT_ERR_SUCCESS)
        status = stream_predict(velocity, partition.lookahead, partition.extent,
            partition.limit, result.ahead);
    if (status == FT_ERR_SUCCESS)
        target = result;
    return (status);
}

int32_t partition_local(const ft_region_key &position, const ft_region_key &extent,
    ft_region_key &region, ft_region_key &offset) noexcept
{
    if (&region == &offset)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_region_key key{};
    int32_t status = stream_region_at(position, extent, key);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_region_key remainder{position.x % extent.x, position.y % extent.y,
        position.z % extent.z};
    if (remainder.x < 0)
        remainder.x += extent.x;
    if (remainder.y < 0)
        remainder.y += extent.y;
    if (remainder.z < 0)
        remainder.z += extent.z;
    region = key;
    offset = remainder;
    return (FT_ERR_SUCCESS);
}
