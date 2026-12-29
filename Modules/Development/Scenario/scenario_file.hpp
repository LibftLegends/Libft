#ifndef FT_SCENARIO_FILE_HPP
# define FT_SCENARIO_FILE_HPP

#include "scenario.hpp"

constexpr ft_size_t FT_SCENARIO_FILE_BYTES = 65536U;
constexpr ft_size_t FT_SCENARIO_FILE_ACTIONS = 512U;
constexpr ft_size_t FT_SCENARIO_FILE_CHECKS = 256U;
constexpr ft_size_t FT_SCENARIO_NAME_BYTES = 64U;
constexpr uint64_t FT_SCENARIO_FILE_TICKS = 1000000U;

struct ft_scenario_binding
{
    const char *name;
    uint32_t action_id;
};

struct ft_scenario_property
{
    ft_inspection_query query;
    ft_inspection_kind kind;
};

struct ft_scenario_schema
{
    const char *scene;
    uint32_t tick_rate;
    uint64_t content_version;
    const ft_scenario_binding *actions;
    ft_size_t action_count;
    const ft_scenario_property *properties;
    ft_size_t property_count;
};

// Keep this storage and the schema strings alive until all results have been read.
struct ft_scenario_storage
{
    char name[FT_SCENARIO_NAME_BYTES];
    ft_scenario_action actions[FT_SCENARIO_FILE_ACTIONS];
    ft_scenario_check checks[FT_SCENARIO_FILE_CHECKS];
    uint32_t check_lines[FT_SCENARIO_FILE_CHECKS];
};

// Input is a counted span. On failure only error_line changes (zero for schema errors).
int32_t development_parse_scenario(const char *text, ft_size_t length,
    const ft_scenario_schema &schema, ft_scenario_storage &storage,
    ft_scenario &output, uint32_t &error_line) noexcept;

#endif
