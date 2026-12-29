#ifndef FT_SCENARIO_HPP
# define FT_SCENARIO_HPP

#include "../Inspector/inspector.hpp"

constexpr uint32_t FT_SCENARIO_VERSION = 1U;

struct ft_scenario_action
{
    uint64_t tick;
    uint32_t action_id;
    ft_bool pressed;
};

struct ft_scenario_check
{
    uint64_t tick;
    ft_inspection_query query;
    ft_inspection_value minimum;
    ft_inspection_value maximum;
};

struct ft_scenario
{
    uint32_t version;
    const char *name;
    const char *scene;
    ft_simulation_config config;
    uint64_t ticks;
    const ft_scenario_action *actions;
    ft_size_t action_count;
    const ft_scenario_check *checks;
    ft_size_t check_count;
};

struct ft_scenario_game
{
    void *context;
    int32_t (*setup)(void *context, const char *scene,
        const ft_simulation_config &config) noexcept;
    ft_simulation_callbacks callbacks;
    ft_inspection_source source;
    uint64_t supported_actions;
};

struct ft_scenario_result
{
    uint64_t completed_ticks;
    ft_size_t passed_checks;
    const ft_scenario_check *failed_check;
    ft_inspection_value actual;
};

int32_t development_run_scenario(const ft_scenario &scenario, const ft_scenario_game &game,
    ft_scenario_result &result) noexcept;

#endif
