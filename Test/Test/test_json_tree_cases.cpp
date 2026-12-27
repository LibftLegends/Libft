#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/json_internal.hpp"
#include "../../Modules/JSon/document.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "test_isolated_case.hpp"

namespace
{
struct tree_case
{
    test_cma_failure_controller control{};
    json_group *groups = ft_nullptr;
    json_item *items = ft_nullptr;
    json_group *parsed = ft_nullptr;
    char *bytes = ft_nullptr;

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~tree_case()
    {
        if (items)
            json_free_items(items);
        if (groups)
            json_free_groups(groups);
        if (parsed)
            json_free_groups(parsed);
        cma_free(bytes);
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};
}

int32_t json_tree_child(int32_t id)
{
    tree_case f;
    if (!f.begin())
        return (1);
    if (id == 1)
        pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    else if (id != 2 || test_cma_failure_controller_fail_on_call(
            f.control, TEST_CMA_FAILURE_ALLOCATE, 1U) != FT_ERR_SUCCESS)
        return (2);
    const auto status = json_group_list_enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    if (!consumed || status != FT_ERR_NO_MEMORY || f.control.allocation_slots)
        return (3);
    if (id == 2 && f.control.denied_size != sizeof(pt_recursive_mutex))
        return (4);
    if (json_group_list_lock_manual() != FT_ERR_SUCCESS
        || json_group_list_unlock_manual() != FT_ERR_SUCCESS)
        return (5);
    if (json_group_list_enable_thread_safety() != FT_ERR_SUCCESS
        || json_group_list_disable_thread_safety() != FT_ERR_SUCCESS)
        return (6);
    if (f.control.allocation_slots)
        return (7);
    return (0);
}

// JFT-01
FT_TEST(test_json_tree_release_items)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.items = json_create_item("a", "first");
    FT_ASSERT(f.items && f.items->_mutex);
    f.items->next = json_create_item("b", "second");
    FT_ASSERT(f.items->next && f.items->next->_mutex);
    FT_ASSERT(f.control.allocation_slots >= 8U);
    json_free_items(f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFT-02
FT_TEST(test_json_tree_release_groups)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.groups = json_create_json_group("a");
    FT_ASSERT(f.groups);
    f.groups->next = json_create_json_group("b");
    FT_ASSERT(f.groups->next);
    f.groups->items = json_create_item("one", "first");
    f.groups->next->items = json_create_item("two", "second");
    FT_ASSERT(f.groups->items && f.groups->next->items);
    FT_ASSERT(f.control.allocation_slots >= 14U);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFT-03a
FT_TEST(test_json_tree_null_items)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_free_items(ft_nullptr);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.control.allocation_attempts);
    return (1);
}

// JFT-03b
FT_TEST(test_json_tree_null_groups)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_free_groups(ft_nullptr);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.control.allocation_attempts);
    return (1);
}

// JTS-05a
FT_TEST(test_json_tree_group_disabled_lock)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.groups = json_create_json_group("name");
    FT_ASSERT(f.groups);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_disable_thread_safety(f.groups));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, json_group_lock(f.groups));
    return (1);
}

// JTS-01
FT_TEST(test_json_tree_group_native)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.groups = json_create_json_group("name");
    FT_ASSERT(f.groups);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_disable_thread_safety(f.groups));
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = json_group_enable_thread_safety(f.groups);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(f.groups)->_mutex);
    FT_ASSERT_STR_EQ("name", f.groups->name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_enable_thread_safety(f.groups));
    FT_ASSERT((f.groups)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_disable_thread_safety(f.groups));
    return (1);
}

// JTS-06a
FT_TEST(test_json_tree_group_outer)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.groups = json_create_json_group("name");
    FT_ASSERT(f.groups);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_disable_thread_safety(f.groups));
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = json_group_enable_thread_safety(f.groups);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(f.groups)->_mutex);
    FT_ASSERT_STR_EQ("name", f.groups->name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_enable_thread_safety(f.groups));
    FT_ASSERT((f.groups)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_disable_thread_safety(f.groups));
    return (1);
}

// JTS-05b
FT_TEST(test_json_tree_item_disabled_lock)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.items = json_create_item("key", "text");
    FT_ASSERT(f.items);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_disable_thread_safety(f.items));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, json_item_lock(f.items));
    return (1);
}

