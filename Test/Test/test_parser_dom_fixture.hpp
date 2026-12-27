#pragma once
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Parser/dom.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Template/move.hpp"
#include <cstring>
#include <memory>
#include <new>

namespace
{
struct parser_heap
{
    test_cma_failure_controller control{};

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    int32_t deny(ft_size_t ordinal = 1U)
    {
        return (test_cma_failure_controller_fail_on_call(control,
            TEST_CMA_FAILURE_ALLOCATE, control.allocation_attempts + ordinal));
    }

    ~parser_heap()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};

struct parser_lock_error
{
    const int32_t prior = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);

    ~parser_lock_error()
    {
        pt_recursive_mutex_lock_override_error_code.store(prior);
    }
};

using detached_node = std::unique_ptr<ft_dom_node>;

inline detached_node parser_node(const char *name)
{
    detached_node node(new (std::nothrow) ft_dom_node());
    if (!node || node->initialize() != FT_ERR_SUCCESS || node->set_name(name) != FT_ERR_SUCCESS)
        return (detached_node{});
    return (node);
}

inline ft_dom_node *parser_adopt(ft_dom_node &parent, const char *name)
{
    auto node = parser_node(name);
    if (!node || parent.add_child(node.get()) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (node.release());
}

struct parser_tree
{
    ft_dom_document doc;
    ft_dom_node *root{};
    ft_dom_node *child{};
    ft_dom_node *leaf{};

    int32_t prepare()
    {
        if (doc.initialize() != FT_ERR_SUCCESS)
            return (0);
        auto candidate = parser_node("root");
        if (!candidate || doc.replace_root(candidate.get()) != FT_ERR_SUCCESS)
            return (0);
        root = candidate.release();
        root->set_type(FT_DOM_NODE_OBJECT);
        if (root->set_value("old") != FT_ERR_SUCCESS
            || root->add_attribute("key", "prior") != FT_ERR_SUCCESS
            || !parser_adopt(*root, "childish"))
            return (0);
        child = parser_adopt(*root, "child");
        if (!child)
            return (0);
        leaf = parser_adopt(*child, "leaf");
        return (leaf != ft_nullptr);
    }

    int32_t original_pair() const
    {
        const auto &keys = root->get_attribute_keys();
        const auto &values = root->get_attribute_values();
        return (keys.size() == 1U && values.size() == 1U
            && ft_strcmp(keys[0].c_str(), "key") == 0
            && ft_strcmp(values[0].c_str(), "prior") == 0);
    }
};
}
