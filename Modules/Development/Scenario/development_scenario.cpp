#include "scenario.hpp"
#include <cmath>

static ft_bool scenario_ordered(const ft_inspection_value &lower,
    const ft_inspection_value &upper) noexcept
{
    if (lower.kind != upper.kind)
        return (FT_FALSE);
    if (lower.kind == FT_INSPECTION_SIGNED)
        return (lower.signed_value <= upper.signed_value);
    if (lower.kind == FT_INSPECTION_UNSIGNED)
        return (lower.unsigned_value <= upper.unsigned_value);
    if (lower.kind == FT_INSPECTION_REAL)
        return (std::isfinite(lower.real_value) && std::isfinite(upper.real_value)
            && lower.real_value <= upper.real_value);
    if (lower.kind == FT_INSPECTION_BOOLEAN)
        return (lower.boolean_value <= upper.boolean_value && upper.boolean_value <= FT_TRUE);
    return (FT_FALSE);
}

static ft_bool scenario_named(const char *name) noexcept
{
    return (name != nullptr && name[0] != '\0');
}

static int32_t scenario_validate(const ft_scenario &scenario, const ft_scenario_game &game) noexcept
{
    if (scenario.version != FT_SCENARIO_VERSION)
        return (FT_ERR_CONFIGURATION);
    if (!scenario_named(scenario.name) || !scenario_named(scenario.scene)
        || scenario.ticks == 0U || game.setup == nullptr
        || (scenario.action_count != 0U && scenario.actions == nullptr)
        || (scenario.check_count != 0U && (scenario.checks == nullptr || game.source.read == nullptr)))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;

    while (index < scenario.action_count)
    {
        const ft_scenario_action &action = scenario.actions[index];

        if (action.tick >= scenario.ticks || action.pressed > FT_TRUE || action.action_id >= 64U
            || (index != 0U && action.tick < scenario.actions[index - 1U].tick))
            return (FT_ERR_INVALID_ARGUMENT);
        if ((game.supported_actions & (1ULL << action.action_id)) == 0U)
            return (FT_ERR_CONFIGURATION);
        ++index;
    }
    index = 0U;
    while (index < scenario.check_count)
    {
        const ft_scenario_check &check = scenario.checks[index];

        if (check.tick >= scenario.ticks || !scenario_named(check.query.entity)
            || !scenario_named(check.query.property) || !scenario_ordered(check.minimum, check.maximum)
            || (index != 0U && check.tick < scenario.checks[index - 1U].tick))
            return (FT_ERR_INVALID_ARGUMENT);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static void scenario_apply(ft_simulation_actions &actions, const ft_scenario_action &action) noexcept
{
    const uint64_t mask = 1ULL << action.action_id;

    if (action.pressed && !(actions.held & mask))
    {
        actions.held |= mask;
        actions.pressed |= mask;
    }
    else if (!action.pressed && (actions.held & mask))
    {
        actions.held &= ~mask;
        actions.released |= mask;
    }
    return ;
}

int32_t development_run_scenario(const ft_scenario &scenario, const ft_scenario_game &game,
    ft_scenario_result &result) noexcept
{
    result = {};
    int32_t status = scenario_validate(scenario, game);
    ft_simulation simulation;

    if (status == FT_ERR_SUCCESS)
        status = simulation.initialize(scenario.config, game.callbacks, game.context);
    if (status == FT_ERR_SUCCESS)
        status = game.setup(game.context, scenario.scene, scenario.config);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t action_index = 0U;
    uint64_t held = 0U;

    while (result.completed_ticks < scenario.ticks)
    {
        const uint64_t tick = result.completed_ticks;
        ft_simulation_actions actions = {held, 0U, 0U};

        while (action_index < scenario.action_count && scenario.actions[action_index].tick == tick)
            scenario_apply(actions, scenario.actions[action_index++]);
        held = actions.held;
        status = simulation.submit(actions);
        if (status == FT_ERR_SUCCESS)
            status = simulation.step();
        if (status != FT_ERR_SUCCESS)
            return (status);
        ++result.completed_ticks;
        while (result.passed_checks < scenario.check_count
            && scenario.checks[result.passed_checks].tick == tick)
        {
            const ft_scenario_check &check = scenario.checks[result.passed_checks];
            ft_inspection_sample sample = {};

            status = development_inspect(simulation, game.source, check.query, sample);
            if (status != FT_ERR_SUCCESS || !scenario_ordered(check.minimum, sample.value)
                || !scenario_ordered(sample.value, check.maximum))
            {
                result.failed_check = &check;
                result.actual = sample.value;
                if (status != FT_ERR_SUCCESS)
                    return (status);
                return (FT_ERR_INVALID_STATE);
            }
            ++result.passed_checks;
        }
    }
    return (FT_ERR_SUCCESS);
}
