#include "test_parser_dom_fixture.hpp"

// PF-88-01
FT_TEST(test_parser_allocation_attribute_copy_object)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    std::unique_ptr<ft_string> copy(node.get_attribute(key));
    FT_ASSERT(!copy);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.denied_size);
    FT_ASSERT(f.original_pair());
    copy.reset(node.get_attribute(key));
    FT_ASSERT(copy);
    FT_ASSERT_STR_EQ("prior", copy->c_str());
    return (1);
}

// PF-88-02
FT_TEST(test_parser_allocation_attribute_copy_bytes)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    std::unique_ptr<ft_string> copy(node.get_attribute(key));
    FT_ASSERT(!copy);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(11U, heap.control.denied_size);
    FT_ASSERT(f.original_pair());
    copy.reset(node.get_attribute(key));
    FT_ASSERT(copy);
    FT_ASSERT_STR_EQ("prior", copy->c_str());
    return (1);
}

// PF-88-03
FT_TEST(test_parser_allocation_name_cstring)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char payload[] = "new backing buffer for replacement";
    const auto *bytes = node.get_name().c_str();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto reallocations = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.set_name(payload));
    FT_ASSERT_EQ(attempts + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(reallocations + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(bytes == node.get_name().c_str());
    FT_ASSERT_STR_EQ("root", node.get_name().c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(payload));
    FT_ASSERT_STR_EQ(payload, node.get_name().c_str());
    return (1);
}

// PF-88-04
FT_TEST(test_parser_allocation_value_cstring)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char payload[] = "new backing buffer for replacement";
    const auto *bytes = node.get_value().c_str();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto reallocations = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.set_value(payload));
    FT_ASSERT_EQ(attempts + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(reallocations + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(bytes == node.get_value().c_str());
    FT_ASSERT_STR_EQ("old", node.get_value().c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(payload));
    FT_ASSERT_STR_EQ(payload, node.get_value().c_str());
    return (1);
}

// PF-88-14
FT_TEST(test_parser_allocation_name_counted)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char payload[] = "new backing buffer for replacement";
    ft_string counted;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, counted.initialize(payload));
    const auto *bytes = node.get_name().c_str();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto reallocations = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.set_name(counted));
    FT_ASSERT_EQ(attempts + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(reallocations + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(bytes == node.get_name().c_str());
    FT_ASSERT_STR_EQ("root", node.get_name().c_str());
    FT_ASSERT_STR_EQ(payload, counted.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(counted));
    FT_ASSERT_STR_EQ(payload, node.get_name().c_str());
    return (1);
}

// PF-88-15
FT_TEST(test_parser_allocation_value_counted)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char payload[] = "new backing buffer for replacement";
    ft_string counted;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, counted.initialize(payload));
    const auto *bytes = node.get_value().c_str();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto reallocations = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.set_value(counted));
    FT_ASSERT_EQ(attempts + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(reallocations + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(bytes == node.get_value().c_str());
    FT_ASSERT_STR_EQ("old", node.get_value().c_str());
    FT_ASSERT_STR_EQ(payload, counted.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(counted));
    FT_ASSERT_STR_EQ(payload, node.get_value().c_str());
    return (1);
}

// PF-88-18
FT_TEST(test_parser_allocation_attribute_cstring)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char payload[] = "new backing buffer for replacement";
    const auto *bytes = node.get_attribute_values()[0].c_str();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    const auto reallocations = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute("key", payload));
    FT_ASSERT_EQ(attempts + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(reallocations + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(bytes == node.get_attribute_values()[0].c_str());
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute("key", payload));
    FT_ASSERT_STR_EQ(payload, node.get_attribute_values()[0].c_str());
    FT_ASSERT_EQ(1U, node.get_attribute_values().size());
    FT_ASSERT_EQ(1U, node.get_attribute_keys().size());
    return (1);
}

