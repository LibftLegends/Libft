#include "test_graphics_renderer_helpers.hpp"

static int32_t prepare_renderer(ft_renderer &renderer, uint8_t state, uint32_t color)
{
    if (state == FT_CLASS_STATE_UNINITIALISED)
        return (FT_ERR_SUCCESS);
    int32_t status = renderer.initialize(TEST_SURFACE);

    if (status == FT_ERR_SUCCESS)
        status = renderer.begin(color);
    if (status == FT_ERR_SUCCESS)
        status = renderer.finish();
    if (status == FT_ERR_SUCCESS && state == FT_CLASS_STATE_DESTROYED)
        status = renderer.destroy();
    return (status);
}

FT_TEST(test_graphics_renderer_move_initialised_into_uninitialised)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_INITIALISED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_UNINITIALISED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.capture(frame));
    FT_ASSERT_EQ(9U, frame.pixels[11]);
    FT_ASSERT_EQ(1U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_move_destroyed_into_uninitialised)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_DESTROYED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_UNINITIALISED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, destination.capture(frame));
    return (1);
}

static void move_fresh_to_uninitialised(ft_renderer &source)
{
    ft_renderer destination;

    if (prepare_renderer(destination, FT_CLASS_STATE_UNINITIALISED, 1U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_graphics_renderer_move_fresh_to_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        move_fresh_to_uninitialised));
    return (1);
}

FT_TEST(test_graphics_renderer_move_initialised_into_destroyed)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_INITIALISED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_DESTROYED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.capture(frame));
    FT_ASSERT_EQ(9U, frame.pixels[11]);
    FT_ASSERT_EQ(1U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_move_destroyed_into_destroyed)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_DESTROYED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_DESTROYED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, destination.capture(frame));
    return (1);
}

static void move_fresh_to_destroyed(ft_renderer &source)
{
    ft_renderer destination;

    if (prepare_renderer(destination, FT_CLASS_STATE_DESTROYED, 1U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_graphics_renderer_move_fresh_to_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        move_fresh_to_destroyed));
    return (1);
}

FT_TEST(test_graphics_renderer_move_initialised_into_initialised)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_INITIALISED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_INITIALISED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.capture(frame));
    FT_ASSERT_EQ(9U, frame.pixels[11]);
    FT_ASSERT_EQ(1U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_move_destroyed_into_initialised)
{
    ft_renderer source;
    ft_renderer destination;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(source, FT_CLASS_STATE_DESTROYED, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_renderer(destination, FT_CLASS_STATE_INITIALISED, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.capture(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, destination.capture(frame));
    return (1);
}

static void move_fresh_to_initialised(ft_renderer &source)
{
    ft_renderer destination;

    if (prepare_renderer(destination, FT_CLASS_STATE_INITIALISED, 1U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_graphics_renderer_move_fresh_to_initialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        move_fresh_to_initialised));
    return (1);
}

FT_TEST(test_graphics_renderer_move_open_frame_and_previous_capture)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_renderer target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(33U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.move(renderer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(renderer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.move(renderer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.capture(frame));
    FT_ASSERT_EQ(7U, frame.pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.capture(frame));
    FT_ASSERT_EQ(33U, frame.pixels[0]);
    FT_ASSERT_EQ(2U, frame.number);
    return (1);
}
