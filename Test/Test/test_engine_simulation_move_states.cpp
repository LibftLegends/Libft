#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

enum simulation_move_state
{
    MOVE_FRESH,
    MOVE_DESTROYED,
    MOVE_BAD_CONFIG,
    MOVE_RUNNING,
    MOVE_PAUSED,
    MOVE_FAILED
};

struct simulation_move_probe
{
    uint64_t calls;
    int32_t result;
};

static int32_t move_update(void *context, const ft_simulation_tick &) noexcept
{
    simulation_move_probe *probe = static_cast<simulation_move_probe *>(context);

    probe->calls++;
    return (probe->result);
}

static int32_t prepare_move(ft_simulation &value, simulation_move_state state, simulation_move_probe &probe)
{
    ft_simulation_callbacks callbacks = {};
    int32_t status;

    if (state == MOVE_FRESH)
        return (FT_ERR_SUCCESS);
    if (state == MOVE_BAD_CONFIG)
    {
        status = value.initialize({30U, 2U, 5U}, callbacks, &probe);
        if (status != FT_ERR_INVALID_ARGUMENT)
            return (FT_ERR_INTERNAL);
        return (FT_ERR_SUCCESS);
    }
    callbacks.update = move_update;
    status = value.initialize({30U, 2U, 5U}, callbacks, &probe);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (state == MOVE_DESTROYED)
        return (value.destroy());
    status = value.step();
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (state == MOVE_PAUSED)
        return (value.set_paused(FT_TRUE));
    if (state == MOVE_FAILED)
    {
        probe.result = FT_ERR_IO;
        if (value.step() != FT_ERR_IO)
            return (FT_ERR_INTERNAL);
        probe.result = FT_ERR_SUCCESS;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t verify_transfer(simulation_move_state from, simulation_move_state to)
{
    ft_simulation source;
    ft_simulation destination;
    simulation_move_probe original = {};
    simulation_move_probe replaced = {};
    uint64_t previous_calls;
    uint64_t expected_calls;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_move(source, from, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_move(destination, to, replaced));
    previous_calls = replaced.calls;
    expected_calls = original.calls;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._context == ft_nullptr);
    FT_ASSERT(source._callbacks.update == ft_nullptr);
    if (from == MOVE_DESTROYED || from == MOVE_BAD_CONFIG)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT(destination._context == ft_nullptr);
        FT_ASSERT(destination._callbacks.update == ft_nullptr);
    }
    else
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
        FT_ASSERT(destination._context == &original);
        FT_ASSERT_EQ(1U, destination.completed_ticks());
        if (from == MOVE_FAILED)
            FT_ASSERT_EQ(FT_ERR_IO, destination.step());
        else if (from == MOVE_PAUSED)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.advance(1000000000U, 2U));
            FT_ASSERT_EQ(1U, destination.completed_ticks());
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
            FT_ASSERT_EQ(2U, destination.completed_ticks());
            expected_calls++;
        }
    }
    FT_ASSERT_EQ(expected_calls, original.calls);
    FT_ASSERT_EQ(previous_calls, replaced.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_move(destination, MOVE_RUNNING, replaced));
    FT_ASSERT_EQ(1U, destination.completed_ticks());
    FT_ASSERT_EQ(previous_calls + 1U, replaced.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

static void fresh_to_destroyed(ft_simulation &source)
{
    ft_simulation destination;
    simulation_move_probe probe = {};

    if (prepare_move(destination, MOVE_DESTROYED, probe) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_to_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        fresh_to_destroyed));
    return (1);
}

static void fresh_to_bad_config(ft_simulation &source)
{
    ft_simulation destination;
    simulation_move_probe probe = {};

    if (prepare_move(destination, MOVE_BAD_CONFIG, probe) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_to_bad_config_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        fresh_to_bad_config));
    return (1);
}

static void fresh_to_running(ft_simulation &source)
{
    ft_simulation destination;
    simulation_move_probe probe = {};

    if (prepare_move(destination, MOVE_RUNNING, probe) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_to_running_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        fresh_to_running));
    return (1);
}