// JTS-02
FT_TEST(test_json_tree_item_native)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.items = json_create_item("key", "text");
    FT_ASSERT(f.items);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_disable_thread_safety(f.items));
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = json_item_enable_thread_safety(f.items);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(f.items)->_mutex);
    FT_ASSERT_STR_EQ("text", f.items->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_enable_thread_safety(f.items));
    FT_ASSERT((f.items)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_disable_thread_safety(f.items));
    return (1);
}

// JTS-06b
FT_TEST(test_json_tree_item_outer)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    f.items = json_create_item("key", "text");
    FT_ASSERT(f.items);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_disable_thread_safety(f.items));
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = json_item_enable_thread_safety(f.items);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(f.items)->_mutex);
    FT_ASSERT_STR_EQ("text", f.items->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_enable_thread_safety(f.items));
    FT_ASSERT((f.items)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_item_disable_thread_safety(f.items));
    return (1);
}

// JTS-03a
FT_TEST(test_json_tree_schema_native)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_schema_field field{};
    field.key = "name";
    field.type = JSON_STRING;
    json_schema obj{};
    obj.fields = &field;
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = json_schema_enable_thread_safety(&obj);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(&obj)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_enable_thread_safety(&obj));
    FT_ASSERT((&obj)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_disable_thread_safety(&obj));
    return (1);
}

// JTS-06c
FT_TEST(test_json_tree_schema_outer)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_schema_field field{};
    field.key = "name";
    field.type = JSON_STRING;
    json_schema obj{};
    obj.fields = &field;
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = json_schema_enable_thread_safety(&obj);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(&obj)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_enable_thread_safety(&obj));
    FT_ASSERT((&obj)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_disable_thread_safety(&obj));
    return (1);
}

// JTS-03b
FT_TEST(test_json_tree_schema_field_native)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_schema_field field{};
    field.key = "name";
    field.type = JSON_STRING;
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = json_schema_field_enable_thread_safety(&field);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(&field)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_field_enable_thread_safety(&field));
    FT_ASSERT((&field)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_field_disable_thread_safety(&field));
    return (1);
}

// JTS-06d
FT_TEST(test_json_tree_schema_field_outer)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    json_schema_field field{};
    field.key = "name";
    field.type = JSON_STRING;
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = json_schema_field_enable_thread_safety(&field);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT(!(&field)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_field_enable_thread_safety(&field));
    FT_ASSERT((&field)->_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_schema_field_disable_thread_safety(&field));
    return (1);
}

// JTS-04
FT_TEST(test_json_tree_global_native)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_json));
    return (1);
}

// JTS-06e
FT_TEST(test_json_tree_global_outer)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_json));
    return (1);
}

// JTS-07
FT_TEST(test_json_tree_failed_adoption_item)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT(!doc.is_thread_safe());
    auto *group = doc.create_group("existing");
    FT_ASSERT(group);
    doc.append_group(group);
    tree_case f;
    f.items = doc.create_item("detached", "text");
    FT_ASSERT(f.items);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.add_item(group, f.items);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    const ft_bool linked = group->items == f.items;
    if (linked)
        f.items = ft_nullptr;
    FT_ASSERT(!linked && doc.get_groups() == group && !group->items);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    doc.add_item(group, f.items);
    FT_ASSERT(group->items == f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    return (1);
}

// JTS-08
FT_TEST(test_json_tree_failed_adoption_group)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT(!doc.is_thread_safe());
    auto *group = doc.create_group("existing");
    FT_ASSERT(group);
    doc.append_group(group);
    tree_case f;
    f.groups = doc.create_group("detached");
    FT_ASSERT(f.groups);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_group_list_enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.append_group(f.groups);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    (void)json_group_list_disable_thread_safety();
    const ft_bool linked = group->next == f.groups;
    if (linked)
        f.groups = ft_nullptr;
    FT_ASSERT(!linked && doc.get_groups() == group && !group->next);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    doc.append_group(f.groups);
    FT_ASSERT(group->next == f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    return (1);
}

