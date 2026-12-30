#include "../../Modules/Engine/Input/input.hpp"
#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Menu/menu.hpp"

FT_TEST(test_ui_menu_navigation_forward)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 2U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_backward)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 1U, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(1, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_wrap)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 2U, result));
    FT_ASSERT_EQ(0U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(1, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_skip)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 0U;
    items[1].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 2U, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(1, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_skip_previous)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 0U;
    items[2].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 1U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_single)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    items[0].enabled = FT_FALSE;
    items[2].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 1U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_all_disabled)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    items[0].enabled = FT_FALSE;
    items[1].enabled = FT_FALSE;
    items[2].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 4U, result));
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_first_focus)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = FT_UI_NO_FOCUS;
    items[0].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 0U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_last_focus)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = FT_UI_NO_FOCUS;
    items[2].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 1U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_contradictory)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 3U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_activate)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 4U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_move_confirm)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 6U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_cancel_priority)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 15U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(1, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_stale_focus)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 91U;
    items[0].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 4U, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(1, items[1].focused);
    FT_ASSERT_EQ(0, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_irrelevant)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 32U, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(1, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_reconcile_disabled)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    focus = 1U;
    items[1].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, 0U, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(0, result.cancelled);
    FT_ASSERT_EQ(0, items[0].focused);
    FT_ASSERT_EQ(0, items[1].focused);
    FT_ASSERT_EQ(1, items[2].focused);
    return (1);
}

FT_TEST(test_ui_menu_navigation_invalid)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_menu_update(nullptr, 1U, focus, 1U, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 0U, focus, 4U, result));
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_navigation_capture)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    items[0].captured = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, FT_UI_ACCEPT, result));
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, FT_UI_BACK, result));
    FT_ASSERT(!items[0].captured);
    return (1);
}

FT_TEST(test_ui_menu_navigation_keyboard)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    ft_input input;
    const ft_input_control down = {FT_INPUT_KEYBOARD, 1U, 65U};
    const ft_input_control select = {FT_INPUT_KEYBOARD, 1U, 73U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(down, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(select, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({down, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({select, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, input.pending().pressed, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_navigation_controller)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;

    ft_input input;
    const ft_input_control down = {FT_INPUT_CONTROLLER, 1U, 65U};
    const ft_input_control select = {FT_INPUT_CONTROLLER, 1U, 73U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(down, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(select, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({down, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({select, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, input.pending().pressed, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    return (1);
}
