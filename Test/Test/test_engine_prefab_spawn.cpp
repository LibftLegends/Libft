#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Prefab/prefab.hpp"
#include "../../Modules/Memory/CMA/cma.hpp"

namespace
{
constexpr ft_prefab_field FIELDS[] = {{1U, 15, 1, 100}, {7U, 0, -50, 50}};
constexpr ft_prefab_definition ACTOR = {9U, 2U, 0U, FIELDS, 2U};

static int32_t reject(const ft_prefab_definition &definition,
    const ft_prefab_request &request, int32_t expected)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR, {99U, 2U, nullptr, 0U}, output));
    const ft_entity_handle previous = output.entity;

    FT_ASSERT_EQ(expected, engine_spawn_prefab(entities, definition, request, output));
    FT_ASSERT_EQ(1U, entities.size());
    FT_ASSERT_EQ(previous.index, output.entity.index);
    FT_ASSERT_EQ(previous.generation, output.entity.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.resolve(output.entity, id));
    FT_ASSERT_EQ(99U, id);
    FT_ASSERT_EQ(9U, output.prefab_id);
    FT_ASSERT_EQ(2U, output.revision);
    FT_ASSERT_EQ(0U, output.asset_id);
    FT_ASSERT_EQ(2U, output.count);
    FT_ASSERT_EQ(15, output.values[0].value);
    FT_ASSERT_EQ(0, output.values[1].value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR, {1U, 2U, nullptr, 0U}, output));
    return (1);
}

static int32_t during_visit(void *context, uint64_t, ft_entity_handle) noexcept
{
    ft_entity_registry &entities = *static_cast<ft_entity_registry *>(context);
    ft_prefab_instance output = {};

    return (engine_spawn_prefab(entities, ACTOR, {2U, 2U, nullptr, 0U}, output));
}
}

FT_TEST(test_engine_prefab_spawn_snapshot_independent_of_definition_and_siblings)
{
    ft_entity_registry entities;
    ft_prefab_instance first = {};
    ft_prefab_instance second = {};
    ft_prefab_field fields[] = {{1U, 15, 1, 100}, {7U, 0, -50, 50}};
    ft_prefab_definition definition = {9U, 2U, 0U, fields, 2U};
    ft_prefab_value change = {7U, -50};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, definition,
        {1U, 2U, &change, 1U}, first));
    FT_ASSERT_EQ(0, fields[1].default_value);
    change.value = 50;
    fields[0].default_value = 40;
    definition.revision = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, definition,
        {2U, 3U, nullptr, 0U}, second));
    FT_ASSERT_EQ(2U, first.revision);
    FT_ASSERT_EQ(3U, second.revision);
    FT_ASSERT_EQ(15, first.values[0].value);
    FT_ASSERT_EQ(-50, first.values[1].value);
    FT_ASSERT_EQ(40, second.values[0].value);
    FT_ASSERT_EQ(0, second.values[1].value);
    FT_ASSERT(first.entity.generation != second.entity.generation);
    return (1);
}

