#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

struct input_trace
{
    ft_simulation_record records[4];
    ft_simulation_actions observed;
    ft_input *input;
    ft_simulation *simulation;
    int32_t status;
};

static int32_t observe_input(void *context, const ft_simulation_tick &tick) noexcept
{
    input_trace &trace = *static_cast<input_trace *>(context);

    trace.observed = tick.actions;
    if (trace.input != ft_nullptr)
        trace.status = trace.input->submit(*trace.simulation);
    return (FT_ERR_SUCCESS);
}

static void record_input(void *context, const ft_simulation_record &entry) noexcept
{
    input_trace &trace = *static_cast<input_trace *>(context);

    if (entry.tick.index < 4U)
        trace.records[entry.tick.index] = entry;
    return ;
}

FT_TEST(test_engine_input_tap_survives_zero_ticks_and_replays_once)
{
    ft_input input;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    input_trace trace = {};
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 5U};

    callbacks.update = observe_input;
    callbacks.record = record_input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({10U, 2U, 3U}, callbacks, &trace));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1U, 3U));
    FT_ASSERT_EQ(0U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_FALSE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(299999999U, 3U));
    FT_ASSERT_EQ(3U, simulation.completed_ticks());
    FT_ASSERT_EQ(0U, trace.records[0].tick.actions.held);
    FT_ASSERT_EQ(1U, trace.records[0].tick.actions.pressed);
    FT_ASSERT_EQ(1U, trace.records[0].tick.actions.released);
    ft_simulation replay;
    input_trace playback = {};
    ft_simulation_difference difference = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.initialize({10U, 2U, 3U}, callbacks, &playback));
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.replay(trace.records[index], difference));
        FT_ASSERT_EQ(0U, playback.observed.held);
        FT_ASSERT_EQ(index == 0U, playback.observed.pressed != 0U);
        FT_ASSERT_EQ(index == 0U, playback.observed.released != 0U);
        ++index;
    }
    return (1);
}

FT_TEST(test_engine_input_repeat_does_not_duplicate_edges_across_ticks)
{
    ft_input input;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    input_trace trace = {};
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 5U};

    callbacks.update = observe_input;
    callbacks.record = record_input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({10U, 2U, 3U}, callbacks, &trace));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(1U, input.pending().held);
    FT_ASSERT_EQ(0U, input.pending().pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1U, trace.observed.pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1U, trace.observed.held);
    FT_ASSERT_EQ(0U, trace.observed.pressed);
    input.release_all();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(0U, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1U, trace.observed.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(0U, trace.observed.released);
    return (1);
}

FT_TEST(test_engine_input_busy_simulation_preserves_pending_edges_for_retry)
{
    ft_input input;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    input_trace trace = {};
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 5U};

    callbacks.update = observe_input;
    callbacks.record = record_input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({10U, 2U, 3U}, callbacks, &trace));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    trace.input = &input;
    trace.simulation = &simulation;
    input.release_all();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, trace.status);
    FT_ASSERT_EQ(1U, input.pending().pressed);
    FT_ASSERT_EQ(1U, input.pending().released);
    trace.input = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1U, trace.observed.pressed);
    FT_ASSERT_EQ(1U, trace.observed.released);
    return (1);
}

FT_TEST(test_engine_input_checkpoint_keeps_unconsumed_tap_for_one_tick)
{
    ft_input input;
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    ft_simulation_callbacks callbacks = {};
    input_trace trace = {};
    const ft_input_control button = {FT_INPUT_MOUSE, 0U, 0U};

    callbacks.update = observe_input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({50U, 2U, 1U}, callbacks, &trace));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(button, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({button, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({button, FT_FALSE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.submit(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1ULL << 63U, trace.observed.pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1ULL << 63U, trace.observed.pressed);
    FT_ASSERT_EQ(1ULL << 63U, trace.observed.released);
    FT_ASSERT_EQ(0U, trace.observed.held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(0U, trace.observed.pressed);
    FT_ASSERT_EQ(0U, trace.observed.released);
    return (1);
}
