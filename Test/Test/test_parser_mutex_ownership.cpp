#include "test_parser_guard_fixture.hpp"
#include "test_parser_vector_probe.hpp"
#include "../../Modules/Parser/document_backend.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

// PR-F26
FT_TEST(test_parser_memory_document_source_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F32
FT_TEST(test_parser_memory_document_source_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F27
FT_TEST(test_parser_memory_document_sink_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F33
FT_TEST(test_parser_memory_document_sink_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-TS22
FT_TEST(test_parser_dom_node_mutex_cleanup)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_name("retained"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_attribute("key", "text"));
    FT_ASSERT(parser_adopt(owner, "child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner._name.is_initialised() && !owner._value.is_initialised());
    FT_ASSERT_EQ(0U, parser_vector_probe::count(owner._children));
    FT_ASSERT_EQ(0U, parser_vector_probe::count(owner._attribute_keys) + parser_vector_probe::count(owner._attribute_values));
    return (1);
}

// PR-F28
FT_TEST(test_parser_dom_node_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_name("retained"));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_STR_EQ("retained", owner.get_name().c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F34
FT_TEST(test_parser_dom_node_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_name("retained"));
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_STR_EQ("retained", owner.get_name().c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-TS23
FT_TEST(test_parser_dom_document_mutex_cleanup)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto root = parser_node("first");
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
    auto *installed = root.release();
    FT_ASSERT(owner.get_root() == installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner._root);
    return (1);
}

// PR-F29
FT_TEST(test_parser_dom_document_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto root = parser_node("first");
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
    auto *installed = root.release();
    FT_ASSERT(owner.get_root() == installed);
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT(owner.get_root() == installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F35
FT_TEST(test_parser_dom_document_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto root = parser_node("first");
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
    auto *installed = root.release();
    FT_ASSERT(owner.get_root() == installed);
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT(owner.get_root() == installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-TS24
FT_TEST(test_parser_dom_validation_report_mutex_cleanup)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(0U, parser_vector_probe::count(owner._errors));
    return (1);
}

// PR-F30
FT_TEST(test_parser_dom_validation_report_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_STR_EQ("invalid", owner.errors()[0].message.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F36
FT_TEST(test_parser_dom_validation_report_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_STR_EQ("invalid", owner.errors()[0].message.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-TS25
FT_TEST(test_parser_dom_schema_mutex_cleanup)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_ELEMENT, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(0U, parser_vector_probe::count(owner._rules));
    return (1);
}

// PR-F31
FT_TEST(test_parser_dom_schema_mutex_native_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_ELEMENT, FT_TRUE));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner._rules.size());
    FT_ASSERT_STR_EQ("child", owner._rules[0].path.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PR-F37
FT_TEST(test_parser_dom_schema_mutex_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_ELEMENT, FT_TRUE));
    const auto live = heap.control.allocation_slots;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U));
    const auto result = owner.enable_thread_safety();
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner._rules.size());
    FT_ASSERT_STR_EQ("child", owner._rules[0].path.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
