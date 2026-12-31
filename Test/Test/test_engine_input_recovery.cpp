#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"
#include "test_lifecycle_guard_fixture.hpp"

static int32_t accept_tick(void *, const ft_simulation_tick &) noexcept
{
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_input_bind_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.bind({}, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_unbind_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.unbind({}, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_feed_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.feed({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_sample_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.sample(FT_INPUT_MOUSE, 0U, nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_disconnect_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.disconnect(FT_INPUT_MOUSE, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_release_all_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        input.release_all();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_is_held_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    ft_bool value = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.is_held(0U, value);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_was_pressed_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    ft_bool value = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.was_pressed(0U, value);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_was_released_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    ft_bool value = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.was_released(0U, value);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_pending_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.pending();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_submit_moved_aborts)
{
    ft_input input;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    callbacks.update = accept_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 0U, 0U}, callbacks, nullptr));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.submit(simulation);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_submit_fresh_simulation_aborts)
{
    ft_input input;
    ft_simulation simulation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.submit(simulation);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_submit_destroyed_simulation_aborts)
{
    ft_input input;
    ft_simulation simulation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    ft_simulation_callbacks callbacks = {};
    callbacks.update = accept_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 0U, 0U}, callbacks, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.submit(simulation);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_submit_moved_simulation_aborts)
{
    ft_input input;
    ft_simulation simulation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    ft_simulation_callbacks callbacks = {};
    callbacks.update = accept_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 0U, 0U}, callbacks, nullptr));
    ft_simulation owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(simulation));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.submit(simulation);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_input_submit_failed_simulation_aborts)
{
    ft_input input;
    ft_simulation simulation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.initialize({}, {}, nullptr));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input.submit(simulation);
        return ;
    }));
    return (1);
}

static int32_t reject_first_tick(void *context, const ft_simulation_tick &tick) noexcept
{
    uint32_t *calls = static_cast<uint32_t *>(context);

    ++*calls;
    if (*calls == 1U)
        return (FT_ERR_IO);
    if (tick.actions.held != UINT64_MAX || tick.actions.pressed != UINT64_MAX
        || tick.actions.released != UINT64_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_input_full_transfer_retries_failed_tick_without_lost_edges)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    ft_simulation_snapshot snapshot = {};
    uint32_t calls = 0U;
    ft_input input;
    ft_input owner;
    uint32_t index = 0U;
    const ft_input_control first = {FT_INPUT_CONTROLLER, UINT32_MAX, UINT32_MAX};
    const ft_input_control second = {FT_INPUT_CONTROLLER, 0U, UINT32_MAX};

    callbacks.update = reject_first_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 1U, 1U}, callbacks, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(FT_ERR_IO, simulation.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    while (index < FT_INPUT_ACTIONS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(first, index));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(second, index));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({first, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({first, FT_FALSE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({second, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_IO, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(FT_ERR_IO, owner.submit(simulation));
    FT_ASSERT_EQ(UINT64_MAX, owner.pending().held);
    FT_ASSERT_EQ(UINT64_MAX, owner.pending().pressed);
    FT_ASSERT_EQ(UINT64_MAX, owner.pending().released);
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.submit(simulation));
    FT_ASSERT_EQ(UINT64_MAX, owner.pending().held);
    FT_ASSERT_EQ(0U, owner.pending().pressed);
    FT_ASSERT_EQ(0U, owner.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disconnect(FT_INPUT_CONTROLLER, 0U));
    FT_ASSERT_EQ(UINT64_MAX, owner.pending().released);
    FT_ASSERT_EQ(0U, owner.pending().held);
    return (1);
}
