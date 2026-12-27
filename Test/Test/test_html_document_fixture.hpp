#pragma once
#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/HTML/html_document.hpp"
#include "../../Modules/HTML/html_writer_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include <cstring>
#include <unistd.h>

#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Template/move.hpp"

namespace
{
struct document_case
{
    html_document doc;
    test_cma_failure_controller control{};
    html_node *root = ft_nullptr;
    html_node *child = ft_nullptr;
    html_attr *attr = ft_nullptr;
    html_node *sibling = ft_nullptr;
    html_node detached{};
    char path[1024]{};
    char *output = ft_nullptr;
    inline static thread_local int32_t opens = 0;

    static void opened(const char *)
    {
        ++opens;
    }

    int32_t begin()
    {
        if (doc.initialize() != FT_ERR_SUCCESS)
            return (0);
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    int32_t leaf()
    {
        if (!begin())
            return (0);
        root = html_create_node("p", "body");
        if (!root)
            return (0);
        doc.append_node(root);
        return (doc.get_root() == root);
    }

    int32_t populate()
    {
        if (!leaf())
            return (0);
        attr = html_create_attr("id", "main");
        if (!attr)
            return (0);
        html_add_attr(root, attr);
        child = html_create_node("p", "nested");
        if (!child)
            return (0);
        html_add_child(root, child);
        sibling = html_create_node("b", "later");
        if (!sibling)
            return (0);
        html_append_node(&root, sibling);
        return (control.allocation_slots == 12U);
    }

    int32_t intact() const
    {
        return (control.allocation_slots == 12U && doc.get_root() == root
            && root->attributes == attr && !attr->next && root->children == child
            && !child->next && root->next == sibling && !sibling->next);
    }

    ~document_case()
    {
        if (control.active)
        {
            if (detached.attributes)
                html_remove_attr(&detached, "role");
            html_free_nodes(detached.children);
            cma_free(output);
            (void)doc.destroy();
            (void)test_cma_failure_controller_end(control);
        }
        if (path[0])
            (void)unlink(path);
    }
};
}
