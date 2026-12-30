#ifndef FT_UI_WIDGET_HPP
# define FT_UI_WIDGET_HPP

#include "../Layout/layout.hpp"

enum ft_ui_action : uint8_t
{
    FT_UI_MOVE, FT_UI_PRESS, FT_UI_RELEASE, FT_UI_FOCUS, FT_UI_BLUR,
    FT_UI_ACTIVATE, FT_UI_CANCEL, FT_UI_DISABLE, FT_UI_ENABLE
};

struct ft_ui_event
{
    ft_ui_action action;
    ft_render_point point = {};
};

struct ft_ui_button
{
    ft_bool enabled = FT_TRUE;
    ft_bool hovered = FT_FALSE;
    ft_bool focused = FT_FALSE;
    ft_bool captured = FT_FALSE;
};

int32_t ui_button_update(ft_ui_button &button, ft_render_rect bounds,
    ft_ui_event event, ft_bool &activated) noexcept;

struct ft_ui_checkbox
{
    ft_ui_button button;
    ft_bool checked = FT_FALSE;
};

struct ft_ui_slider
{
    ft_ui_button button;
    int32_t minimum = 0;
    int32_t maximum = 100;
    int32_t value = 0;
};

constexpr ft_size_t FT_UI_TEXT_CAPACITY = 256U;
struct ft_ui_text_field
{
    ft_ui_button button;
    char text[FT_UI_TEXT_CAPACITY] = {};
    ft_size_t length = 0U;
    ft_size_t cursor = 0U;
};

enum ft_ui_edit : uint8_t
{
    FT_UI_INSERT, FT_UI_BACKSPACE, FT_UI_DELETE, FT_UI_LEFT, FT_UI_RIGHT,
    FT_UI_HOME, FT_UI_END
};

int32_t ui_checkbox_update(ft_ui_checkbox &box, ft_render_rect bounds,
    ft_ui_event event, ft_bool &changed) noexcept;
int32_t ui_slider_update(ft_ui_slider &slider, ft_render_rect bounds,
    ft_ui_event event, ft_bool &changed) noexcept;
int32_t ui_slider_step(ft_ui_slider &slider, int32_t delta) noexcept;
int32_t ui_text_edit(ft_ui_text_field &field, ft_ui_edit edit, uint32_t scalar = 0U) noexcept;

#endif
