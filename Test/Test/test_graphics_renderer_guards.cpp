#include "test_graphics_renderer_helpers.hpp"

static void begin_fresh(ft_renderer &renderer)
{
    (void)renderer.begin(0U);
    return ;
}

FT_TEST(test_graphics_renderer_begin_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        begin_fresh));
    return (1);
}

static void begin_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.begin(0U);
    return ;
}

FT_TEST(test_graphics_renderer_begin_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        begin_destroyed));
    return (1);
}

static void fill_fresh(ft_renderer &renderer)
{
    (void)renderer.fill({}, 0U);
    return ;
}

FT_TEST(test_graphics_renderer_fill_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        fill_fresh));
    return (1);
}

static void fill_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.fill({}, 0U);
    return ;
}

FT_TEST(test_graphics_renderer_fill_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        fill_destroyed));
    return (1);
}

static void resize_fresh(ft_renderer &renderer)
{
    (void)renderer.resize(TEST_SURFACE);
    return ;
}

FT_TEST(test_graphics_renderer_resize_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        resize_fresh));
    return (1);
}

static void resize_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.resize(TEST_SURFACE);
    return ;
}

FT_TEST(test_graphics_renderer_resize_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        resize_destroyed));
    return (1);
}

static void layout_fresh(ft_renderer &renderer)
{
    (void)renderer.layout();
    return ;
}

FT_TEST(test_graphics_renderer_layout_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        layout_fresh));
    return (1);
}

static void layout_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.layout();
    return ;
}

FT_TEST(test_graphics_renderer_layout_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        layout_destroyed));
    return (1);
}

static void capabilities_fresh(ft_renderer &renderer)
{
    (void)renderer.capabilities();
    return ;
}

FT_TEST(test_graphics_renderer_capabilities_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        capabilities_fresh));
    return (1);
}

static void capabilities_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.capabilities();
    return ;
}

FT_TEST(test_graphics_renderer_capabilities_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        capabilities_destroyed));
    return (1);
}

static void require_fresh(ft_renderer &renderer)
{
    (void)renderer.require(0U);
    return ;
}

FT_TEST(test_graphics_renderer_require_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        require_fresh));
    return (1);
}

static void require_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.require(0U);
    return ;
}

FT_TEST(test_graphics_renderer_require_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        require_destroyed));
    return (1);
}

static void window_to_canvas_fresh(ft_renderer &renderer)
{
    ft_render_point point = {};

    (void)renderer.window_to_canvas({}, point);
    return ;
}

FT_TEST(test_graphics_renderer_window_to_canvas_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        window_to_canvas_fresh));
    return (1);
}

static void window_to_canvas_destroyed(ft_renderer &renderer)
{
    ft_render_point point = {};

    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.window_to_canvas({}, point);
    return ;
}

FT_TEST(test_graphics_renderer_window_to_canvas_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        window_to_canvas_destroyed));
    return (1);
}

static void capture_fresh(ft_renderer &renderer)
{
    ft_render_frame frame = {};

    (void)renderer.capture(frame);
    return ;
}

FT_TEST(test_graphics_renderer_capture_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        capture_fresh));
    return (1);
}

static void capture_destroyed(ft_renderer &renderer)
{
    ft_render_frame frame = {};

    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.capture(frame);
    return ;
}

FT_TEST(test_graphics_renderer_capture_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        capture_destroyed));
    return (1);
}

static void finish_fresh(ft_renderer &renderer)
{
    (void)renderer.finish();
    return ;
}

FT_TEST(test_graphics_renderer_finish_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        finish_fresh));
    return (1);
}

static void finish_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.finish();
    return ;
}

FT_TEST(test_graphics_renderer_finish_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        finish_destroyed));
    return (1);
}

static void cancel_fresh(ft_renderer &renderer)
{
    (void)renderer.cancel();
    return ;
}

FT_TEST(test_graphics_renderer_cancel_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        cancel_fresh));
    return (1);
}

static void cancel_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.destroy();
    (void)renderer.cancel();
    return ;
}

FT_TEST(test_graphics_renderer_cancel_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        cancel_destroyed));
    return (1);
}

static void initialize_live(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS)
        return ;
    (void)renderer.initialize(TEST_SURFACE);
    return ;
}

FT_TEST(test_graphics_renderer_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        initialize_live));
    return (1);
}

static void move_fresh(ft_renderer &renderer)
{
    (void)renderer.move(renderer);
    return ;
}

FT_TEST(test_graphics_renderer_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        move_fresh));
    return (1);
}
