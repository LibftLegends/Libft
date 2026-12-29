#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Inspector/inspector.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

struct inspection_probe
{
    ft_simulation *simulation;
    uint64_t state;
    int32_t result;
    int32_t nested_status;
    uint64_t callbacks;
};

static int32_t read_state(const void *context, const ft_inspection_query &,
    ft_inspection_value &value) noexcept
{
    value.kind = FT_INSPECTION_UNSIGNED;
    value.unsigned_value = static_cast<const inspection_probe *>(context)->state;
    return (FT_ERR_SUCCESS);
}

static int32_t inspect_update(void *context, const ft_simulation_tick &) noexcept
{
    inspection_probe &probe = *static_cast<inspection_probe *>(context);
    ft_inspection_sample sample = {};

    ++probe.callbacks;
    probe.nested_status = development_inspect(*probe.simulation, {read_state, &probe},
        {"scene", "id"}, sample);
    if (probe.result == FT_ERR_SUCCESS)
        ++probe.state;
    return (probe.result);
}

FT_TEST(test_development_inspector_committed_state_and_recovery)
{
    ft_simulation simulation;
    inspection_probe probe = {};
    ft_simulation_callbacks callbacks = {};
    ft_inspection_sample sample = {};
    const ft_inspection_source source = {read_state, &probe};
    const ft_inspection_query query = {"scene", "id"};

    probe.simulation = &simulation;
    callbacks.update = inspect_update;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({100U, 4U, 5U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(35000000U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.nested_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({5U, 5U, 0U}));
    ft_simulation_snapshot before = {};
    ft_simulation_snapshot after = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = development_inspect(simulation, source, query, sample);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(2U, sample.completed_ticks);
    FT_ASSERT_EQ(2U, sample.value.unsigned_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(after));
    FT_ASSERT_EQ(before.next.index, after.next.index);
    FT_ASSERT_EQ(before.pending_ticks, after.pending_ticks);
    FT_ASSERT_EQ(before.fraction, after.fraction);
    FT_ASSERT_EQ(before.paused, after.paused);
    FT_ASSERT_EQ(before.next.actions.held, after.next.actions.held);
    FT_ASSERT_EQ(before.next.actions.pressed, after.next.actions.pressed);
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, simulation.step());
    FT_ASSERT_EQ(FT_ERR_IO, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(2U, sample.completed_ticks);
    FT_ASSERT_EQ(3U, probe.callbacks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(2U, sample.value.unsigned_value);
    return (1);
}

static void inspect_fresh(ft_simulation &simulation)
{
    inspection_probe probe = {};
    ft_inspection_sample sample = {};

    (void)development_inspect(simulation, {read_state, &probe}, {"scene", "id"}, sample);
    return ;
}

static void inspect_destroyed(ft_simulation &simulation)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = inspect_update;
    if (simulation.initialize({60U, 1U, 1U}, callbacks, nullptr) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    inspect_fresh(simulation);
    return ;
}

FT_TEST(test_development_inspector_simulation_guards)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(inspect_fresh));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(inspect_destroyed));
    return (1);
}
