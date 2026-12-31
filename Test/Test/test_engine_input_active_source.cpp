#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

static void source_fresh(ft_input &input)
{
    (void)input.active_source();
    return ;
}

FT_TEST(test_engine_input_source_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        source_fresh));
    return (1);
}

static void source_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.active_source();
    return ;
}

FT_TEST(test_engine_input_source_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        source_destroyed));
    return (1);
}

static void motion_fresh(ft_input &input)
{
    (void)input.pointer_motion(1U, 2, 0, 1);
    return ;
}

FT_TEST(test_engine_input_motion_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        motion_fresh));
    return (1);
}

static void motion_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.pointer_motion(1U, 2, 0, 1);
    return ;
}

FT_TEST(test_engine_input_motion_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        motion_destroyed));
    return (1);
}

static void consume_fresh(ft_input &input)
{
    (void)input.consume();
    return ;
}

FT_TEST(test_engine_input_consume_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        consume_fresh));
    return (1);
}

static void consume_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.consume();
    return ;
}

FT_TEST(test_engine_input_consume_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        consume_destroyed));
    return (1);
}

FT_TEST(test_engine_input_source_handoff_keeps_aggregate_edges)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 7U, 16U};
    const uint32_t buttons[] = {4U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_INPUT_KEYBOARD, input.active_source().device);
    FT_ASSERT_EQ(0U, input.active_source().instance);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 2U, 4U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(2U, input.consume().pressed);
    FT_ASSERT_EQ(7U, input.active_source().instance);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_CONTROLLER, 2U, buttons, 1U));
    FT_ASSERT_EQ(FT_INPUT_CONTROLLER, input.active_source().device);
    FT_ASSERT_EQ(2U, input.active_source().instance);
    FT_ASSERT_EQ(0U, input.consume().pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_INPUT_CONTROLLER, input.active_source().device);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_CONTROLLER, 2U));
    FT_ASSERT_EQ(FT_INPUT_KEYBOARD, input.active_source().device);
    FT_ASSERT_EQ(7U, input.active_source().instance);
    FT_ASSERT_EQ(2U, input.pending().held);
    FT_ASSERT_EQ(0U, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_FALSE}));
    FT_ASSERT_EQ(2U, input.consume().released);
    FT_ASSERT_EQ(0U, input.consume().released);
    return (1);
}

FT_TEST(test_engine_input_pointer_threshold_and_invalid_samples)
{
    ft_input input;
    const uint32_t button = 8U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 0U, button}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_CONTROLLER, 0U, &button, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.pointer_motion(1U, 8, 0, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.pointer_motion(1U, 8, 0, INT32_MIN));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.pointer_motion(1U, -2, 2, 3));
    FT_ASSERT_EQ(FT_INPUT_CONTROLLER, input.active_source().device);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.pointer_motion(5U, -3, 0, 3));
    FT_ASSERT_EQ(FT_INPUT_MOUSE, input.active_source().device);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_CONTROLLER, 0U, &button, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({{FT_INPUT_KEYBOARD, 2U, 8U}, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.sample(FT_INPUT_CONTROLLER, 0U, nullptr, 1U));
    FT_ASSERT_EQ(FT_INPUT_MOUSE, input.active_source().device);
    FT_ASSERT_EQ(5U, input.active_source().instance);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.pointer_motion(3U, 0, INT32_MIN, INT32_MAX));
    FT_ASSERT_EQ(3U, input.active_source().instance);
    FT_ASSERT_EQ(1U, input.consume().pressed);
    FT_ASSERT_EQ(1U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_active_source_moves_and_resets_with_lifecycle)
{
    ft_input destination;
    ft_input input;
    const ft_input_control touch = {FT_INPUT_TOUCH, 9U, 2U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(touch, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({touch, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(input));
    FT_ASSERT_EQ(FT_INPUT_TOUCH, destination.active_source().device);
    FT_ASSERT_EQ(9U, destination.active_source().instance);
    destination.release_all();
    FT_ASSERT_EQ(FT_INPUT_TOUCH, destination.active_source().device);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().pressed);
    FT_ASSERT_EQ(1ULL << 63U, destination.consume().released);
    FT_ASSERT_EQ(0U, destination.pending().pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.disconnect(FT_INPUT_TOUCH, 9U));
    FT_ASSERT_EQ(FT_INPUT_KEYBOARD, destination.active_source().device);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_INPUT_KEYBOARD, input.active_source().device);
    FT_ASSERT_EQ(0U, input.pending().held);
    return (1);
}
