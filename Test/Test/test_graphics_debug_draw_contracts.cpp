#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/DebugDraw/debug_draw.hpp"

FT_TEST(test_graphics_debug_draw_additional_boundaries)
{
    ft_debug_lines batch{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_bounds(batch,{},0));
    return (1);
}

FT_TEST(test_graphics_debug_draw_box)
{
    ft_debug_line lines[4]{};
    ft_debug_lines batch{lines,0,4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debug_bounds(batch, {-2,-2,4,5}, 12));
    FT_ASSERT_EQ(4U, batch.count);
    FT_ASSERT_EQ(3, lines[1].to.y);
    FT_ASSERT_EQ(-2, lines[3].to.x);
    FT_ASSERT_EQ(FT_ERR_FULL, debug_bounds(batch, {0,0,1,1}, 0));
    FT_ASSERT_EQ(12U, lines[3].color);
    return (1);
}

FT_TEST(test_graphics_debug_draw_path)
{
    ft_debug_line line{};
    ft_debug_lines batch{&line,0,1};
    ft_render_point path[2]{{0,0},{1,1}};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, debug_bounds(batch, {INT32_MAX,0,1,1}, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_path(batch, path, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debug_path(batch, path, 2, 1));
    FT_ASSERT_EQ(1, line.to.x);
    return (1);
}