static void fresh_to_paused(ft_simulation &source)
{
    ft_simulation destination;
    simulation_move_probe probe = {};

    if (prepare_move(destination, MOVE_PAUSED, probe) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_to_paused_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        fresh_to_paused));
    return (1);
}

static void fresh_to_failed(ft_simulation &source)
{
    ft_simulation destination;
    simulation_move_probe probe = {};

    if (prepare_move(destination, MOVE_FAILED, probe) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_to_failed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        fresh_to_failed));
    return (1);
}

FT_TEST(test_engine_simulation_move_destroyed_to_fresh)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_FRESH));
}

FT_TEST(test_engine_simulation_move_destroyed_to_destroyed)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_DESTROYED));
}

FT_TEST(test_engine_simulation_move_destroyed_to_bad_config)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_BAD_CONFIG));
}

FT_TEST(test_engine_simulation_move_destroyed_to_running)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_RUNNING));
}

FT_TEST(test_engine_simulation_move_destroyed_to_paused)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_PAUSED));
}

FT_TEST(test_engine_simulation_move_destroyed_to_failed)
{
    return (verify_transfer(MOVE_DESTROYED, MOVE_FAILED));
}

FT_TEST(test_engine_simulation_move_bad_config_to_fresh)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_FRESH));
}

FT_TEST(test_engine_simulation_move_bad_config_to_destroyed)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_DESTROYED));
}

FT_TEST(test_engine_simulation_move_bad_config_to_bad_config)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_BAD_CONFIG));
}

FT_TEST(test_engine_simulation_move_bad_config_to_running)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_RUNNING));
}

FT_TEST(test_engine_simulation_move_bad_config_to_paused)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_PAUSED));
}

FT_TEST(test_engine_simulation_move_bad_config_to_failed)
{
    return (verify_transfer(MOVE_BAD_CONFIG, MOVE_FAILED));
}

FT_TEST(test_engine_simulation_move_running_to_fresh)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_FRESH));
}

FT_TEST(test_engine_simulation_move_running_to_destroyed)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_DESTROYED));
}

FT_TEST(test_engine_simulation_move_running_to_bad_config)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_BAD_CONFIG));
}

FT_TEST(test_engine_simulation_move_running_to_running)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_RUNNING));
}

FT_TEST(test_engine_simulation_move_running_to_paused)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_PAUSED));
}

FT_TEST(test_engine_simulation_move_running_to_failed)
{
    return (verify_transfer(MOVE_RUNNING, MOVE_FAILED));
}

FT_TEST(test_engine_simulation_move_paused_to_fresh)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_FRESH));
}

FT_TEST(test_engine_simulation_move_paused_to_destroyed)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_DESTROYED));
}

FT_TEST(test_engine_simulation_move_paused_to_bad_config)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_BAD_CONFIG));
}

FT_TEST(test_engine_simulation_move_paused_to_running)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_RUNNING));
}

FT_TEST(test_engine_simulation_move_paused_to_paused)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_PAUSED));
}

FT_TEST(test_engine_simulation_move_paused_to_failed)
{
    return (verify_transfer(MOVE_PAUSED, MOVE_FAILED));
}

FT_TEST(test_engine_simulation_move_failed_to_fresh)
{
    return (verify_transfer(MOVE_FAILED, MOVE_FRESH));
}

FT_TEST(test_engine_simulation_move_failed_to_destroyed)
{
    return (verify_transfer(MOVE_FAILED, MOVE_DESTROYED));
}

FT_TEST(test_engine_simulation_move_failed_to_bad_config)
{
    return (verify_transfer(MOVE_FAILED, MOVE_BAD_CONFIG));
}

FT_TEST(test_engine_simulation_move_failed_to_running)
{
    return (verify_transfer(MOVE_FAILED, MOVE_RUNNING));
}

FT_TEST(test_engine_simulation_move_failed_to_paused)
{
    return (verify_transfer(MOVE_FAILED, MOVE_PAUSED));
}

FT_TEST(test_engine_simulation_move_failed_to_failed)
{
    return (verify_transfer(MOVE_FAILED, MOVE_FAILED));
}
