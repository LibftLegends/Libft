#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Layout/layout.hpp"

FT_TEST(test_ui_layout_contains_half_open_and_extreme_edges)
{
    const ft_render_rect bounds = {-2, -3, 5, 6};

    FT_ASSERT(ui_layout_contains(bounds, {-2, -3}));
    FT_ASSERT(ui_layout_contains(bounds, {2, 2}));
    FT_ASSERT(!ui_layout_contains(bounds, {3, 2}));
    FT_ASSERT(!ui_layout_contains(bounds, {2, 3}));
    FT_ASSERT(!ui_layout_contains(bounds, {-3, 0}));
    FT_ASSERT(!ui_layout_contains(bounds, {0, -4}));
    FT_ASSERT(!ui_layout_contains({}, {}));
    FT_ASSERT(!ui_layout_contains({0, 0, 1, -1}, {}));
    FT_ASSERT(!ui_layout_contains({INT32_MIN, 0, INT32_MAX, 1}, {INT32_MAX, 0}));
    FT_ASSERT(ui_layout_contains({INT32_MAX, 0, 1, 1}, {INT32_MAX, 0}));
    return (1);
}

FT_TEST(test_ui_layout_hit_dpi_letterboxing_gap_and_touching_edges)
{
    ft_renderer renderer;
    ft_ui_item items[2] = {};
    ft_ui_stack style = {FT_UI_ROW, {}, {4, 4}, 2};
    ft_size_t index = 99U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{10, 4}, {20, 12}, {40, 24}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({0, 0, 10, 4}, style, items, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_hit(renderer, {0, 1}, items, 2U, index));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_hit(renderer, {0, 10}, items, 2U, index));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_hit(renderer, {-1, 2}, items, 2U, index));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_layout_hit(renderer, {8, 2}, items, 2U, index));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_layout_hit(renderer, {11, 9}, items, 2U, index));
    FT_ASSERT_EQ(99U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {0, 2}, items, 2U, index));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {7, 9}, items, 2U, index));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {12, 2}, items, 2U, index));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {19, 9}, items, 2U, index));
    FT_ASSERT_EQ(1U, index);
    style.gap = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({0, 0, 10, 4}, style, items, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {9, 2}, items, 2U, index));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {10, 2}, items, 2U, index));
    FT_ASSERT_EQ(1U, index);
    return (1);
}

FT_TEST(test_ui_layout_hit_bad_input_overlap_and_suspension)
{
    ft_renderer renderer;
    ft_ui_item items[2] = {};
    ft_size_t index = 71U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{8, 8}, {}, {}}));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ui_layout_hit(renderer, {}, items, 2U, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{8, 8}, {8, 8}, {8, 8}}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_layout_hit(renderer, {}, nullptr, 1U, index));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_layout_hit(renderer, {}, nullptr, 0U, index));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_layout_hit(renderer, {}, items, UINT64_MAX, index));
    FT_ASSERT_EQ(71U, index);
    items[0].bounds = {0, 0, 4, 4};
    items[1].bounds = {2, 2, 4, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {3, 3}, items, 2U, index));
    FT_ASSERT_EQ(0U, index);
    return (1);
}

static void hit_fresh(ft_renderer &renderer)
{
    ft_size_t index = 0U;

    (void)ui_layout_hit(renderer, {}, nullptr, 0U, index);
    return ;
}

static void hit_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize({{1, 1}, {}, {}}) != FT_ERR_SUCCESS
        || renderer.destroy() != FT_ERR_SUCCESS)
        return ;
    hit_fresh(renderer);
    return ;
}

FT_TEST(test_ui_layout_hit_renderer_lifecycle)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(hit_fresh));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(hit_destroyed));
    return (1);
}
