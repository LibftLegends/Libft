#ifndef FT_INSPECTOR_HPP
# define FT_INSPECTOR_HPP

#include "../../Engine/Simulation/simulation.hpp"

constexpr uint32_t FT_INSPECTION_VERSION = 1U;

enum ft_inspection_kind : uint8_t
{
    FT_INSPECTION_UNSET,
    FT_INSPECTION_SIGNED,
    FT_INSPECTION_UNSIGNED,
    FT_INSPECTION_REAL,
    FT_INSPECTION_BOOLEAN
};

struct ft_inspection_value
{
    ft_inspection_kind kind;
    int64_t signed_value;
    uint64_t unsigned_value;
    double real_value;
    ft_bool boolean_value;
};

struct ft_inspection_query
{
    const char *entity;
    const char *property;
};

struct ft_inspection_source
{
    int32_t (*read)(const void *context, const ft_inspection_query &query,
        ft_inspection_value &value) noexcept;
    const void *context;
};

struct ft_inspection_sample
{
    uint32_t version;
    uint64_t completed_ticks;
    ft_simulation_config config;
    ft_inspection_value value;
};

int32_t development_inspect(const ft_simulation &simulation, ft_inspection_source source,
    ft_inspection_query query, ft_inspection_sample &output) noexcept;

#endif