FT_TEST(test_engine_prefab_spawn_invalid_request_and_wrong_revision)
{
    const ft_prefab_value change = {1U, 30};

    FT_ASSERT_EQ(1, reject(ACTOR, {0U, 2U, nullptr, 0U}, FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT_EQ(1, reject(ACTOR, {1U, 2U, nullptr, 1U}, FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT_EQ(1, reject(ACTOR, {1U, 2U, &change, SIZE_MAX}, FT_ERR_OUT_OF_RANGE));
    FT_ASSERT_EQ(1, reject(ACTOR, {1U, 1U, nullptr, 0U}, FT_ERR_CONFIGURATION));
    FT_ASSERT_EQ(1, reject(ACTOR, {1U, 3U, nullptr, 0U}, FT_ERR_CONFIGURATION));
    FT_ASSERT_EQ(1, reject({}, {1U, 1U, nullptr, 0U}, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_engine_prefab_spawn_invalid_last_override_is_atomic)
{
    ft_prefab_value changes[] = {{1U, 100}, {7U, -51}};
    const ft_prefab_request request = {1U, 2U, changes, 2U};

    FT_ASSERT_EQ(1, reject(ACTOR, request, FT_ERR_OUT_OF_RANGE));
    changes[1].value = 51;
    FT_ASSERT_EQ(1, reject(ACTOR, request, FT_ERR_OUT_OF_RANGE));
    changes[1] = {0U, 0};
    FT_ASSERT_EQ(1, reject(ACTOR, request, FT_ERR_INVALID_ARGUMENT));
    changes[1] = {8U, 0};
    FT_ASSERT_EQ(1, reject(ACTOR, request, FT_ERR_NOT_FOUND));
    changes[1] = {1U, 50};
    FT_ASSERT_EQ(1, reject(ACTOR, request, FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_engine_prefab_spawn_duplicate_entity_and_output_alias)
{
    ft_entity_registry entities;
    ft_prefab_instance instance = {};
    const ft_prefab_value change = {7U, 50};

    FT_ASSERT_EQ(1, reject(ACTOR, {99U, 2U, &change, 1U}, FT_ERR_ALREADY_EXISTS));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR,
        {1U, 2U, &change, 1U}, instance));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR,
        {2U, 2U, instance.values, instance.count}, instance));
    FT_ASSERT_EQ(50, instance.values[1].value);
    FT_ASSERT_EQ(2U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_spawn_full_registry_pending_removal_and_slot_reuse)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR, {1U, 2U, nullptr, 0U}, output));
    const ft_entity_handle old = output.entity;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.defer_remove(old));
    FT_ASSERT_EQ(FT_ERR_FULL, engine_spawn_prefab(entities, ACTOR, {2U, 2U, nullptr, 0U}, output));
    FT_ASSERT_EQ(old.generation, output.entity.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.resolve(old, id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR, {2U, 2U, nullptr, 0U}, output));
    FT_ASSERT_EQ(old.index, output.entity.index);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, entities.resolve(old, id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.resolve(output.entity, id));
    FT_ASSERT_EQ(2U, id);
    return (1);
}

FT_TEST(test_engine_prefab_spawn_during_visit_rejected_then_retried)
{
    ft_entity_registry entities;
    ft_entity_handle existing = {};
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.create(1U, existing));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, entities.visit(during_visit, &entities));
    FT_ASSERT_EQ(1U, entities.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, ACTOR, {2U, 2U, nullptr, 0U}, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.defer_remove(existing));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.commit());
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_spawn_allocation_limit_and_empty_definition)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};
    const ft_prefab_definition empty = {UINT64_MAX, UINT64_MAX, 0U, nullptr, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t first = engine_spawn_prefab(entities, ACTOR, {1U, 2U, nullptr, 0U}, output);
    const int32_t second = engine_spawn_prefab(entities, empty,
        {UINT64_MAX, UINT64_MAX, nullptr, 0U}, output);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second);
    FT_ASSERT_EQ(UINT64_MAX, output.prefab_id);
    FT_ASSERT_EQ(UINT64_MAX, output.revision);
    FT_ASSERT_EQ(0U, output.asset.generation);
    FT_ASSERT_EQ(0U, output.count);
    FT_ASSERT_EQ(0U, output.values[0].id);
    return (1);
}

FT_TEST(test_engine_prefab_spawn_definition_errors_preserve_existing_instance)
{
    ft_prefab_field fields[] = {{1U, 0, INT64_MIN, INT64_MAX}, {1U, 1, 0, 1}};
    const ft_prefab_definition definition = {9U, 2U, 0U, fields, 2U};
    const ft_prefab_request request = {1U, 2U, nullptr, 0U};

    FT_ASSERT_EQ(1, reject(definition, request, FT_ERR_ALREADY_EXISTS));
    fields[1] = {2U, INT64_MAX, INT64_MIN, INT64_MAX - 1};
    FT_ASSERT_EQ(1, reject(definition, request, FT_ERR_OUT_OF_RANGE));
    fields[1] = {2U, 1, 1, 0};
    FT_ASSERT_EQ(1, reject(definition, request, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_engine_prefab_spawn_signed_extremes_and_snapshot_reuse)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};
    const ft_prefab_field field = {UINT64_MAX, INT64_MIN, INT64_MIN, INT64_MAX};
    const ft_prefab_definition definition = {1U, 1U, 0U, &field, 1U};
    const ft_prefab_value change = {UINT64_MAX, INT64_MAX};
    int64_t value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, definition,
        {1U, 1U, nullptr, 0U}, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_prefab_value(output, UINT64_MAX, value));
    FT_ASSERT_EQ(INT64_MIN, value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, definition,
        {2U, 1U, &change, 1U}, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_prefab_value(output, UINT64_MAX, value));
    FT_ASSERT_EQ(INT64_MAX, value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities,
        {2U, 1U, 0U, nullptr, 0U}, {3U, 1U, nullptr, 0U}, output));
    FT_ASSERT_EQ(0U, output.count);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine_prefab_value(output, UINT64_MAX, value));
    FT_ASSERT_EQ(INT64_MAX, value);
    return (1);
}
