#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

FT_TEST(test_engine_input_capacity_duplicate_and_swap_removal)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    uint32_t index = 0U;

    while (index < FT_INPUT_BINDINGS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 0U, index}, 0U));
        ++index;
    }
    const ft_input_control last = {FT_INPUT_KEYBOARD, 0U, FT_INPUT_BINDINGS - 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({last, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(last, 0U));
    FT_ASSERT_EQ(FT_ERR_FULL, input.bind(last, 1U));
    FT_ASSERT_EQ(1U, input.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.unbind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, input.unbind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(last, 1U));
    FT_ASSERT_EQ(3U, input.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({last, FT_FALSE}));
    FT_ASSERT_EQ(3U, input.pending().released);
    FT_ASSERT_EQ(0U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_focus_loss_keeps_bindings_and_pending_taps)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    input.release_all();
    input.release_all();
    FT_ASSERT_EQ(0U, input.pending().held);
    FT_ASSERT_EQ(1ULL << 63U, input.pending().pressed);
    FT_ASSERT_EQ(1ULL << 63U, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(1ULL << 63U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_overlapping_sources_release_only_on_last_unbind)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    const ft_input_control mouse = {FT_INPUT_MOUSE, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(mouse, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({mouse, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.unbind(key, 3U));
    FT_ASSERT_EQ(0U, input.pending().released);
    FT_ASSERT_EQ(8U, input.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.unbind(mouse, 3U));
    FT_ASSERT_EQ(8U, input.pending().released);
    FT_ASSERT_EQ(0U, input.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(mouse, 3U));
    FT_ASSERT_EQ(0U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_disconnect_matches_device_and_instance)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    const ft_input_control first = {FT_INPUT_CONTROLLER, 0U, 0U};
    const ft_input_control second = {FT_INPUT_CONTROLLER, 1U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(first, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(second, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({first, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({second, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_CONTROLLER, 0U));
    FT_ASSERT_EQ(6U, input.pending().held);
    FT_ASSERT_EQ(1U, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({first, FT_TRUE}));
    FT_ASSERT_EQ(7U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_invalid_events_and_bindings_preserve_state)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    const ft_input_device invalid = static_cast<ft_input_device>(255U);
    const ft_input_control bad = {invalid, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.bind(bad, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.bind(key, 64U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.unbind(bad, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.unbind(key, UINT32_MAX));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.disconnect(invalid, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.feed({bad, FT_FALSE}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.feed({key, 2U}));
    FT_ASSERT_EQ(1U, input.pending().held);
    FT_ASSERT_EQ(1U, input.pending().pressed);
    FT_ASSERT_EQ(0U, input.pending().released);
    return (1);
}

FT_TEST(test_engine_input_all_action_ids_and_queries)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    uint32_t index = 0U;
    ft_bool value = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    while (index < FT_INPUT_ACTIONS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, index));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.is_held(index, value));
        FT_ASSERT_EQ(FT_FALSE, value);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(UINT64_MAX, input.pending().held);
    index = 0U;
    while (index < FT_INPUT_ACTIONS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.was_pressed(index, value));
        FT_ASSERT_EQ(FT_TRUE, value);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.was_released(index, value));
        FT_ASSERT_EQ(FT_FALSE, value);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.is_held(index, value));
        FT_ASSERT_EQ(FT_TRUE, value);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.is_held(64U, value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.was_pressed(UINT32_MAX, value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.was_released(64U, value));
    FT_ASSERT_EQ(FT_TRUE, value);
    input.release_all();
    FT_ASSERT_EQ(UINT64_MAX, input.pending().released);
    return (1);
}
