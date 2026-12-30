#ifndef FT_ENGINE_PREFAB_HPP
# define FT_ENGINE_PREFAB_HPP

#include "../Entity/entity_registry.hpp"
#include "../Resource/resource.hpp"

constexpr ft_size_t FT_PREFAB_MAX_FIELDS = 32U;

struct ft_prefab_field
{
    uint64_t id;
    int64_t default_value;
    int64_t minimum;
    int64_t maximum;
};

struct ft_prefab_value
{
    uint64_t id;
    int64_t value;
};

// The game owns these definitions. An asset ID of zero means no asset.
struct ft_prefab_definition
{
    uint64_t id;
    uint64_t revision;
    uint64_t asset_id;
    const ft_prefab_field *fields;
    ft_size_t count;
};

struct ft_prefab_request
{
    uint64_t entity_id;
    uint64_t revision;
    const ft_prefab_value *overrides;
    ft_size_t count;
};

// A value snapshot. Neither handle owns or pins its target.
struct ft_prefab_instance
{
    uint64_t prefab_id;
    uint64_t revision;
    uint64_t asset_id;
    ft_entity_handle entity;
    ft_resource_handle asset;
    ft_size_t count;
    ft_prefab_value values[FT_PREFAB_MAX_FIELDS];
};

int32_t engine_validate_prefab(const ft_prefab_definition &definition) noexcept;
int32_t engine_spawn_prefab(ft_entity_registry &entities,
    const ft_prefab_definition &definition, const ft_prefab_request &request,
    ft_prefab_instance &output, const ft_resource_cache *assets = nullptr) noexcept;
int32_t engine_prefab_value(const ft_prefab_instance &instance,
    uint64_t field_id, int64_t &output) noexcept;

#endif
