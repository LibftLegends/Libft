#include "test_graphics_renderer_helpers.hpp"

FT_TEST(test_graphics_renderer_destroy_fresh_cancel_and_restart)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT(renderer._storage == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_allocation_failure_and_retry)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = renderer.initialize(TEST_SURFACE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT(renderer._storage == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    return (1);
}

FT_TEST(test_graphics_renderer_scope_exit_releases_pending_pixels)
{
    ft_size_t before = 0U;
    ft_size_t freed = 0U;
    ft_size_t after = 0U;
    ft_size_t released = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &freed));
    {
        ft_renderer renderer;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(3U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(4U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &released));
    FT_ASSERT(after > before);
    FT_ASSERT_EQ(after - before, released - freed);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_zero_canvas)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.canvas = {0, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_negative_canvas)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.canvas = {1, -1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_zero_window_axis)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.window = {4, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_negative_window)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.window = {-1, 3};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_zero_framebuffer_axis)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.framebuffer = {0, 1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_negative_framebuffer)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.framebuffer = {3, -1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}

FT_TEST(test_graphics_renderer_reject_area_overflow)
{
    ft_renderer renderer;
    ft_render_surface surface = TEST_SURFACE;

    surface.framebuffer = {INT32_MAX, INT32_MAX};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, renderer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.resize(surface));
    FT_ASSERT_EQ(4, renderer.layout().viewport.width);
    return (1);
}
