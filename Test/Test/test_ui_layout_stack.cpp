#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Layout/layout.hpp"

FT_TEST(test_ui_layout_stack_auto_exact_row_and_one_pixel_narrower)
{
    ft_ui_item items[2] = {};
    const ft_ui_stack style = {FT_UI_AUTO, {2, 1}, {8, 4}, 3};

    items[0].measured = {5, 2};
    items[1].measured = {2, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({7, 9, 21, 14}, style, items, 2U));
    FT_ASSERT_EQ(7, items[0].bounds.x);
    FT_ASSERT_EQ(13, items[0].bounds.y);
    FT_ASSERT_EQ(9, items[0].bounds.width);
    FT_ASSERT_EQ(5, items[0].bounds.height);
    FT_ASSERT_EQ(9, items[0].content_origin.x);
    FT_ASSERT_EQ(14, items[0].content_origin.y);
    FT_ASSERT_EQ(19, items[1].bounds.x);
    FT_ASSERT_EQ(22, items[1].content_origin.x);
    FT_ASSERT_EQ(14, items[1].content_origin.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({7, 9, 20, 14}, style, items, 2U));
    FT_ASSERT_EQ(12, items[0].bounds.x);
    FT_ASSERT_EQ(9, items[0].bounds.y);
    FT_ASSERT_EQ(12, items[1].bounds.x);
    FT_ASSERT_EQ(17, items[1].bounds.y);
    FT_ASSERT_EQ(15, items[1].content_origin.x);
    FT_ASSERT_EQ(18, items[1].content_origin.y);
    FT_ASSERT_EQ(2, items[1].measured.width);
    return (1);
}

FT_TEST(test_ui_layout_stack_fixed_direction_and_atomic_resize)
{
    ft_ui_item items[2] = {};
    ft_ui_stack style = {FT_UI_COLUMN, {}, {4, 3}, 1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({-5, -4, 10, 7}, style, items, 2U));
    FT_ASSERT_EQ(-2, items[0].bounds.x);
    FT_ASSERT_EQ(-4, items[0].bounds.y);
    FT_ASSERT_EQ(0, items[1].bounds.y);
    FT_ASSERT_EQ(4, items[1].bounds.width);
    FT_ASSERT_EQ(3, items[1].bounds.height);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({0, 0, 10, 6}, style, items, 2U));
    style.direction = FT_UI_ROW;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({0, 0, 8, 7}, style, items, 2U));
    style.direction = FT_UI_AUTO;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({0, 0, 8, 6}, style, items, 2U));
    items[1].measured.height = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack({0, 0, 9, 7}, style, items, 2U));
    FT_ASSERT_EQ(-2, items[0].bounds.x);
    FT_ASSERT_EQ(-4, items[0].bounds.y);
    FT_ASSERT_EQ(0, items[1].bounds.y);
    FT_ASSERT_EQ(0, items[1].content_origin.x);
    FT_ASSERT_EQ(1, items[1].content_origin.y);
    return (1);
}

FT_TEST(test_ui_layout_stack_invalid_parameters_and_empty_input)
{
    ft_ui_item item = {};
    const ft_render_rect region = {0, 0, 10, 10};
    const ft_ui_stack invalid[] = {
        {static_cast<ft_ui_direction>(3U), {}, {}, 0},
        {FT_UI_AUTO, {-1, 0}, {}, 0}, {FT_UI_AUTO, {0, -1}, {}, 0},
        {FT_UI_ROW, {}, {-1, 0}, 0}, {FT_UI_COLUMN, {}, {0, -1}, 0},
        {FT_UI_COLUMN, {}, {}, -1}
    };
    ft_size_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({}, {}, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack(region, {}, nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack(region, {}, &item, 1U));
    item.measured = {1, 1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack({0, 0, -1, 1}, {}, &item, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack({0, 0, 1, -1}, {}, &item, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({}, {}, &item, 1U));
    while (index < sizeof(invalid) / sizeof(invalid[0]))
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack(region, invalid[index], &item, 1U));
        ++index;
    }
    item.measured.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_stack(region, {}, &item, 1U));
    return (1);
}

FT_TEST(test_ui_layout_stack_large_coordinates_and_extents)
{
    ft_ui_item items[2] = {};
    const ft_render_rect region = {1, 1, INT32_MAX, INT32_MAX};
    ft_ui_stack style = {};

    items[0].measured = {1, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({INT32_MAX, INT32_MIN, 1, 1}, style, items, 1U));
    FT_ASSERT_EQ(INT32_MAX, items[0].content_origin.x);
    FT_ASSERT_EQ(INT32_MIN, items[0].content_origin.y);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({2, 0, INT32_MAX, 1}, style, items, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack({0, 2, 1, INT32_MAX}, style, items, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack(region, style, items, UINT64_MAX));
    style.padding = {INT32_MAX / 2, INT32_MAX / 2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack(region, style, items, 1U));
    FT_ASSERT_EQ(INT32_MAX, items[0].bounds.width);
    FT_ASSERT_EQ(INT32_MAX, items[0].bounds.height);
    ++style.padding.width;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack(region, style, items, 1U));
    style.padding = {0, INT32_MAX};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack(region, style, items, 1U));
    style.padding = {};
    style.gap = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_stack(region, style, items, 2U));
    return (1);
}
