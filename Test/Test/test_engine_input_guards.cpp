#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

static int32_t input_update(void *, const ft_simulation_tick &) noexcept
{
    return (FT_ERR_SUCCESS);
}

static void bind_fresh(ft_input &input)
{
    (void)input.bind({FT_INPUT_MOUSE, 0U, 0U}, 1U);
    return ;
}

FT_TEST(test_engine_input_bind_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        bind_fresh));
    return (1);
}

static void bind_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.bind({FT_INPUT_MOUSE, 0U, 0U}, 1U);
    return ;
}

FT_TEST(test_engine_input_bind_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        bind_destroyed));
    return (1);
}

static void unbind_fresh(ft_input &input)
{
    (void)input.unbind({FT_INPUT_MOUSE, 0U, 0U}, 1U);
    return ;
}

FT_TEST(test_engine_input_unbind_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        unbind_fresh));
    return (1);
}

static void unbind_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.unbind({FT_INPUT_MOUSE, 0U, 0U}, 1U);
    return ;
}

FT_TEST(test_engine_input_unbind_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        unbind_destroyed));
    return (1);
}

static void feed_fresh(ft_input &input)
{
    (void)input.feed({});
    return ;
}

FT_TEST(test_engine_input_feed_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        feed_fresh));
    return (1);
}

static void feed_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.feed({});
    return ;
}

FT_TEST(test_engine_input_feed_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        feed_destroyed));
    return (1);
}

static void disconnect_fresh(ft_input &input)
{
    (void)input.disconnect(FT_INPUT_TOUCH, 0U);
    return ;
}

FT_TEST(test_engine_input_disconnect_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        disconnect_fresh));
    return (1);
}

static void disconnect_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.disconnect(FT_INPUT_TOUCH, 0U);
    return ;
}

FT_TEST(test_engine_input_disconnect_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        disconnect_destroyed));
    return (1);
}

static void release_all_fresh(ft_input &input)
{
    input.release_all();
    return ;
}

FT_TEST(test_engine_input_release_all_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        release_all_fresh));
    return (1);
}

static void release_all_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    input.release_all();
    return ;
}

FT_TEST(test_engine_input_release_all_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        release_all_destroyed));
    return (1);
}

static void pending_fresh(ft_input &input)
{
    (void)input.pending();
    return ;
}

FT_TEST(test_engine_input_pending_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        pending_fresh));
    return (1);
}

static void pending_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.pending();
    return ;
}

FT_TEST(test_engine_input_pending_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        pending_destroyed));
    return (1);
}

static void submit_fresh(ft_input &input)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = input_update;
    (void)simulation.initialize({60U, 0U, 0U}, callbacks, &input);
    (void)input.submit(simulation);
    return ;
}

FT_TEST(test_engine_input_submit_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        submit_fresh));
    return (1);
}

static void submit_destroyed(ft_input &input)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = input_update;
    (void)simulation.initialize({60U, 0U, 0U}, callbacks, &input);
    (void)input.initialize();
    (void)input.destroy();
    (void)input.submit(simulation);
    return ;
}

FT_TEST(test_engine_input_submit_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        submit_destroyed));
    return (1);
}

static void is_held_fresh(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.is_held(0U, value);
    return ;
}

FT_TEST(test_engine_input_is_held_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        is_held_fresh));
    return (1);
}

static void is_held_destroyed(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.initialize();
    (void)input.destroy();
    (void)input.is_held(0U, value);
    return ;
}

FT_TEST(test_engine_input_is_held_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        is_held_destroyed));
    return (1);
}

static void was_pressed_fresh(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.was_pressed(0U, value);
    return ;
}

FT_TEST(test_engine_input_was_pressed_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        was_pressed_fresh));
    return (1);
}

static void was_pressed_destroyed(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.initialize();
    (void)input.destroy();
    (void)input.was_pressed(0U, value);
    return ;
}

FT_TEST(test_engine_input_was_pressed_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        was_pressed_destroyed));
    return (1);
}

static void was_released_fresh(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.was_released(0U, value);
    return ;
}

FT_TEST(test_engine_input_was_released_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        was_released_fresh));
    return (1);
}

static void was_released_destroyed(ft_input &input)
{
    ft_bool value = FT_FALSE;

    (void)input.initialize();
    (void)input.destroy();
    (void)input.was_released(0U, value);
    return ;
}

FT_TEST(test_engine_input_was_released_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        was_released_destroyed));
    return (1);
}

static void initialize_live(ft_input &input)
{
    (void)input.initialize();
    (void)input.initialize();
    return ;
}

FT_TEST(test_engine_input_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        initialize_live));
    return (1);
}

static void move_fresh(ft_input &input)
{
    (void)input.move(input);
    return ;
}

FT_TEST(test_engine_input_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        move_fresh));
    return (1);
}
