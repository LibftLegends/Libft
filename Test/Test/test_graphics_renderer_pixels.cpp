#include "test_graphics_renderer_helpers.hpp"

FT_TEST(test_graphics_renderer_clip_negative_origins_and_extreme_edges)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({-1, -2, 3, 3}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({2, 1, INT32_MAX, INT32_MAX}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({INT32_MIN, 0, INT32_MAX, 3}, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({INT32_MAX, 0, INT32_MAX, 3}, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    const uint32_t expected[] = {1U, 1U, 0U, 0U, 0U, 0U, 2U, 2U, 0U, 0U, 2U, 2U};
    uint32_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(expected[index], frame.pixels[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_renderer_empty_and_invalid_rectangles)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(6U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.fill({0, 0, -1, 3}, 9U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.fill({0, 0, 4, -1}, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 1, 0, 3}, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 1, 3, 0}, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(6U, frame.pixels[5]);
    return (1);
}

FT_TEST(test_graphics_renderer_window_edges_reject_outside_without_overwriting)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    ft_render_point point = {11, 12};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({-1, 0}, point));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({0, -1}, point));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({4, 0}, point));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({0, 3}, point));
    FT_ASSERT_EQ(11, point.x);
    FT_ASSERT_EQ(12, point.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({3, 2}, point));
    FT_ASSERT_EQ(3, point.x);
    FT_ASSERT_EQ(2, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_viewport_wide)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{4, 3}, {11, 6}, {11, 6}};
    ft_render_frame frame = {};
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 0, 4, 3}, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1, frame.layout.viewport.x);
    FT_ASSERT_EQ(0, frame.layout.viewport.y);
    FT_ASSERT_EQ(8, frame.layout.viewport.width);
    FT_ASSERT_EQ(6, frame.layout.viewport.height);
    FT_ASSERT_EQ(5U, frame.pixels[1]);
    FT_ASSERT_EQ(3U, frame.pixels[65]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({10, 5}, point));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({1, 0}, point));
    FT_ASSERT_EQ(0, point.x);
    FT_ASSERT_EQ(0, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_viewport_tall)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{4, 3}, {8, 11}, {8, 11}};
    ft_render_frame frame = {};
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 0, 4, 3}, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0, frame.layout.viewport.x);
    FT_ASSERT_EQ(2, frame.layout.viewport.y);
    FT_ASSERT_EQ(8, frame.layout.viewport.width);
    FT_ASSERT_EQ(6, frame.layout.viewport.height);
    FT_ASSERT_EQ(5U, frame.pixels[16]);
    FT_ASSERT_EQ(3U, frame.pixels[87]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({7, 10}, point));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({0, 2}, point));
    FT_ASSERT_EQ(0, point.x);
    FT_ASSERT_EQ(0, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_viewport_single_column)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{4, 3}, {1, 12}, {1, 12}};
    ft_render_frame frame = {};
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 0, 4, 3}, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0, frame.layout.viewport.x);
    FT_ASSERT_EQ(5, frame.layout.viewport.y);
    FT_ASSERT_EQ(1, frame.layout.viewport.width);
    FT_ASSERT_EQ(1, frame.layout.viewport.height);
    FT_ASSERT_EQ(5U, frame.pixels[5]);
    FT_ASSERT_EQ(3U, frame.pixels[11]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({0, 11}, point));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({0, 5}, point));
    FT_ASSERT_EQ(0, point.x);
    FT_ASSERT_EQ(0, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_viewport_single_row)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{4, 3}, {12, 1}, {12, 1}};
    ft_render_frame frame = {};
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 0, 4, 3}, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(5, frame.layout.viewport.x);
    FT_ASSERT_EQ(0, frame.layout.viewport.y);
    FT_ASSERT_EQ(1, frame.layout.viewport.width);
    FT_ASSERT_EQ(1, frame.layout.viewport.height);
    FT_ASSERT_EQ(5U, frame.pixels[5]);
    FT_ASSERT_EQ(3U, frame.pixels[11]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({11, 0}, point));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({5, 0}, point));
    FT_ASSERT_EQ(0, point.x);
    FT_ASSERT_EQ(0, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_viewport_fractional)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{4, 3}, {7, 5}, {7, 5}};
    ft_render_frame frame = {};
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 0, 4, 3}, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0, frame.layout.viewport.x);
    FT_ASSERT_EQ(0, frame.layout.viewport.y);
    FT_ASSERT_EQ(6, frame.layout.viewport.width);
    FT_ASSERT_EQ(5, frame.layout.viewport.height);
    FT_ASSERT_EQ(5U, frame.pixels[0]);
    FT_ASSERT_EQ(3U, frame.pixels[34]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({6, 4}, point));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({0, 0}, point));
    FT_ASSERT_EQ(0, point.x);
    FT_ASSERT_EQ(0, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_scaled_adjacent_tiles_match_every_pointer)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{5, 3}, {13, 9}, {21, 14}};
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U, 99U));
    int32_t index = 0;

    while (index < 15)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({index % 5, index / 5, 1, 1},
            static_cast<uint32_t>(index + 1)));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    index = 0;
    while (index < 117)
    {
        ft_render_point point = {index % 13, index / 13};
        const int32_t pixel = (point.y * 14 / 9) * 21 + point.x * 21 / 13;

        if (point.y == 0)
        {
            FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas(point, point));
            FT_ASSERT_EQ(99U, frame.pixels[pixel]);
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas(point, point));
            FT_ASSERT_EQ(static_cast<uint32_t>(1 + point.y * 5 + point.x), frame.pixels[pixel]);
        }
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_renderer_ultrawide_canvas_retains_one_pixel_row)
{
    ft_renderer renderer;
    ft_render_point point = {};
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{INT32_MAX, 1}, {3, 3}, {3, 3}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(3U, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, INT32_MAX, 1}, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1, frame.layout.viewport.height);
    FT_ASSERT_EQ(3U, frame.pixels[3]);
    FT_ASSERT_EQ(4U, frame.pixels[5]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({2, 1}, point));
    FT_ASSERT_EQ(1431655764, point.x);
    return (1);
}

FT_TEST(test_graphics_renderer_ultratall_canvas_retains_one_pixel_column)
{
    ft_renderer renderer;
    ft_render_point point = {};
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{1, INT32_MAX}, {3, 3}, {3, 3}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(6U, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 1, 1, INT32_MAX}, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1, frame.layout.viewport.width);
    FT_ASSERT_EQ(6U, frame.pixels[1]);
    FT_ASSERT_EQ(8U, frame.pixels[7]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({1, 2}, point));
    FT_ASSERT_EQ(1431655764, point.y);
    return (1);
}

FT_TEST(test_graphics_renderer_dpi_change_recomputes_pointer_and_viewport)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_render_point point = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 3}, {4, 3}, {12, 9}}));
    FT_ASSERT_EQ(12, renderer.layout().viewport.width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({3, 2}, point));
    FT_ASSERT_EQ(3, point.x);
    FT_ASSERT_EQ(2, point.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 3}, {12, 9}, {12, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({3, 2}, point));
    FT_ASSERT_EQ(1, point.x);
    FT_ASSERT_EQ(0, point.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{12, 9}, {12, 9}, {12, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({3, 2}, point));
    FT_ASSERT_EQ(3, point.x);
    FT_ASSERT_EQ(2, point.y);
    return (1);
}
