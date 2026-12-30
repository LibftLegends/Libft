#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Prefab/prefab.hpp"

FT_TEST(test_engine_prefab_definition_identity_and_storage)
{
    const ft_prefab_field field = {1U, 0, 0, 1};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_validate_prefab({0U, 1U, 0U, nullptr, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_validate_prefab({1U, 0U, 0U, nullptr, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_validate_prefab({1U, 1U, 0U, nullptr, 1U}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine_validate_prefab({1U, 1U, 0U, &field, SIZE_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_validate_prefab({UINT64_MAX, UINT64_MAX, UINT64_MAX,
        nullptr, 0U}));
    return (1);
}

FT_TEST(test_engine_prefab_definition_rejects_repeated_and_reserved_fields)
{
    ft_prefab_field fields[] = {{9U, 0, 0, 0}, {18U, 1, 0, 1}, {9U, 2, 1, 3}};
    const ft_prefab_definition definition = {5U, 3U, 0U, fields, 3U};

    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, engine_validate_prefab(definition));
    fields[2].id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_validate_prefab(definition));
    fields[2].id = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_validate_prefab(definition));
    return (1);
}

FT_TEST(test_engine_prefab_definition_default_bounds_and_reversed_ranges)
{
    ft_prefab_field field = {1U, 3, 5, 1};
    const ft_prefab_definition definition = {2U, 1U, 0U, &field, 1U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_validate_prefab(definition));
    field = {1U, INT64_MIN, INT64_MIN + 1, INT64_MAX};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine_validate_prefab(definition));
    field = {1U, INT64_MAX, INT64_MIN, INT64_MAX - 1};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine_validate_prefab(definition));
    field = {1U, INT64_MIN, INT64_MIN, INT64_MIN};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_validate_prefab(definition));
    return (1);
}

FT_TEST(test_engine_prefab_definition_lookup_errors_preserve_value)
{
    ft_prefab_instance instance = {};
    int64_t value = -83;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_prefab_value(instance, 0U, value));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine_prefab_value(instance, 1U, value));
    instance.count = FT_PREFAB_MAX_FIELDS + 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine_prefab_value(instance, 1U, value));
    FT_ASSERT_EQ(-83, value);
    return (1);
}

FT_TEST(test_engine_prefab_definition_maximum_distinct_fields_reverse_overrides)
{
    ft_entity_registry entities;
    ft_prefab_field fields[FT_PREFAB_MAX_FIELDS] = {};
    ft_prefab_value overrides[FT_PREFAB_MAX_FIELDS] = {};
    ft_prefab_instance instance = {};
    ft_size_t index = 0U;

    while (index < FT_PREFAB_MAX_FIELDS)
    {
        fields[index] = {index + 1U, 0, INT64_MIN, INT64_MAX};
        overrides[index] = {FT_PREFAB_MAX_FIELDS - index, -static_cast<int64_t>(index)};
        ++index;
    }
    const ft_prefab_definition definition = {1U, 2U, 0U, fields, FT_PREFAB_MAX_FIELDS};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, definition,
        {1U, 2U, overrides, FT_PREFAB_MAX_FIELDS}, instance));
    FT_ASSERT_EQ(FT_PREFAB_MAX_FIELDS, instance.count);
    index = 0U;
    while (index < FT_PREFAB_MAX_FIELDS)
    {
        int64_t value = 99;

        FT_ASSERT_EQ(fields[index].id, instance.values[index].id);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_prefab_value(instance, fields[index].id, value));
        FT_ASSERT_EQ(overrides[FT_PREFAB_MAX_FIELDS - index - 1U].value, value);
        ++index;
    }
    return (1);
}
