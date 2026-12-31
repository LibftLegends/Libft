#include "touch.hpp"

static ft_bool contains(const ft_render_rect &area, ft_render_point point) noexcept
{
    const int64_t x = static_cast<int64_t>(point.x) - area.x;
    const int64_t y = static_cast<int64_t>(point.y) - area.y;

    return (x >= 0 && x < area.width && y >= 0 && y < area.height);
}

int32_t input_touch_sample(ft_input &input, uint32_t instance,
    const ft_renderer &renderer, const ft_touch_contact *contacts,
    ft_size_t count, const ft_touch_region *regions, ft_size_t region_count) noexcept
{
    if ((!contacts && count) || (!regions && region_count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > FT_TOUCH_CONTACTS || region_count > FT_INPUT_BINDINGS)
        return (FT_ERR_OUT_OF_RANGE);
    ft_render_point points[FT_TOUCH_CONTACTS];
    ft_size_t inside = 0U;
    ft_size_t index = 0U;

    while (index < count)
    {
        ft_size_t previous = 0U;
        while (previous < index)
        {
            if (contacts[previous++].id == contacts[index].id)
                return (FT_ERR_INVALID_ARGUMENT);
        }
        const int32_t status = renderer.window_to_canvas(contacts[index++].window, points[inside]);

        if (status == FT_ERR_OUT_OF_RANGE)
            continue ;
        if (status != FT_ERR_SUCCESS)
            return (status);
        ++inside;
    }
    uint32_t codes[FT_INPUT_BINDINGS];
    ft_size_t active = 0U;

    index = 0U;
    while (index < region_count)
    {
        const ft_touch_region &region = regions[index++];
        if (region.canvas.width <= 0 || region.canvas.height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t point = 0U;
        while (point < inside && !contains(region.canvas, points[point]))
            ++point;
        if (point < inside)
            codes[active++] = region.code;
    }
    return (input.sample(FT_INPUT_TOUCH, instance, codes, active));
}