// JFIO-01
FT_TEST(test_json_tree_empty_counted_writer)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    ft_size_t length = 99;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_write_buffer(ft_nullptr, f.bytes, length));
    FT_ASSERT(f.bytes);
    FT_ASSERT_EQ(4U, length);
    FT_ASSERT_STR_EQ("{\n}\n", f.bytes);
    cma_free(f.bytes);
    f.bytes = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFIO-02
FT_TEST(test_json_tree_quoted_group)
{
    tree_case f;
    f.groups = json_create_json_group("a\"b");
    FT_ASSERT(f.groups);
    f.groups->items = json_create_item("key", "text");
    FT_ASSERT(f.groups->items);
    f.bytes = json_write_to_string(f.groups);
    FT_ASSERT(f.bytes && std::strstr(f.bytes, "a\\\"b"));
    f.parsed = json_read_from_string(f.bytes);
    FT_ASSERT(f.parsed);
    auto *group = json_find_group(f.parsed, "a\"b");
    FT_ASSERT(group);
    auto *item = json_find_item(group, "key");
    FT_ASSERT(item);
    FT_ASSERT_STR_EQ("text", item->value);
    return (1);
}

// JFIO-03
FT_TEST(test_json_tree_backslash_key)
{
    tree_case f;
    f.groups = json_create_json_group("sample");
    FT_ASSERT(f.groups);
    f.groups->items = json_create_item("a\\b", "text");
    FT_ASSERT(f.groups->items);
    f.bytes = json_write_to_string(f.groups);
    FT_ASSERT(f.bytes && std::strstr(f.bytes, "a\\\\b"));
    f.parsed = json_read_from_string(f.bytes);
    FT_ASSERT(f.parsed);
    auto *group = json_find_group(f.parsed, "sample");
    FT_ASSERT(group);
    auto *item = json_find_item(group, "a\\b");
    FT_ASSERT(item);
    FT_ASSERT_STR_EQ("text", item->value);
    return (1);
}

// JFIO-04
FT_TEST(test_json_tree_newline_text)
{
    tree_case f;
    f.groups = json_create_json_group("sample");
    FT_ASSERT(f.groups);
    f.groups->items = json_create_item("key", "a\nb");
    FT_ASSERT(f.groups->items);
    f.bytes = json_write_to_string(f.groups);
    FT_ASSERT(f.bytes && std::strstr(f.bytes, "a\\nb"));
    f.parsed = json_read_from_string(f.bytes);
    FT_ASSERT(f.parsed);
    auto *group = json_find_group(f.parsed, "sample");
    FT_ASSERT(group);
    auto *item = json_find_item(group, "key");
    FT_ASSERT(item);
    FT_ASSERT_STR_EQ("a\nb", item->value);
    return (1);
}

// JFIO-05
FT_TEST(test_json_tree_multibyte_text)
{
    tree_case f;
    f.groups = json_create_json_group("sample");
    FT_ASSERT(f.groups);
    f.groups->items = json_create_item("key", "\xc3\xa9");
    FT_ASSERT(f.groups->items);
    f.bytes = json_write_to_string(f.groups);
    FT_ASSERT(f.bytes && std::strstr(f.bytes, "\xc3\xa9"));
    f.parsed = json_read_from_string(f.bytes);
    FT_ASSERT(f.parsed);
    auto *group = json_find_group(f.parsed, "sample");
    FT_ASSERT(group);
    auto *item = json_find_item(group, "key");
    FT_ASSERT(item);
    FT_ASSERT_STR_EQ("\xc3\xa9", item->value);
    return (1);
}

// JFIO-06
FT_TEST(test_json_tree_deny_group_text)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char input[] = "{\"g\":{\"k\":\"v\"}}";
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT(f.control.allocation_slots >= 1U);
    FT_ASSERT(f.control.allocations[0].memory_pointer == f.groups->name);
    FT_ASSERT_EQ(2U, f.control.allocations[0].size);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    const auto target = f.control.allocation_attempts + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    f.groups = json_read_from_string(input);
    FT_ASSERT(!f.groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(2U, f.control.denied_size);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT_STR_EQ("v", f.groups->items->value);
    return (1);
}