// PF-88-05
FT_TEST(test_parser_allocation_attribute_new_cstring_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute("alpha", "fresh"));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute("alpha", "fresh"));
    FT_ASSERT_EQ(2U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(2U, node.get_attribute_values().size());
    FT_ASSERT_STR_EQ("alpha", node.get_attribute_keys()[1].c_str());
    FT_ASSERT_STR_EQ("fresh", node.get_attribute_values()[1].c_str());
    return (1);
}

// PF-88-06
FT_TEST(test_parser_allocation_attribute_new_cstring_value)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute("beta", "fresh"));
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute("beta", "fresh"));
    FT_ASSERT_EQ(2U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(2U, node.get_attribute_values().size());
    FT_ASSERT_STR_EQ("beta", node.get_attribute_keys()[1].c_str());
    FT_ASSERT_STR_EQ("fresh", node.get_attribute_values()[1].c_str());
    return (1);
}

// PF-88-16
FT_TEST(test_parser_allocation_attribute_new_counted_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("alpha"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("fresh"));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute(key, value));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_STR_EQ("alpha", key.c_str());
    FT_ASSERT_STR_EQ("fresh", value.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(key, value));
    FT_ASSERT_EQ(2U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(2U, node.get_attribute_values().size());
    FT_ASSERT_STR_EQ("alpha", node.get_attribute_keys()[1].c_str());
    FT_ASSERT_STR_EQ("fresh", node.get_attribute_values()[1].c_str());
    return (1);
}

// PF-88-17
FT_TEST(test_parser_allocation_attribute_new_counted_value)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("beta"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("fresh"));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute(key, value));
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_STR_EQ("beta", key.c_str());
    FT_ASSERT_STR_EQ("fresh", value.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(key, value));
    FT_ASSERT_EQ(2U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(2U, node.get_attribute_values().size());
    FT_ASSERT_STR_EQ("beta", node.get_attribute_keys()[1].c_str());
    FT_ASSERT_STR_EQ("fresh", node.get_attribute_values()[1].c_str());
    return (1);
}

// PF-88-07
FT_TEST(test_parser_allocation_child_vector)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    ft_dom_node *children[8]{};
    ft_size_t index = 0;
    while (index < 8U)
    {
        children[index] = parser_adopt(node, "prior");
        FT_ASSERT(children[index]);
        ++index;
    }
    FT_ASSERT_EQ(8U, node.get_children().size());
    FT_ASSERT_EQ(8U, node.get_children().capacity());
    auto candidate = parser_node("last");
    FT_ASSERT(candidate);
    auto *last = candidate.get();
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto status = node.add_child(last);
    if (status == FT_ERR_SUCCESS)
        (void)candidate.release();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(16U * sizeof(ft_dom_node *), heap.control.denied_size);
    FT_ASSERT_EQ(8U, node.get_children().size());
    index = 0;
    while (index < 8U)
    {
        FT_ASSERT(node.get_children()[index] == children[index]);
        ++index;
    }
    FT_ASSERT_STR_EQ("last", last->get_name().c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_child(last));
    (void)candidate.release();
    FT_ASSERT_EQ(9U, node.get_children().size());
    FT_ASSERT(node.get_children()[8] == last);
    return (1);
}

// PF-88-08
FT_TEST(test_parser_allocation_schema_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
        ++index;
    }
    FT_ASSERT_EQ(1U, owner._rules.size());
    FT_ASSERT_EQ(8U, owner._rules.capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("next", 4U));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner._rules.size());
    FT_ASSERT_EQ(8U, owner._rules.capacity());
    index = 0;
    while (index < 1U)
    {
        const auto &prior = owner._rules[index];
        FT_ASSERT_STR_EQ("child", prior.path.c_str());
        FT_ASSERT(prior.type == FT_DOM_NODE_VALUE && prior.required);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(2U, owner._rules.size());
    FT_ASSERT_STR_EQ("next", owner._rules[1].path.c_str());
    return (1);
}

