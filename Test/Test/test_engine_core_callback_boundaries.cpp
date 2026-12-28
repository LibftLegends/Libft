#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

enum core_attempt
{
    CORE_STEP,
    CORE_RUN,
    CORE_ZERO_BUDGET,
    CORE_DESTROY,
    CORE_MOVE_FROM,
    CORE_MOVE_INTO,
    CORE_STOP,
    CORE_STOP_AND_FAIL
};

struct callback_probe
{
    ft_engine *other;
    core_attempt attempt;
    uint32_t target;
    uint32_t order;
    int32_t result;
};

static int32_t attempt_in_phase(ft_engine &engine, void *context,
    uint64_t tick, uint32_t phase) noexcept
{
    callback_probe *probe = static_cast<callback_probe *>(context);
    uint64_t expected = tick;

    if (phase == 3U)
        expected++;
    if (engine.completed_steps() != expected)
        return (FT_ERR_OUT_OF_RANGE);
    probe->order = probe->order * 10U + phase;
    if (tick != 1U || phase != probe->target)
        return (FT_ERR_SUCCESS);
    probe->target = 0U;
    if (probe->attempt == CORE_STEP)
        probe->result = engine.step();
    else if (probe->attempt == CORE_RUN)
        probe->result = engine.run(1U);
    else if (probe->attempt == CORE_ZERO_BUDGET)
        probe->result = engine.run(0U);
    else if (probe->attempt == CORE_DESTROY)
        probe->result = engine.destroy();
    else if (probe->attempt == CORE_MOVE_FROM)
        probe->result = probe->other->move(engine);
    else if (probe->attempt == CORE_MOVE_INTO)
        probe->result = engine.move(*probe->other);
    else
    {
        probe->result = engine.request_stop();
        if (probe->attempt == CORE_STOP_AND_FAIL)
            return (FT_ERR_IO);
    }
    return (FT_ERR_SUCCESS);
}

static int32_t probe_poll(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (attempt_in_phase(engine, context, tick, 1U));
}

static int32_t probe_update(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (attempt_in_phase(engine, context, tick, 2U));
}

static int32_t probe_present(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (attempt_in_phase(engine, context, tick, 3U));
}

static int32_t verify_callback(uint32_t phase, core_attempt attempt)
{
    ft_engine active;
    ft_engine other;
    ft_engine_callbacks callbacks = {probe_poll, probe_update, probe_present};
    callback_probe probe = {&other, attempt, phase, 0U, FT_ERR_INTERNAL};
    callback_probe unused = {};
    int32_t status;
    uint64_t committed = 2U;
    uint32_t order = 123123U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(callbacks, &unused));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.initialize(callbacks, &probe));
    status = active.run(3U);
    if (attempt == CORE_STOP || attempt == CORE_STOP_AND_FAIL)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.result);
        FT_ASSERT_EQ(FT_TRUE, active.is_stopped());
        if (phase == 1U)
        {
            order = 1231U;
            committed = 1U;
        }
        if (attempt == CORE_STOP_AND_FAIL)
        {
            FT_ASSERT_EQ(FT_ERR_IO, status);
            FT_ASSERT_EQ(FT_ERR_IO, active.step());
            if (phase == 2U)
            {
                order = 12312U;
                committed = 1U;
            }
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, active.step());
        }
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.result);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT_EQ(FT_FALSE, active.is_stopped());
        order = 123123123U;
        committed = 3U;
    }
    FT_ASSERT_EQ(order, probe.order);
    FT_ASSERT_EQ(committed, active.completed_steps());
    FT_ASSERT_EQ(0U, other.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.step());
    FT_ASSERT_EQ(123U, unused.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    return (1);
}

FT_TEST(test_engine_core_poll_during_second_tick_step)
{
    return (verify_callback(1U, CORE_STEP));
}

FT_TEST(test_engine_core_poll_during_second_tick_run)
{
    return (verify_callback(1U, CORE_RUN));
}

FT_TEST(test_engine_core_poll_during_second_tick_zero_budget)
{
    return (verify_callback(1U, CORE_ZERO_BUDGET));
}

FT_TEST(test_engine_core_poll_during_second_tick_destroy)
{
    return (verify_callback(1U, CORE_DESTROY));
}

FT_TEST(test_engine_core_poll_during_second_tick_move_from)
{
    return (verify_callback(1U, CORE_MOVE_FROM));
}

FT_TEST(test_engine_core_poll_during_second_tick_move_into)
{
    return (verify_callback(1U, CORE_MOVE_INTO));
}

FT_TEST(test_engine_core_poll_during_second_tick_stop)
{
    return (verify_callback(1U, CORE_STOP));
}

FT_TEST(test_engine_core_poll_during_second_tick_stop_and_fail)
{
    return (verify_callback(1U, CORE_STOP_AND_FAIL));
}

FT_TEST(test_engine_core_update_during_second_tick_step)
{
    return (verify_callback(2U, CORE_STEP));
}

FT_TEST(test_engine_core_update_during_second_tick_run)
{
    return (verify_callback(2U, CORE_RUN));
}

FT_TEST(test_engine_core_update_during_second_tick_zero_budget)
{
    return (verify_callback(2U, CORE_ZERO_BUDGET));
}

FT_TEST(test_engine_core_update_during_second_tick_destroy)
{
    return (verify_callback(2U, CORE_DESTROY));
}

FT_TEST(test_engine_core_update_during_second_tick_move_from)
{
    return (verify_callback(2U, CORE_MOVE_FROM));
}

FT_TEST(test_engine_core_update_during_second_tick_move_into)
{
    return (verify_callback(2U, CORE_MOVE_INTO));
}

FT_TEST(test_engine_core_update_during_second_tick_stop)
{
    return (verify_callback(2U, CORE_STOP));
}

FT_TEST(test_engine_core_update_during_second_tick_stop_and_fail)
{
    return (verify_callback(2U, CORE_STOP_AND_FAIL));
}

FT_TEST(test_engine_core_present_during_second_tick_step)
{
    return (verify_callback(3U, CORE_STEP));
}

FT_TEST(test_engine_core_present_during_second_tick_run)
{
    return (verify_callback(3U, CORE_RUN));
}

FT_TEST(test_engine_core_present_during_second_tick_zero_budget)
{
    return (verify_callback(3U, CORE_ZERO_BUDGET));
}

FT_TEST(test_engine_core_present_during_second_tick_destroy)
{
    return (verify_callback(3U, CORE_DESTROY));
}

FT_TEST(test_engine_core_present_during_second_tick_move_from)
{
    return (verify_callback(3U, CORE_MOVE_FROM));
}

FT_TEST(test_engine_core_present_during_second_tick_move_into)
{
    return (verify_callback(3U, CORE_MOVE_INTO));
}

FT_TEST(test_engine_core_present_during_second_tick_stop)
{
    return (verify_callback(3U, CORE_STOP));
}

FT_TEST(test_engine_core_present_during_second_tick_stop_and_fail)
{
    return (verify_callback(3U, CORE_STOP_AND_FAIL));
}
