#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Widget/widget.hpp"

FT_TEST(test_ui_widget_button_click)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(1, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_release_only)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_outside_press)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {15, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_drag_off)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_MOVE, {15, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {15, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_drag_back)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_MOVE, {15, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_MOVE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(1, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_cancel)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_CANCEL, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_blur)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_BLUR, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_disable)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_DISABLE, {5, 5}}, hit));
    FT_ASSERT_EQ(0, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_disabled_press)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_DISABLE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_FOCUS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ACTIVATE, {5, 5}}, hit));
    FT_ASSERT_EQ(0, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_enable_resets)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_DISABLE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ENABLE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_keyboard)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_FOCUS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ACTIVATE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(1, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_keyboard_requires_focus)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_MOVE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ACTIVATE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_keyboard_during_capture)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ACTIVATE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(1, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_double_release)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_outside_focus_loss)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_FOCUS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {15, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(0, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_hover_capture)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_MOVE, {15, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(0, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(1, button.captured);
    FT_ASSERT_EQ(0, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_cancel_keeps_focus)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_CANCEL, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_ACTIVATE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(1, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_repeated_press)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {5, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_PRESS, {15, 5}}, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_button_update(button, bounds, {FT_UI_RELEASE, {5, 5}}, hit));
    FT_ASSERT_EQ(1, button.enabled);
    FT_ASSERT_EQ(1, button.hovered);
    FT_ASSERT_EQ(1, button.focused);
    FT_ASSERT_EQ(0, button.captured);
    FT_ASSERT_EQ(1, hit);
    return (1);
}

FT_TEST(test_ui_widget_button_invalid)
{
    ft_ui_button button;
    ft_bool hit = FT_FALSE;
    const ft_render_rect bounds = {5, 5, 10, 10};

    button.captured = FT_TRUE;
    hit = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_button_update(button, {}, {FT_UI_RELEASE}, hit));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_button_update(button, bounds, {static_cast<ft_ui_action>(99)}, hit));
    FT_ASSERT(hit && button.captured);
    return (1);
}