// PF-88-09
FT_TEST(test_parser_allocation_schema_growth)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_size_t index = 0;
    while (index < 8U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
        ++index;
    }
    FT_ASSERT_EQ(8U, owner._rules.size());
    FT_ASSERT_EQ(8U, owner._rules.capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("next", 4U));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(8U, owner._rules.size());
    FT_ASSERT_EQ(8U, owner._rules.capacity());
    index = 0;
    while (index < 8U)
    {
        const auto &prior = owner._rules[index];
        FT_ASSERT_STR_EQ("child", prior.path.c_str());
        FT_ASSERT(prior.type == FT_DOM_NODE_VALUE && prior.required);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(9U, owner._rules.size());
    FT_ASSERT_STR_EQ("next", owner._rules[8].path.c_str());
    return (1);
}

// PF-88-10
FT_TEST(test_parser_allocation_validation_report_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
        ++index;
    }
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("next", 4U));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.add_error(path, message));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    index = 0;
    while (index < 1U)
    {
        const auto &prior = owner.errors()[index];
        FT_ASSERT_STR_EQ("child", prior.path.c_str());
        FT_ASSERT_STR_EQ("invalid", prior.message.c_str());
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    FT_ASSERT_EQ(2U, owner.errors().size());
    FT_ASSERT_STR_EQ("next", owner.errors()[1].path.c_str());
    return (1);
}

// PF-88-11
FT_TEST(test_parser_allocation_validation_report_message)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
        ++index;
    }
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("next", 4U));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.add_error(path, message));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    index = 0;
    while (index < 1U)
    {
        const auto &prior = owner.errors()[index];
        FT_ASSERT_STR_EQ("child", prior.path.c_str());
        FT_ASSERT_STR_EQ("invalid", prior.message.c_str());
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    FT_ASSERT_EQ(2U, owner.errors().size());
    FT_ASSERT_STR_EQ("next", owner.errors()[1].path.c_str());
    return (1);
}

// PF-88-12
FT_TEST(test_parser_allocation_validation_report_growth)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    ft_size_t index = 0;
    while (index < 8U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
        ++index;
    }
    FT_ASSERT_EQ(8U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("next", 4U));
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.add_error(path, message));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(8U, owner.errors().size());
    FT_ASSERT_EQ(8U, owner.errors().capacity());
    index = 0;
    while (index < 8U)
    {
        const auto &prior = owner.errors()[index];
        FT_ASSERT_STR_EQ("child", prior.path.c_str());
        FT_ASSERT_STR_EQ("invalid", prior.message.c_str());
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    FT_ASSERT_EQ(9U, owner.errors().size());
    FT_ASSERT_STR_EQ("next", owner.errors()[8].path.c_str());
    return (1);
}

// PF-88-13
FT_TEST(test_parser_allocation_attribute_key_vector)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    node._attribute_values.reserve(16U);
    FT_ASSERT_EQ(16U, node.get_attribute_values().capacity());
    char key[] = "k0";
    int32_t index = 0;
    while (index < 8)
    {
        key[1] = static_cast<char>('0' + index);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(key, "prior"));
        ++index;
    }
    FT_ASSERT_EQ(8U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(8U, node.get_attribute_keys().capacity());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, node.add_attribute("k8", "new"));
    FT_ASSERT_EQ(attempts + 3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(16U * sizeof(ft_string), heap.control.denied_size);
    FT_ASSERT_EQ(8U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(8U, node.get_attribute_values().size());
    ft_size_t position = 0;
    while (position < 8U)
    {
        key[1] = static_cast<char>('0' + position);
        FT_ASSERT_STR_EQ(key, node.get_attribute_keys()[position].c_str());
        FT_ASSERT_STR_EQ("prior", node.get_attribute_values()[position].c_str());
        ++position;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute("k8", "new"));
    FT_ASSERT_EQ(9U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(9U, node.get_attribute_values().size());
    FT_ASSERT_STR_EQ("k8", node.get_attribute_keys()[8].c_str());
    FT_ASSERT_STR_EQ("new", node.get_attribute_values()[8].c_str());
    return (1);
}
