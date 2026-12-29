#include "test_graphics_renderer_helpers.hpp"

FT_TEST(test_graphics_renderer_capability_negotiation)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_RENDER_FILL | FT_RENDER_READBACK, renderer.capabilities());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.require(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.require(FT_RENDER_FILL | FT_RENDER_READBACK));
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, renderer.require(FT_RENDER_PRESENT));
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, renderer.require(UINT32_MAX));
    return (1);
}

FT_TEST(test_graphics_renderer_idle_rejects_unpaired_commands)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    ft_render_frame frame = {};

    frame.number = 71U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.fill({0, 0, 1, 1}, 4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.cancel());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(71U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_pending_cancel_and_commit)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    const uint32_t *original = frame.pixels;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(11U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.begin(14U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.resize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT(frame.pixels == original);
    FT_ASSERT_EQ(7U, frame.pixels[11]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1U, frame.number);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.number);
    FT_ASSERT_EQ(12U, frame.pixels[0]);
    FT_ASSERT(frame.pixels != original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(13U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT(frame.pixels == original);
    FT_ASSERT_EQ(13U, frame.pixels[11]);
    return (1);
}

FT_TEST(test_graphics_renderer_resize_failure_preserves_front_and_retry)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    const ft_render_surface larger = {{4, 3}, {8, 6}, {16, 12}};
    const uint32_t *original = frame.pixels;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t unchanged = renderer.resize(TEST_SURFACE);
    const int32_t failure = renderer.resize(larger);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unchanged);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT(frame.pixels == original);
    FT_ASSERT_EQ(7U, frame.pixels[11]);
    FT_ASSERT_EQ(4, frame.layout.viewport.width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(larger));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.number);
    FT_ASSERT_EQ(8U, frame.pixels[191]);
    return (1);
}

FT_TEST(test_graphics_renderer_frame_counter_cannot_wrap)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    ft_render_frame frame = {};

    renderer._number = UINT64_MAX - 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.begin(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(UINT64_MAX, frame.number);
    FT_ASSERT_EQ(3U, frame.pixels[0]);
    return (1);
}

FT_TEST(test_graphics_renderer_suspend_and_restore_window)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_render_surface surface = TEST_SURFACE;
    ft_render_point point = {9, 8};

    surface.window = {0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(surface));
    FT_ASSERT_EQ(0, renderer.layout().viewport.width);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.window_to_canvas({0, 0}, point));
    FT_ASSERT_EQ(9, point.x);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.begin(4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_suspend_and_restore_framebuffer)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_render_surface surface = TEST_SURFACE;
    ft_render_point point = {9, 8};

    surface.framebuffer = {0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(surface));
    FT_ASSERT_EQ(0, renderer.layout().viewport.width);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.window_to_canvas({0, 0}, point));
    FT_ASSERT_EQ(9, point.x);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.begin(4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.number);
    return (1);
}
