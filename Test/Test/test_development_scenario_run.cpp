#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Scenario/scenario.hpp"
#include "../../Modules/Core/Basic/basic.hpp"
#include <limits>

struct scenario_probe
{
    uint64_t setups;
    uint64_t updates;
    ft_simulation_actions actions[4];
    ft_inspection_value value;
    int32_t setup_error;
    int32_t update_error;
    int32_t read_error;
};

static int32_t setup_probe(void *context, const char *scene,
    const ft_simulation_config &config) noexcept
{
    scenario_probe &probe = *static_cast<scenario_probe *>(context);

    ++probe.setups;
    probe.updates = 0U;
    if (ft_strcmp(scene, "room") != 0 || config.seed != 42U || config.content_version != 7U)
        return (FT_ERR_CONFIGURATION);
    return (probe.setup_error);
}

static int32_t update_probe(void *context, const ft_simulation_tick &tick) noexcept
{
    scenario_probe &probe = *static_cast<scenario_probe *>(context);

    if (tick.index != probe.updates || tick.config.tick_rate != 60U || tick.index >= 4U)
        return (FT_ERR_INVALID_STATE);
    probe.actions[probe.updates++] = tick.actions;
    return (probe.update_error);
}

static int32_t read_probe(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    const scenario_probe &probe = *static_cast<const scenario_probe *>(context);

    if (ft_strcmp(query.entity, "player") != 0)
        return (FT_ERR_NOT_FOUND);
    value = probe.value;
    if (ft_strcmp(query.property, "updates") == 0)
    {
        value.kind = FT_INSPECTION_UNSIGNED;
        value.unsigned_value = probe.updates;
    }
    return (probe.read_error);
}

static ft_scenario_game probe_game(scenario_probe &probe)
{
    ft_scenario_game game = {};

    game.setup = setup_probe;
    game.context = &probe;
    game.callbacks.update = update_probe;
    game.source = {read_probe, &probe};
    game.supported_actions = (1ULL << 63U) | 1U;
    return (game);
}

static ft_scenario probe_scenario()
{
    return (ft_scenario{FT_SCENARIO_VERSION, "movement", "room", {60U, 42U, 7U},
        4U, nullptr, 0U, nullptr, 0U});
}

FT_TEST(test_development_scenario_run_order_edges_and_reset)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    const uint64_t high = 1ULL << 63U;
    const ft_scenario_action actions[] = {{0U, 63U, FT_TRUE}, {0U, 0U, FT_TRUE},
        {0U, 0U, FT_FALSE}, {1U, 63U, FT_TRUE}, {2U, 63U, FT_FALSE},
        {2U, 63U, FT_TRUE}, {3U, 63U, FT_FALSE}};
    ft_scenario_result result = {};
    ft_scenario_check checks[4] = {};
    ft_size_t index = 0U;

    while (index < 4U)
    {
        checks[index].tick = index;
        checks[index].query = {"player", "updates"};
        checks[index].minimum.kind = FT_INSPECTION_UNSIGNED;
        checks[index].minimum.unsigned_value = index + 1U;
        checks[index].maximum = checks[index].minimum;
        ++index;
    }
    scenario.actions = actions;
    scenario.action_count = 7U;
    scenario.checks = checks;
    scenario.check_count = 4U;
    index = 0U;
    while (index < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, probe_game(probe), result));
        FT_ASSERT_EQ(4U, result.completed_ticks);
        FT_ASSERT_EQ(4U, result.passed_checks);
        FT_ASSERT(result.failed_check == nullptr);
        FT_ASSERT_EQ(high, probe.actions[0].held);
        FT_ASSERT_EQ(high | 1U, probe.actions[0].pressed);
        FT_ASSERT_EQ(1U, probe.actions[0].released);
        FT_ASSERT_EQ(high, probe.actions[1].held);
        FT_ASSERT_EQ(0U, probe.actions[1].pressed | probe.actions[1].released);
        FT_ASSERT_EQ(high, probe.actions[2].held);
        FT_ASSERT_EQ(high, probe.actions[2].pressed);
        FT_ASSERT_EQ(high, probe.actions[2].released);
        FT_ASSERT_EQ(0U, probe.actions[3].held | probe.actions[3].pressed);
        FT_ASSERT_EQ(high, probe.actions[3].released);
        ++index;
        FT_ASSERT_EQ(index, probe.setups);
    }
    return (1);
}

FT_TEST(test_development_scenario_run_reports_first_difference)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    ft_scenario_result result = {};
    ft_scenario_check checks[3] = {};

    probe.value.kind = FT_INSPECTION_UNSIGNED;
    probe.value.unsigned_value = UINT64_MAX;
    checks[0] = {1U, {"player", "score"}, probe.value, probe.value};
    checks[1] = checks[0];
    --checks[1].minimum.unsigned_value;
    --checks[1].maximum.unsigned_value;
    checks[2] = checks[1];
    checks[2].query.entity = "unknown";
    scenario.checks = checks;
    scenario.check_count = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT_EQ(2U, result.completed_ticks);
    FT_ASSERT_EQ(2U, probe.updates);
    FT_ASSERT_EQ(1U, result.passed_checks);
    FT_ASSERT(result.failed_check == &checks[1]);
    FT_ASSERT_EQ(UINT64_MAX, result.actual.unsigned_value);
    checks[1].maximum = probe.value;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT(result.failed_check == &checks[2]);
    FT_ASSERT_EQ(FT_INSPECTION_UNSET, result.actual.kind);
    scenario.check_count = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT(result.failed_check == nullptr);
    return (1);
}

