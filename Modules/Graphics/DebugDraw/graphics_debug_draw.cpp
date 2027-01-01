#include "debug_draw.hpp"

int32_t debug_path(ft_debug_lines &batch, const ft_render_point *points,
    ft_size_t count, uint32_t color) noexcept
{
    if (!points || count < 2 || !batch.lines || batch.count > batch.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count - 1 > batch.capacity - batch.count)
        return (FT_ERR_FULL);
    ft_size_t index = 1;
    while (index < count)
    {
        batch.lines[batch.count++] = {points[index - 1], points[index], color};
        index++;
    }
    return (FT_ERR_SUCCESS);
}

int32_t debug_bounds(ft_debug_lines &batch, ft_render_rect box, uint32_t color) noexcept
{
    if (box.width <= 0 || box.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (box.x > INT32_MAX - box.width || box.y > INT32_MAX - box.height)
        return (FT_ERR_OUT_OF_RANGE);
    int32_t right = box.x + box.width;
    int32_t bottom = box.y + box.height;
    ft_render_point corners[] = {{box.x,box.y}, {right,box.y}, {right,bottom},
        {box.x,bottom}, {box.x,box.y}};
    return (debug_path(batch, corners, 5, color));
}
