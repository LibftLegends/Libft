#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Prediction/prediction.hpp"

struct prediction_probe
{
    uint64_t calls = 0U;
    uint64_t fail = 0U;
};

static int32_t simulate(void *context, const ft_predicted_input &input, uint64_t (&fields)[64]) noexcept
{
    prediction_probe &probe = *static_cast<prediction_probe *>(context);

    ++probe.calls;
    fields[0] = fields[0] * 10U + input.actions;
    fields[63] = input.tick;
    if (probe.fail == input.tick)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_multiplayer_prediction_zero_id)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    confirmed.id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_zero_tick)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    confirmed.tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_missing)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, nullptr, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_size)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, prediction_reconcile(confirmed, history, SIZE_MAX, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_callback)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, nullptr, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_old_duplicate)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    history[1].tick = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_zero_input)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    history[0].tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_late_duplicate)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    history[4].tick = 4U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_reverse)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    history[4].tick = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_first_gap)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    confirmed.tick = 1U;
    history[1].tick = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_last_gap)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    history[4].tick = 6U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_failure_3)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    probe.fail = 3U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_failure_4)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    probe.fail = 4U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_failure_5)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    probe.fail = 5U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(3U, output.id);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(71U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    confirmed = {9U, 2U, {10U}};
    probe = {};
    history[0] = {3U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(9U, output.id);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_0)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 0U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(2U, output.tick);
    FT_ASSERT_EQ(10U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_1)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 1U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(2U, output.tick);
    FT_ASSERT_EQ(10U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_2)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 2U, simulate, &probe, output));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(2U, output.tick);
    FT_ASSERT_EQ(10U, output.fields[0]);
    FT_ASSERT_EQ(0U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_3)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 3U, simulate, &probe, output));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(3U, output.tick);
    FT_ASSERT_EQ(101U, output.fields[0]);
    FT_ASSERT_EQ(3U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_4)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 4U, simulate, &probe, output));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(4U, output.tick);
    FT_ASSERT_EQ(1012U, output.fields[0]);
    FT_ASSERT_EQ(4U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_prefix_5)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(5U, output.tick);
    FT_ASSERT_EQ(10123U, output.fields[0]);
    FT_ASSERT_EQ(5U, output.fields[63]);
    FT_ASSERT_EQ(10U, confirmed.fields[0]);
    FT_ASSERT_EQ(2U, confirmed.tick);
    return (1);
}

FT_TEST(test_multiplayer_prediction_alias)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 5U, simulate, &probe, confirmed));
    FT_ASSERT_EQ(10123U, confirmed.fields[0]);
    FT_ASSERT_EQ(5U, confirmed.tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 5U, nullptr, nullptr, output));
    FT_ASSERT_EQ(10123U, output.fields[0]);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_multiplayer_prediction_maximum)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    confirmed.tick = UINT64_MAX - 1U;
    history[4] = {UINT64_MAX, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(UINT64_MAX, output.tick);
    FT_ASSERT_EQ(100U, output.fields[0]);
    FT_ASSERT_EQ(1U, probe.calls);
    return (1);
}

FT_TEST(test_multiplayer_prediction_reset)
{
    ft_replica confirmed = {9U, 2U, {10U}};
    ft_replica output = {3U, 5U, {71U}};
    ft_predicted_input history[] = {{1U, 99U}, {2U, 99U}, {3U, 1U}, {4U, 2U}, {5U, 3U}};
    prediction_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, history, 5U, simulate, &probe, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prediction_reconcile(confirmed, nullptr, 0U, nullptr, nullptr, output));
    FT_ASSERT_EQ(10U, output.fields[0]);
    FT_ASSERT_EQ(2U, output.tick);
    return (1);
}