FT_TEST(test_development_scenario_run_typed_intervals)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    ft_scenario_result result = {};
    ft_scenario_check check = {0U, {"player", "value"}, {}, {}};

    scenario.checks = &check;
    scenario.check_count = 1U;
    probe.value.kind = FT_INSPECTION_SIGNED;
    probe.value.signed_value = INT64_MIN;
    check.minimum = probe.value;
    check.maximum = probe.value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, probe_game(probe), result));
    probe.value.kind = FT_INSPECTION_REAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(scenario, probe_game(probe), result));
    check.minimum = probe.value;
    check.maximum = probe.value;
    check.minimum.real_value = 4.49;
    check.maximum.real_value = 4.5;
    probe.value.real_value = 4.48;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(scenario, probe_game(probe), result));
    probe.value.real_value = 4.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, probe_game(probe), result));
    probe.value.kind = FT_INSPECTION_BOOLEAN;
    check.minimum = probe.value;
    check.maximum = probe.value;
    probe.value.boolean_value = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(scenario, probe_game(probe), result));
    check.maximum = probe.value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, probe_game(probe), result));
    return (1);
}

FT_TEST(test_development_scenario_run_callback_errors)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    ft_scenario_result result = {};
    ft_scenario_check check = {0U, {"player", "value"}, {}, {}};

    probe.setup_error = FT_ERR_CONFIGURATION;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT_EQ(0U, probe.updates);
    probe.setup_error = FT_ERR_SUCCESS;
    probe.update_error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT_EQ(0U, result.completed_ticks);
    probe.update_error = FT_ERR_SUCCESS;
    probe.read_error = FT_ERR_IO;
    check.minimum.kind = FT_INSPECTION_REAL;
    check.maximum = check.minimum;
    scenario.checks = &check;
    scenario.check_count = 1U;
    FT_ASSERT_EQ(FT_ERR_IO, development_run_scenario(scenario, probe_game(probe), result));
    FT_ASSERT_EQ(1U, result.completed_ticks);
    FT_ASSERT(result.failed_check == &check);
    scenario.check_count = 0U;
    ft_scenario_game game = probe_game(probe);

    game.source = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(scenario, game, result));
    FT_ASSERT_EQ(4U, result.completed_ticks);
    return (1);
}

FT_TEST(test_development_scenario_run_preflight_config_and_actions)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    ft_scenario_game game = probe_game(probe);
    ft_scenario_result result = {};
    ft_scenario_action actions[] = {{1U, 0U, FT_TRUE}, {2U, 0U, FT_FALSE}};

    ++scenario.version;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, development_run_scenario(scenario, game, result));
    scenario = probe_scenario();
    scenario.scene = "";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario = probe_scenario();
    scenario.name = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario = probe_scenario();
    scenario.ticks = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario = probe_scenario();
    scenario.config.tick_rate = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario = probe_scenario();
    game.setup = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    game = probe_game(probe);
    game.callbacks.update = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    game = probe_game(probe);
    scenario.action_count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario.actions = actions;
    actions[1].tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    actions[1].tick = 4U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    actions[1] = {2U, 64U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    actions[1] = {2U, 1U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, development_run_scenario(scenario, game, result));
    actions[1] = {2U, 0U, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    FT_ASSERT_EQ(0U, probe.setups);
    return (1);
}

FT_TEST(test_development_scenario_run_preflight_late_checks)
{
    scenario_probe probe = {};
    ft_scenario scenario = probe_scenario();
    ft_scenario_game game = probe_game(probe);
    ft_scenario_result result = {};
    ft_scenario_check checks[2] = {};

    scenario.check_count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    scenario.checks = checks;
    probe.value.kind = FT_INSPECTION_REAL;
    checks[0] = {1U, {"player", "score"}, probe.value, probe.value};
    ft_scenario_check &last = checks[1];

    last = checks[0];
    game.source.read = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    game = probe_game(probe);
    last.tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.tick = 4U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.tick = 3U;
    last.query.entity = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last = checks[0];
    last.query.property = "";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last = checks[0];
    last.minimum.real_value = 1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.minimum.real_value = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.minimum.real_value = 0.0;
    last.maximum.real_value = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.maximum.kind = FT_INSPECTION_BOOLEAN;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.minimum.kind = FT_INSPECTION_BOOLEAN;
    last.maximum.boolean_value = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    last.minimum = {};
    last.maximum = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_run_scenario(scenario, game, result));
    FT_ASSERT_EQ(0U, probe.setups);
    return (1);
}
