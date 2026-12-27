#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/document.hpp"
#include "../../Modules/JSon/json_schema_evolution.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

namespace
{
struct schema_case
{
    json_schema_field fields[64]{};
    json_schema schema{};
    json_group group{};
    json_item items[64]{};
    char key[5] = "flag";
    char value[5] = "true";
    ft_size_t count = 0;
    test_cma_failure_controller control{};

    int32_t prepare(ft_size_t length)
    {
        // Indexing requires both 64 fields and 64 keyed items.
        group.items = items;
        ft_size_t index = 0;
        while (index < length)
        {
            items[index].key = key;
            items[index].value = value;
            if (index + 1U < length)
                items[index].next = &items[index + 1U];
            ++index;
        }
        schema.fields = fields;
        if (json_group_enable_thread_safety(&group) != FT_ERR_SUCCESS
            || json_schema_enable_thread_safety(&schema) != FT_ERR_SUCCESS)
            return (0);
        while (count < length)
        {
            auto &field = fields[count];
            field.key = key;
            field.type = JSON_BOOL;
            field.required = FT_TRUE;
            if (count + 1U < length)
                field.next = &fields[count + 1U];
            if (json_schema_field_enable_thread_safety(&field) != FT_ERR_SUCCESS)
                return (0);
            ++count;
        }
        return (1);
    }

    int32_t observe()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~schema_case()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        while (count)
        {
            --count;
            (void)json_schema_field_disable_thread_safety(&fields[count]);
        }
        (void)json_schema_disable_thread_safety(&schema);
        (void)json_group_disable_thread_safety(&group);
    }
};

using migration = ft_function<int32_t(json_document &)>;
thread_local int32_t visits = 0;

int32_t visit(json_document &)
{
    ++visits;
    return (FT_ERR_SUCCESS);
}
}

// JSC-01a
FT_TEST(test_json_schema_linear_boundary)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(63U));
    FT_ASSERT_EQ(1, f.observe());
    FT_ASSERT(json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(0U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.schema._error_code);
    return (1);
}

// JSC-01b
FT_TEST(test_json_schema_snapshot_boundary)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(64U));
    FT_ASSERT_EQ(1, f.observe());
    FT_ASSERT(json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.schema._error_code);
    return (1);
}

// JSC-02
FT_TEST(test_json_schema_missing_key)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(1U));
    f.fields[0].key = ft_nullptr;
    FT_ASSERT(!json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.schema._error_code);
    return (1);
}

// JSC-03
FT_TEST(test_json_schema_missing_group)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(1U));
    f.schema._error_code = FT_ERR_INTERNAL;
    FT_ASSERT(!json_validate_schema(ft_nullptr, f.schema));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, f.schema._error_code);
    return (1);
}

// JSC-05
FT_TEST(test_json_schema_optional_linear)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(1U));
    f.fields[0].key = "absent";
    f.fields[0].required = FT_FALSE;
    FT_ASSERT(json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.schema._error_code);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, f.group._error_code);
    return (1);
}

// JSC-06
FT_TEST(test_json_schema_fallback_missing)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(64U));
    f.fields[0].key = "absent";
    FT_ASSERT_EQ(1, f.observe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT(!json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(f.control.denied_size > 0U);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, f.schema._error_code);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, f.group._error_code);
    return (1);
}

// JSC-07
FT_TEST(test_json_schema_fallback_type)
{
    schema_case f;
    FT_ASSERT_EQ(1, f.prepare(64U));
    f.fields[0].type = JSON_NUMBER;
    FT_ASSERT_EQ(1, f.observe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT(!json_validate_schema(&f.group, f.schema));
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(f.control.denied_size > 0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.fields[0]._error_code);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.schema._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.group._error_code);
    return (1);
}

// JSE-01
FT_TEST(test_json_schema_null_version)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.01"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, json_get_latest_schema_version(name, ft_nullptr));
    return (1);
}

// JSE-02a
FT_TEST(test_json_schema_empty_name)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize(""));
    const migration callback(visit);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_register_schema_migration(name, 0, 1, callback));
    return (1);
}