// JFIO-07
FT_TEST(test_json_tree_deny_item_key)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char input[] = "{\"g\":{\"k\":\"v\"}}";
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT(f.control.allocation_slots >= 2U);
    FT_ASSERT(f.control.allocations[1].memory_pointer == f.groups->items->key);
    FT_ASSERT_EQ(2U, f.control.allocations[1].size);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    const auto target = f.control.allocation_attempts + 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    f.groups = json_read_from_string(input);
    FT_ASSERT(!f.groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(2U, f.control.denied_size);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT_STR_EQ("v", f.groups->items->value);
    return (1);
}

// JFIO-08
FT_TEST(test_json_tree_deny_item_value)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char input[] = "{\"g\":{\"k\":\"v\"}}";
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT(f.control.allocation_slots >= 3U);
    FT_ASSERT(f.control.allocations[2].memory_pointer == f.groups->items->value);
    FT_ASSERT_EQ(2U, f.control.allocations[2].size);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    const auto target = f.control.allocation_attempts + 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    f.groups = json_read_from_string(input);
    FT_ASSERT(!f.groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(2U, f.control.denied_size);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT_STR_EQ("v", f.groups->items->value);
    return (1);
}

// JFIO-09
FT_TEST(test_json_tree_deny_item_object)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char input[] = "{\"g\":{\"k\":\"v\"}}";
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT(f.control.allocation_slots >= 4U);
    FT_ASSERT(f.control.allocations[3].memory_pointer == f.groups->items);
    FT_ASSERT_EQ(sizeof(json_item), f.control.allocations[3].size);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    const auto target = f.control.allocation_attempts + 4U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    f.groups = json_read_from_string(input);
    FT_ASSERT(!f.groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(json_item), f.control.denied_size);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT_STR_EQ("v", f.groups->items->value);
    return (1);
}

// JFIO-10
FT_TEST(test_json_tree_deny_group_object)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char input[] = "{\"g\":{\"k\":\"v\"}}";
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT(f.control.allocation_slots >= 6U);
    FT_ASSERT(f.control.allocations[5].memory_pointer == f.groups);
    FT_ASSERT_EQ(sizeof(json_group), f.control.allocations[5].size);
    json_free_groups(f.groups);
    f.groups = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    const auto target = f.control.allocation_attempts + 6U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    f.groups = json_read_from_string(input);
    FT_ASSERT(!f.groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(json_group), f.control.denied_size);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    f.groups = json_read_from_string(input);
    FT_ASSERT(f.groups && f.groups->items);
    FT_ASSERT_STR_EQ("v", f.groups->items->value);
    return (1);
}

// JFIO-11
FT_TEST(test_json_tree_signed_maximum)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char value[] = "9223372036854775807";
    f.items = json_create_item("key", value);
    FT_ASSERT(f.items);
    FT_ASSERT_STR_EQ(value, f.items->value);
    FT_ASSERT(!f.items->is_big_number && !f.items->big_number);
    json_free_items(f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFIO-12
FT_TEST(test_json_tree_signed_minimum)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char value[] = "-9223372036854775808";
    f.items = json_create_item("key", value);
    FT_ASSERT(f.items);
    FT_ASSERT_STR_EQ(value, f.items->value);
    FT_ASSERT(!f.items->is_big_number && !f.items->big_number);
    json_free_items(f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFIO-13
FT_TEST(test_json_tree_signed_below_minimum)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char value[] = "-9223372036854775809";
    f.items = json_create_item("key", value);
    FT_ASSERT(f.items);
    FT_ASSERT_STR_EQ(value, f.items->value);
    FT_ASSERT(f.items->is_big_number && f.items->big_number);
    FT_ASSERT(f.items->big_number->is_negative());
    FT_ASSERT_STR_EQ(value + 1, f.items->big_number->c_str());
    json_free_items(f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JFIO-14
FT_TEST(test_json_tree_signed_above_maximum)
{
    tree_case f;
    FT_ASSERT_EQ(1, f.begin());
    const char value[] = "9223372036854775808";
    f.items = json_create_item("key", value);
    FT_ASSERT(f.items);
    FT_ASSERT_STR_EQ(value, f.items->value);
    FT_ASSERT(f.items->is_big_number && f.items->big_number);
    FT_ASSERT_STR_EQ(value, f.items->big_number->c_str());
    json_free_items(f.items);
    f.items = ft_nullptr;
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}
