#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

struct frame_probe
{
    ft_simulation *clock;
    uint64_t elapsed;
    uint64_t budget;
    uint64_t fail_tick;
    uint64_t updates;
    uint64_t presses;
    uint64_t held;
    uint64_t presentations;
    uint64_t visible_ticks;
    int32_t presentation_status;
};

static int32_t frame_update(void *context, const ft_simulation_tick &tick) noexcept
{
    frame_probe *probe = static_cast<frame_probe *>(context);

    if (tick.index == probe->fail_tick)
        return (FT_ERR_IO);
    probe->updates++;
    probe->presses += tick.actions.pressed;
    probe->held += tick.actions.held;
    return (FT_ERR_SUCCESS);
}

static int32_t frame_poll(ft_engine &, void *context, uint64_t frame) noexcept
{
    frame_probe *probe = static_cast<frame_probe *>(context);

    if (frame == 0U)
        return (probe->clock->submit({1U, 1U, 0U}));
    return (FT_ERR_SUCCESS);
}

static int32_t frame_advance(ft_engine &, void *context, uint64_t) noexcept
{
    frame_probe *probe = static_cast<frame_probe *>(context);

    return (probe->clock->advance(probe->elapsed, probe->budget));
}

static int32_t frame_present(ft_engine &, void *context, uint64_t) noexcept
{
    frame_probe *probe = static_cast<frame_probe *>(context);

    probe->presentations++;
    probe->visible_ticks = probe->clock->completed_ticks();
    return (probe->presentation_status);
}

static int32_t start_frames(ft_engine &engine, ft_simulation &simulation, frame_probe &probe)
{
    ft_engine_callbacks callbacks = {frame_poll, frame_advance, frame_present};
    ft_simulation_callbacks phases = {};
    int32_t status;

    probe.clock = &simulation;
    probe.fail_tick = UINT64_MAX;
    probe.budget = 10U;
    probe.elapsed = 500000000U;
    phases.update = frame_update;
    status = simulation.initialize({10U, 1U, 1U}, phases, &probe);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = engine.initialize(callbacks, &probe);
    if (status != FT_ERR_SUCCESS)
        (void)simulation.destroy();
    return (status);
}

FT_TEST(test_engine_simulation_frames_present_once_and_consume_input_once)
{
    ft_engine engine;
    ft_simulation simulation;
    frame_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    probe.elapsed = 50000000U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(0U, probe.visible_ticks);
    FT_ASSERT_EQ(1U, probe.presentations);
    probe.elapsed = 450000000U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(5U, probe.visible_ticks);
    FT_ASSERT_EQ(2U, probe.presentations);
    FT_ASSERT_EQ(1U, probe.presses);
    FT_ASSERT_EQ(5U, probe.held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_frames_pause_and_resume_without_time_jump)
{
    ft_engine engine;
    ft_simulation simulation;
    frame_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(20U));
    FT_ASSERT_EQ(20U, probe.presentations);
    FT_ASSERT_EQ(0U, probe.updates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(5U, probe.updates);
    FT_ASSERT_EQ(1U, probe.presses);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_failed_midframe_restores_game_clock_and_runner)
{
    ft_engine engine;
    ft_simulation simulation;
    ft_simulation_snapshot initial = {};
    frame_probe probe = {};
    ft_engine_callbacks callbacks = {frame_poll, frame_advance, frame_present};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(initial));
    probe.fail_tick = 2U;
    FT_ASSERT_EQ(FT_ERR_IO, engine.run(3U));
    FT_ASSERT_EQ(0U, engine.completed_steps());
    FT_ASSERT_EQ(2U, simulation.completed_ticks());
    FT_ASSERT_EQ(2U, probe.updates);
    FT_ASSERT_EQ(0U, probe.presentations);
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_IO, simulation.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    probe.updates = 0U;
    probe.presses = 0U;
    probe.held = 0U;
    probe.fail_tick = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(initial));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(5U, probe.updates);
    FT_ASSERT_EQ(1U, probe.presses);
    FT_ASSERT_EQ(1U, probe.presentations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_presentation_failure_keeps_clock_usable)
{
    ft_engine engine;
    ft_simulation simulation;
    frame_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    probe.presentation_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, engine.run(2U));
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(5U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_IO, engine.step());
    FT_ASSERT_EQ(5U, probe.updates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(6U, probe.updates);
    FT_ASSERT_EQ(1U, probe.presentations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_runner_move_preserves_backlog_and_input)
{
    ft_engine engine;
    ft_engine replacement;
    ft_simulation simulation;
    frame_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    probe.budget = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.move(engine));
    probe.elapsed = 0U;
    probe.budget = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.run(3U));
    FT_ASSERT_EQ(4U, replacement.completed_steps());
    FT_ASSERT_EQ(5U, probe.visible_ticks);
    FT_ASSERT_EQ(1U, probe.presses);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_million_ticks_match_across_frame_budgets)
{
    ft_engine engine;
    ft_simulation simulation;
    frame_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_frames(engine, simulation, probe));
    probe.elapsed = 100000000000000ULL;
    probe.budget = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    probe.elapsed = 0U;
    probe.budget = 1000U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(1000U));
    FT_ASSERT_EQ(1000000U, probe.updates);
    FT_ASSERT_EQ(1000000U, probe.visible_ticks);
    FT_ASSERT_EQ(1U, probe.presses);
    FT_ASSERT_EQ(1000000U, probe.held);
    FT_ASSERT_EQ(1001U, probe.presentations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}