// JSE-02b
FT_TEST(test_json_schema_invalid_apply)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("invalid name"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_apply_schema_migrations(document, name, 0, 1));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-02c
FT_TEST(test_json_schema_invalid_query)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("invalid name"));
    int32_t latest = 99;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(99, latest);
    return (1);
}

// JSE-03a
FT_TEST(test_json_schema_negative_start)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.03a"));
    const migration callback(visit);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_register_schema_migration(name, -1, 1, callback));
    int32_t latest = 99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(99, latest);
    return (1);
}

// JSE-03b
FT_TEST(test_json_schema_equal_step)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.03b"));
    const migration callback(visit);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_register_schema_migration(name, 1, 1, callback));
    int32_t latest = 99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(99, latest);
    return (1);
}

// JSE-03c
FT_TEST(test_json_schema_backwards_step)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.03c"));
    const migration callback(visit);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_register_schema_migration(name, 2, 1, callback));
    int32_t latest = 99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(99, latest);
    return (1);
}

// JSE-04a
FT_TEST(test_json_schema_negative_current)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.04a"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    int32_t step = 0;
    while (step < 2)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, step, step + 1, callback));
        ++step;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_apply_schema_migrations(document, name, -1, 1));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-04b
FT_TEST(test_json_schema_backwards_apply)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.04b"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    int32_t step = 0;
    while (step < 2)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, step, step + 1, callback));
        ++step;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_apply_schema_migrations(document, name, 1, 0));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-05
FT_TEST(test_json_schema_unknown_route)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.05"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_apply_schema_migrations(document, name, 0, 1));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-06
FT_TEST(test_json_schema_no_op)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.06"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_apply_schema_migrations(document, name, 1, 1));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-07
FT_TEST(test_json_schema_callback_error)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.07"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    const migration fail([](json_document &) -> int32_t
    {
        ++visits;
        return (FT_ERR_IO);
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, 0, 1, fail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, 1, 2, callback));
    FT_ASSERT_EQ(FT_ERR_IO, json_apply_schema_migrations(document, name, 0, 2));
    FT_ASSERT_EQ(1, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-08a
FT_TEST(test_json_schema_prefix)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.08a"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    int32_t step = 0;
    while (step < 2)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, step, step + 1, callback));
        ++step;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_apply_schema_migrations(document, name, 0, 1));
    FT_ASSERT_EQ(1, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-08b
FT_TEST(test_json_schema_beyond_latest)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.08b"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    int32_t step = 0;
    while (step < 2)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, step, step + 1, callback));
        ++step;
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_apply_schema_migrations(document, name, 0, 3));
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-09
FT_TEST(test_json_schema_empty_callback)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.09"));
    const migration callback;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_register_schema_migration(name, 0, 1, callback));
    int32_t latest = 99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(99, latest);
    return (1);
}

// JSE-10
FT_TEST(test_json_schema_plan_growth)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.10"));
    json_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    auto *group = document.create_group("existing");
    FT_ASSERT(group != ft_nullptr);
    document.append_group(group);
    visits = 0;
    const migration callback(visit);
    int32_t step = 0;
    while (step < 9)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, step, step + 1, callback));
        ++step;
    }
    int32_t latest = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(9, latest);
    cma_set_alloc_limit(1U);
    const auto error = json_apply_schema_migrations(document, name, 0, 9);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(0, visits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_apply_schema_migrations(document, name, 0, 9));
    FT_ASSERT_EQ(9, visits);
    FT_ASSERT(document.get_groups() == group);
    return (1);
}

// JSE-11
FT_TEST(test_json_schema_query_lock)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("test.boundary.11"));
    const migration callback(visit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_register_schema_migration(name, 0, 1, callback));
    int32_t latest = 99;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = json_get_latest_schema_version(name, &latest);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(99, latest);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_get_latest_schema_version(name, &latest));
    FT_ASSERT_EQ(1, latest);
    return (1);
}
