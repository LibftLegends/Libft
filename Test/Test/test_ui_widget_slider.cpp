#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Widget/widget.hpp"

FT_TEST(test_ui_widget_slider_minimum)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    item.value = 50;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT_EQ(0, item.value);
    FT_ASSERT(changed);
    return (1);
}

FT_TEST(test_ui_widget_slider_maximum)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS, {10, 5}}, changed));
    FT_ASSERT_EQ(100, item.value);
    FT_ASSERT(changed);
    return (1);
}

FT_TEST(test_ui_widget_slider_drag)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS, {5, 2}}, changed));
    FT_ASSERT_EQ(50, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_MOVE, {INT32_MIN, 20}}, changed));
    FT_ASSERT_EQ(0, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_RELEASE, {INT32_MAX, 20}}, changed));
    FT_ASSERT_EQ(100, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_MOVE}, changed));
    FT_ASSERT_EQ(100, item.value);
    return (1);
}

FT_TEST(test_ui_widget_slider_keyboard)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_MOVE}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_step(item, 10));
    FT_ASSERT_EQ(0, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_FOCUS}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_step(item, 10));
    FT_ASSERT_EQ(10, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_step(item, INT32_MAX));
    FT_ASSERT_EQ(100, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_step(item, INT32_MIN));
    FT_ASSERT_EQ(0, item.value);
    return (1);
}

FT_TEST(test_ui_widget_slider_cancel)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS, {5, 0}}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_CANCEL}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_RELEASE}, changed));
    FT_ASSERT_EQ(50, item.value);
    return (1);
}

FT_TEST(test_ui_widget_slider_extremes)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    item.minimum = INT32_MIN;
    item.maximum = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS, {5, 1}}, changed));
    FT_ASSERT_EQ(0, item.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_MOVE, {10, 2}}, changed));
    FT_ASSERT_EQ(INT32_MAX, item.value);
    return (1);
}

FT_TEST(test_ui_widget_slider_invalid)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    item.maximum = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_slider_update(item, bounds, {FT_UI_PRESS}, changed));
    FT_ASSERT(!item.button.captured);
    return (1);
}

FT_TEST(test_ui_widget_slider_width)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_FOCUS}, changed));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_slider_update(item, {0, 0, 1, 1}, {FT_UI_PRESS}, changed));
    FT_ASSERT(item.button.focused);
    return (1);
}

FT_TEST(test_ui_widget_slider_disabled)
{
    ft_ui_slider item;
    ft_bool changed = FT_FALSE;
    const ft_render_rect bounds = {0, 0, 11, 6};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_DISABLE}, changed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_slider_update(item, bounds, {FT_UI_PRESS, {5, 2}}, changed));
    FT_ASSERT_EQ(0, item.value);
    return (1);
}
