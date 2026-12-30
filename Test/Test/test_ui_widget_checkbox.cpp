#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Widget/widget.hpp"

FT_TEST(test_ui_widget_checkbox_click)
{
    ft_ui_checkbox item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT(!changed && !item.checked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_RELEASE}, changed));
    FT_ASSERT(changed && item.checked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_RELEASE}, changed));
    FT_ASSERT(!changed && item.checked);
    return (1);
}

FT_TEST(test_ui_widget_checkbox_focus)
{
    ft_ui_checkbox item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_FOCUS}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_ACTIVATE}, changed));
    FT_ASSERT(item.checked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_ACTIVATE}, changed));
    FT_ASSERT(!item.checked);
    return (1);
}

FT_TEST(test_ui_widget_checkbox_disable)
{
    ft_ui_checkbox item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_DISABLE}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_ENABLE}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_RELEASE}, changed));
    FT_ASSERT(!changed && !item.checked);
    return (1);
}

FT_TEST(test_ui_widget_checkbox_cancel)
{
    ft_ui_checkbox item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_CANCEL}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_RELEASE}, changed));
    FT_ASSERT(!item.checked);
    return (1);
}

FT_TEST(test_ui_widget_checkbox_outside)
{
    ft_ui_checkbox item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_checkbox_update(item, bounds, {FT_UI_RELEASE, {11, 0}}, changed));
    FT_ASSERT(!changed && !item.checked);
    return (1);
}
