#include "prefab.hpp"

static ft_size_t find_field(const ft_prefab_field *fields, ft_size_t count,
    uint64_t id) noexcept
{
    ft_size_t index = 0U;

    while (index < count && fields[index].id != id)
        ++index;
    return (index);
}

int32_t engine_validate_prefab(const ft_prefab_definition &definition) noexcept
{
    if (!definition.id || !definition.revision || (definition.count && !definition.fields))
        return (FT_ERR_INVALID_ARGUMENT);
    if (definition.count > FT_PREFAB_MAX_FIELDS)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;

    while (index < definition.count)
    {
        const ft_prefab_field &field = definition.fields[index];

        if (!field.id || field.minimum > field.maximum)
            return (FT_ERR_INVALID_ARGUMENT);
        if (field.default_value < field.minimum || field.default_value > field.maximum)
            return (FT_ERR_OUT_OF_RANGE);
        if (find_field(definition.fields, index, field.id) != index)
            return (FT_ERR_ALREADY_EXISTS);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t apply_values(const ft_prefab_definition &definition,
    const ft_prefab_request &request, ft_prefab_instance &instance) noexcept
{
    ft_bool overridden[FT_PREFAB_MAX_FIELDS] = {};
    ft_size_t index = 0U;

    while (index < definition.count)
    {
        const ft_prefab_field &field = definition.fields[index];

        instance.values[index] = {field.id, field.default_value};
        ++index;
    }
    index = 0U;
    while (index < request.count)
    {
        const ft_prefab_value &change = request.overrides[index];
        const ft_size_t slot = find_field(definition.fields, definition.count, change.id);

        if (!change.id)
            return (FT_ERR_INVALID_ARGUMENT);
        if (slot == definition.count)
            return (FT_ERR_NOT_FOUND);
        if (overridden[slot])
            return (FT_ERR_ALREADY_EXISTS);
        const ft_prefab_field &field = definition.fields[slot];

        if (change.value < field.minimum || change.value > field.maximum)
            return (FT_ERR_OUT_OF_RANGE);
        overridden[slot] = FT_TRUE;
        instance.values[slot].value = change.value;
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

int32_t engine_spawn_prefab(ft_entity_registry &entities,
    const ft_prefab_definition &definition, const ft_prefab_request &request,
    ft_prefab_instance &output, const ft_resource_cache *assets) noexcept
{
    int32_t status = engine_validate_prefab(definition);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!request.entity_id || (request.count && !request.overrides)
        || (definition.asset_id && !assets))
        return (FT_ERR_INVALID_ARGUMENT);
    if (request.revision != definition.revision)
        return (FT_ERR_CONFIGURATION);
    if (request.count > FT_PREFAB_MAX_FIELDS)
        return (FT_ERR_OUT_OF_RANGE);
    ft_prefab_instance staged = {};

    staged.prefab_id = definition.id;
    staged.revision = definition.revision;
    staged.asset_id = definition.asset_id;
    staged.count = definition.count;
    status = apply_values(definition, request, staged);
    if (status == FT_ERR_SUCCESS && definition.asset_id)
        status = assets->find(definition.asset_id, staged.asset);
    // Creation is the last fallible step. Never commit or cancel unrelated removals.
    if (status == FT_ERR_SUCCESS)
        status = entities.create(request.entity_id, staged.entity);
    if (status == FT_ERR_SUCCESS)
        output = staged;
    return (status);
}

int32_t engine_prefab_value(const ft_prefab_instance &instance,
    uint64_t field_id, int64_t &output) noexcept
{
    if (!field_id)
        return (FT_ERR_INVALID_ARGUMENT);
    if (instance.count > FT_PREFAB_MAX_FIELDS)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;

    while (index < instance.count)
    {
        if (instance.values[index].id == field_id)
        {
            output = instance.values[index].value;
            return (FT_ERR_SUCCESS);
        }
        ++index;
    }
    return (FT_ERR_NOT_FOUND);
}
