#include "menu.hpp"

static uint32_t find_enabled(const ft_ui_button *items, uint32_t count,
    uint32_t start, ft_bool reverse) noexcept
{
    uint32_t checked = 0U;
    while (checked < count)
    {
        if (reverse)
        {
            if (start >= count || !start)
                start = count;
            --start;
        }
        else if (start >= count || start == count - 1U)
            start = 0U;
        else
            ++start;
        if (items[start].enabled)
            return (start);
        ++checked;
    }
    return (FT_UI_NO_FOCUS);
}

static void set_focus(ft_ui_button *items, uint32_t count, uint32_t focus,
    ft_bool release) noexcept
{
    uint32_t index = 0U;
    while (index < count)
    {
        items[index].focused = index == focus;
        if (release || !items[index].enabled)
            items[index].captured = FT_FALSE;
        ++index;
    }
    return ;
}

int32_t ui_menu_update(ft_ui_button *items, uint32_t count, uint32_t &focus,
    uint64_t pressed, ft_ui_menu_result &result) noexcept
{
    if (!items && count)
        return (FT_ERR_INVALID_ARGUMENT);
    result = {};
    const ft_bool previous = (pressed & FT_UI_PREVIOUS) != 0U;
    const ft_bool next = (pressed & FT_UI_NEXT) != 0U;
    const ft_bool back = (pressed & FT_UI_BACK) != 0U;
    const ft_bool moving = !back && previous != next;
    if (moving || focus >= count || !items[focus].enabled)
        focus = find_enabled(items, count, focus, moving && previous);
    set_focus(items, count, focus, moving || back);
    if (back)
        result.cancelled = FT_TRUE;
    else if ((pressed & FT_UI_ACCEPT) && focus != FT_UI_NO_FOCUS && !items[focus].captured)
        result.activated = focus;
    return (FT_ERR_SUCCESS);
}

int32_t ui_menu_pointer(ft_ui_button *items, const ft_ui_item *layout,
    uint32_t count, uint32_t &focus, ft_ui_event event, ft_ui_menu_result &result) noexcept
{
    if ((!items || !layout) && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (event.action != FT_UI_PRESS && event.action != FT_UI_RELEASE && event.action != FT_UI_MOVE)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t index = 0U;
    uint32_t target = FT_UI_NO_FOCUS;
    uint32_t capture = FT_UI_NO_FOCUS;
    while (index < count)
    {
        const ft_render_rect bounds = layout[index].bounds;
        if (bounds.width <= 0 || bounds.height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        if (items[index].enabled)
        {
            if (items[index].captured)
                capture = index;
            if (target == FT_UI_NO_FOCUS && ui_layout_contains(bounds, event.point))
                target = index;
        }
        ++index;
    }
    if (capture != FT_UI_NO_FOCUS)
        target = capture;
    if (target != FT_UI_NO_FOCUS)
        focus = target;
    else if (focus >= count || !items[focus].enabled)
        focus = find_enabled(items, count, focus, FT_FALSE);
    set_focus(items, count, focus, FT_FALSE);
    result = {};
    index = 0U;
    while (index < count)
    {
        if (index != target)
        {
            items[index].hovered = FT_FALSE;
            items[index].captured = FT_FALSE;
        }
        else
        {
            ft_bool activated = FT_FALSE;
            (void)ui_button_update(items[index], layout[index].bounds, event, activated);
            if (activated)
                result.activated = index;
        }
        ++index;
    }
    return (FT_ERR_SUCCESS);
}
