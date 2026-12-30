#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Menu/menu.hpp"

FT_TEST(test_ui_menu_pointer_select)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {10, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {10, 0}}, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_drag_cancel)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {10, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_MOVE, {20, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {20, 0}}, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_drag_return)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {10, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_MOVE, {20, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {10, 0}}, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(1U, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_hover)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_MOVE, {10, 0}}, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_release_only)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {20, 0}}, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_outside)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {30, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {20, 0}}, result));
    FT_ASSERT_EQ(2U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_disable)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    items[1].enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {10, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {10, 0}}, result));
    FT_ASSERT_EQ(0U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_cancel)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_PRESS, {10, 0}}, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_update(items, 3U, focus, FT_UI_BACK, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_menu_pointer(items, layout, 3U, focus,
        {FT_UI_RELEASE, {10, 0}}, result));
    FT_ASSERT_EQ(1U, focus);
    FT_ASSERT_EQ(FT_UI_NO_FOCUS, result.activated);
    return (1);
}

FT_TEST(test_ui_menu_pointer_invalid)
{
    ft_ui_button items[3] = {};
    uint32_t focus = 0U;
    ft_ui_menu_result result;
    ft_ui_item layout[3] = {};
    layout[0].bounds = {0, 0, 10, 10};
    layout[1].bounds = {10, 0, 10, 10};
    layout[2].bounds = {20, 0, 10, 10};

    layout[2].bounds.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_menu_pointer(items, layout, 3U, focus, {FT_UI_PRESS}, result));
    FT_ASSERT(!items[0].captured);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_menu_pointer(items, layout, 3U, focus, {FT_UI_ENABLE}, result));
    return (1);
}
