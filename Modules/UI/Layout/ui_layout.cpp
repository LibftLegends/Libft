#include "layout.hpp"

static int32_t measure_cells(const ft_ui_item *items, ft_size_t count,
    ft_ui_stack style, ft_render_size &cell) noexcept
{
    cell = style.minimum;
    ft_size_t index = 0U;

    while (index < count)
    {
        const ft_render_size measured = items[index].measured;
        const int64_t width = measured.width + 2 * static_cast<int64_t>(style.padding.width);
        const int64_t height = measured.height + 2 * static_cast<int64_t>(style.padding.height);

        if (measured.width < 0 || measured.height < 0)
            return (FT_ERR_INVALID_ARGUMENT);
        if (width > INT32_MAX || height > INT32_MAX)
            return (FT_ERR_OUT_OF_RANGE);
        if (width > cell.width)
            cell.width = static_cast<int32_t>(width);
        if (height > cell.height)
            cell.height = static_cast<int32_t>(height);
        ++index;
    }
    if (cell.width == 0 || cell.height == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_SUCCESS);
}

int32_t ui_layout_stack(ft_render_rect region, ft_ui_stack style,
    ft_ui_item *items, ft_size_t count) noexcept
{
    if (region.width < 0 || region.height < 0 || style.direction > FT_UI_COLUMN
        || style.gap < 0 || style.padding.width < 0 || style.padding.height < 0
        || style.minimum.width < 0 || style.minimum.height < 0
        || (items == nullptr && count != 0U))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count == 0U)
        return (FT_ERR_SUCCESS);
    if (count > INT32_MAX || count > PTRDIFF_MAX / sizeof(ft_ui_item)
        || static_cast<int64_t>(region.x) + region.width - 1 > INT32_MAX
        || static_cast<int64_t>(region.y) + region.height - 1 > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    ft_render_size cell = {};
    const int32_t status = measure_cells(items, count, style, cell);

    if (status != FT_ERR_SUCCESS)
        return (status);
    const int64_t cells = static_cast<int64_t>(count);
    const int64_t gaps = (cells - 1) * style.gap;
    const int64_t row_width = cells * cell.width + gaps;
    const ft_bool row = style.direction == FT_UI_ROW
        || (style.direction == FT_UI_AUTO && row_width <= region.width);
    int64_t width = cell.width;
    int64_t height = cell.height;

    if (row)
        width = row_width;
    else
        height = cells * cell.height + gaps;
    if (width > region.width || height > region.height)
        return (FT_ERR_OUT_OF_RANGE);
    int64_t left = region.x + (region.width - width) / 2;
    int64_t top = region.y + (region.height - height) / 2;
    ft_size_t index = 0U;

    while (index < count)
    {
        ft_ui_item &item = items[index];

        item.bounds = {static_cast<int32_t>(left), static_cast<int32_t>(top),
            cell.width, cell.height};
        item.content_origin = {item.bounds.x + (cell.width - item.measured.width) / 2,
            item.bounds.y + (cell.height - item.measured.height) / 2};
        if (row)
            left += static_cast<int64_t>(cell.width) + style.gap;
        else
            top += static_cast<int64_t>(cell.height) + style.gap;
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

ft_bool ui_layout_contains(ft_render_rect bounds, ft_render_point point) noexcept
{
    return (point.x >= bounds.x && point.y >= bounds.y
        && static_cast<int64_t>(point.x) - bounds.x < bounds.width
        && static_cast<int64_t>(point.y) - bounds.y < bounds.height);
}

int32_t ui_layout_hit(const ft_renderer &renderer, ft_render_point window_point,
    const ft_ui_item *items, ft_size_t count, ft_size_t &index) noexcept
{
    ft_render_point point = {};
    const int32_t status = renderer.window_to_canvas(window_point, point);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (items == nullptr && count != 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_ui_item))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t candidate = 0U;

    while (candidate < count)
    {
        if (ui_layout_contains(items[candidate].bounds, point))
        {
            index = candidate;
            return (FT_ERR_SUCCESS);
        }
        ++candidate;
    }
    return (FT_ERR_NOT_FOUND);
}
