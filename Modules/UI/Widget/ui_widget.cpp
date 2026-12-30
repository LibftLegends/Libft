#include "widget.hpp"
#include "../../Core/Basic/utf8.hpp"
#include <cstring>

int32_t ui_button_update(ft_ui_button &button, ft_render_rect bounds,
    ft_ui_event event, ft_bool &activated) noexcept
{
    if (bounds.width <= 0 || bounds.height <= 0 || event.action > FT_UI_ENABLE)
        return (FT_ERR_INVALID_ARGUMENT);
    activated = FT_FALSE;
    if (event.action == FT_UI_DISABLE)
        button = {FT_FALSE};
    else if (event.action == FT_UI_ENABLE)
        button.enabled = FT_TRUE;
    else if (!button.enabled)
        return (FT_ERR_SUCCESS);
    else if (event.action == FT_UI_BLUR)
        button = {};
    else if (event.action == FT_UI_FOCUS)
        button.focused = FT_TRUE;
    else if (event.action == FT_UI_CANCEL)
        button.captured = FT_FALSE;
    else if (event.action == FT_UI_ACTIVATE)
        activated = button.focused && !button.captured;
    else
    {
        button.hovered = ui_layout_contains(bounds, event.point);
        if (event.action == FT_UI_PRESS && !button.captured)
        {
            button.focused = button.hovered;
            button.captured = button.hovered;
        }
        if (event.action == FT_UI_RELEASE)
        {
            activated = button.captured && button.hovered;
            button.captured = FT_FALSE;
        }
    }
    return (FT_ERR_SUCCESS);
}

int32_t ui_checkbox_update(ft_ui_checkbox &box, ft_render_rect bounds,
    ft_ui_event event, ft_bool &changed) noexcept
{
    const int32_t status = ui_button_update(box.button, bounds, event, changed);

    if (status == FT_ERR_SUCCESS && changed)
        box.checked = !box.checked;
    return (status);
}

static ft_bool valid_slider(const ft_ui_slider &slider) noexcept
{
    return (slider.minimum < slider.maximum && slider.value >= slider.minimum
        && slider.value <= slider.maximum);
}

int32_t ui_slider_step(ft_ui_slider &slider, int32_t delta) noexcept
{
    if (!valid_slider(slider))
        return (FT_ERR_INVALID_ARGUMENT);
    if (!slider.button.enabled || !slider.button.focused)
        return (FT_ERR_SUCCESS);
    int64_t next = static_cast<int64_t>(slider.value) + delta;
    if (next > slider.maximum)
        next = slider.maximum;
    if (next < slider.minimum)
        next = slider.minimum;
    slider.value = static_cast<int32_t>(next);
    return (FT_ERR_SUCCESS);
}

int32_t ui_slider_update(ft_ui_slider &slider, ft_render_rect bounds,
    ft_ui_event event, ft_bool &changed) noexcept
{
    if (bounds.width < 2 || !valid_slider(slider))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_bool held = slider.button.captured;
    ft_bool activated = FT_FALSE;
    const int32_t status = ui_button_update(slider.button, bounds, event, activated);
    if (status != FT_ERR_SUCCESS)
        return (status);
    changed = FT_FALSE;
    if ((slider.button.captured && (event.action == FT_UI_PRESS || event.action == FT_UI_MOVE))
        || (held && event.action == FT_UI_RELEASE))
    {
        const int64_t width = bounds.width - 1;
        const int64_t span = static_cast<int64_t>(slider.maximum) - slider.minimum;
        int64_t offset = static_cast<int64_t>(event.point.x) - bounds.x;
        if (offset < 0)
            offset = 0;
        if (offset > width)
            offset = width;
        const int64_t next = slider.minimum + (span * offset + width / 2) / width;
        changed = next != slider.value;
        slider.value = static_cast<int32_t>(next);
    }
    return (FT_ERR_SUCCESS);
}

static int32_t text_neighbors(const ft_ui_text_field &field, ft_size_t &previous,
    ft_size_t &next) noexcept
{
    if (field.length >= FT_UI_TEXT_CAPACITY || field.cursor > field.length
        || field.text[field.length] != 0)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;
    while (index < field.length)
    {
        const ft_size_t start = index;
        uint32_t scalar = 0U;
        const int32_t status = ft_utf8_next(field.text, field.length, &index, &scalar, nullptr);
        if (status != FT_ERR_SUCCESS || scalar < 32U || scalar == 127U
            || (start < field.cursor && index > field.cursor))
            return (FT_ERR_INVALID_ARGUMENT);
        if (index == field.cursor)
            previous = start;
        if (start == field.cursor)
            next = index;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ui_text_edit(ft_ui_text_field &field, ft_ui_edit edit, uint32_t scalar) noexcept
{
    ft_size_t previous = field.cursor;
    ft_size_t next = field.cursor;
    if (edit > FT_UI_END || text_neighbors(field, previous, next) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!field.button.enabled || !field.button.focused)
        return (FT_ERR_SUCCESS);
    if (edit == FT_UI_INSERT)
    {
        char bytes[5] = {};
        ft_size_t size = 0U;
        if (scalar < 32U || scalar == 127U || scalar > 0x10FFFFU
            || (scalar >= 0xD800U && scalar <= 0xDFFFU)
            || ft_utf8_encode(scalar, bytes, sizeof(bytes), &size) != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_ARGUMENT);
        if (field.length + size >= FT_UI_TEXT_CAPACITY)
            return (FT_ERR_FULL);
        std::memmove(field.text + field.cursor + size, field.text + field.cursor,
            field.length - field.cursor + 1U);
        std::memcpy(field.text + field.cursor, bytes, size);
        field.cursor += size;
        field.length += size;
    }
    else if (edit == FT_UI_BACKSPACE || edit == FT_UI_DELETE)
    {
        if (edit == FT_UI_BACKSPACE)
            next = field.cursor;
        else
            previous = field.cursor;
        std::memmove(field.text + previous, field.text + next, field.length - next + 1U);
        field.cursor = previous;
        field.length -= next - previous;
    }
    else if (edit == FT_UI_HOME)
        field.cursor = 0U;
    else if (edit == FT_UI_END)
        field.cursor = field.length;
    else if (edit == FT_UI_LEFT)
        field.cursor = previous;
    else
        field.cursor = next;
    return (FT_ERR_SUCCESS);
}
