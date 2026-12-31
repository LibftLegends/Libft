#include "streaming.hpp"

static int32_t window_area(const ft_chunk_window *window, ft_size_t &area) noexcept
{
    area = 0U;
    if (!window)
        return (FT_ERR_SUCCESS);
    const int64_t radius = window->radius;
    if (window->x < INT64_MIN + radius || window->x > INT64_MAX - radius
        || window->z < INT64_MIN + radius || window->z > INT64_MAX - radius)
        return (FT_ERR_OUT_OF_RANGE);
    const uint64_t side = 2ULL * window->radius + 1U;
    if (side > SIZE_MAX / side)
        return (FT_ERR_OUT_OF_RANGE);
    area = side * side;
    return (FT_ERR_SUCCESS);
}

static ft_bool contains_chunk(const ft_chunk_window *window, int64_t x, int64_t z) noexcept
{
    if (!window)
        return (FT_FALSE);
    return (x >= window->x - window->radius && x <= window->x + window->radius
        && z >= window->z - window->radius && z <= window->z + window->radius);
}

int32_t voxel_stream_step(const ft_chunk_window *previous, const ft_chunk_window *target,
    ft_size_t budget, ft_chunk_transfer transfer, void *context,
    ft_size_t &cursor, ft_bool &complete) noexcept
{
    ft_size_t old_area;
    ft_size_t new_area;
    if (window_area(previous, old_area) != FT_ERR_SUCCESS
        || window_area(target, new_area) != FT_ERR_SUCCESS || new_area > SIZE_MAX - old_area
        || cursor > old_area + new_area)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_size_t total = old_area + new_area;
    if (cursor < total && !transfer)
        return (FT_ERR_INVALID_ARGUMENT);
    complete = FT_FALSE;
    while (budget && cursor < total)
    {
        const ft_chunk_window *window = previous;
        const ft_chunk_window *other = target;
        ft_size_t offset = cursor;
        ft_bool load = FT_FALSE;
        if (cursor >= old_area)
        {
            window = target;
            other = previous;
            offset -= old_area;
            load = FT_TRUE;
        }
        const ft_size_t side = 2U * window->radius + 1U;
        const int64_t x = window->x - window->radius + static_cast<int64_t>(offset % side);
        const int64_t z = window->z - window->radius + static_cast<int64_t>(offset / side);
        if (!contains_chunk(other, x, z))
        {
            const int32_t result = transfer(context, x, z, load);
            if (result != FT_ERR_SUCCESS)
                return (result);
        }
        ++cursor;
        --budget;
    }
    complete = cursor == total;
    return (FT_ERR_SUCCESS);
}
