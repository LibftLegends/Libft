#include "test_yaml_failure_fixture.hpp"
#include "../../Modules/YAML/yaml_dom_bridge.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t make_yaml_dom(ft_dom_document &document, ft_dom_node_type type)
{
    std::unique_ptr<ft_dom_node> root(new (std::nothrow) ft_dom_node());

    FT_ASSERT(root.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root->initialize());
    root->set_type(type);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.replace_root(root.get()));
    (void)root.release();
    return (1);
}

static int32_t add_yaml_dom_child(ft_dom_document &document,
    const char *name, const char *text)
{
    std::unique_ptr<ft_dom_node> child(new (std::nothrow) ft_dom_node());

    FT_ASSERT(child.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, child->initialize());
    child->set_type(FT_DOM_NODE_VALUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, child->set_name(name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, child->set_value(text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_root()->add_child(child.get()));
    (void)child.release();
    return (1);
}

FT_TEST(test_yaml_dom_null_input_preserves_root)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_VALUE));
    const ft_dom_node *previous = document.get_root();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, yaml_value_to_dom(ft_nullptr, document));
    FT_ASSERT(document.get_root() == previous);
    return (1);
}

FT_TEST(test_yaml_dom_import_rejects_empty)
{
    ft_dom_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    const std::unique_ptr<yaml_value> root(yaml_value_from_dom(document));
    FT_ASSERT(root.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_dom_import_rejects_null)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_NULL));
    const std::unique_ptr<yaml_value> root(yaml_value_from_dom(document));
    FT_ASSERT(root.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_dom_import_rejects_element)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_ELEMENT));
    const std::unique_ptr<yaml_value> root(yaml_value_from_dom(document));
    FT_ASSERT(root.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_dom_import_repeated_names)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_OBJECT));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "first"));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "other", "middle"));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "last"));
    const std::unique_ptr<yaml_value> root(yaml_value_from_dom(document));
    FT_ASSERT(root && root->get_type() == YAML_MAP);
    FT_ASSERT_EQ(2U, root->get_map().size());
    const auto &keys = root->get_map_keys();
    FT_ASSERT_EQ(3U, keys.size());
    FT_ASSERT_EQ(0, std::strcmp(keys[0].c_str(), "name"));
    FT_ASSERT_EQ(0, std::strcmp(keys[1].c_str(), "other"));
    FT_ASSERT_EQ(0, std::strcmp(keys[2].c_str(), "name"));
    const yaml_value *last = root->get_map().at(keys[0]);
    FT_ASSERT(last && std::strcmp(last->get_scalar().c_str(), "last") == 0);
    return (1);
}

FT_TEST(test_yaml_dom_array_keeps_child_order)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_ARRAY));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "first"));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "alternate", "second"));
    const std::unique_ptr<yaml_value> root(yaml_value_from_dom(document));
    FT_ASSERT(root && root->get_type() == YAML_LIST);
    FT_ASSERT_EQ(0U, root->get_map_keys().size());
    const auto &items = root->get_list();
    FT_ASSERT_EQ(2U, items.size());
    FT_ASSERT(items[0] && items[1]);
    FT_ASSERT_EQ(0, std::strcmp("first", items[0]->get_scalar().c_str()));
    FT_ASSERT_EQ(0, std::strcmp("second", items[1]->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_dom_import_child_denial)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_OBJECT));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "first"));
    const ft_dom_node *previous = document.get_root();
    FT_ASSERT_EQ(1, check_yaml_denial(2, sizeof(yaml_value), [&]()
    {
        const std::unique_ptr<yaml_value> result(yaml_value_from_dom(document));

        return (result.get() == ft_nullptr);
    }));
    FT_ASSERT(document.get_root() == previous);
    const std::unique_ptr<yaml_value> retry(yaml_value_from_dom(document));
    FT_ASSERT(retry && retry->get_map().size() == 1);
    return (1);
}

FT_TEST(test_yaml_dom_export_lock_failure)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_OBJECT));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "first"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const ft_dom_node *original = document.get_root();
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("replacement", 11));
    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = document._mutex;
    const int32_t result = yaml_value_to_dom(&value, document);
    pt_recursive_mutex_fail_lock_for_test = previous;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(document.get_root() == original);
    FT_ASSERT(controller.allocation_attempts > 0);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_value_to_dom(&value, document));
    return (1);
}

FT_TEST(test_yaml_dom_import_lock_failure)
{
    ft_dom_document document;

    FT_ASSERT_EQ(1, make_yaml_dom(document, FT_DOM_NODE_OBJECT));
    FT_ASSERT_EQ(1, add_yaml_dom_child(document, "name", "first"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const ft_dom_node *original = document.get_root();
    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = document._mutex;
    yaml_value *result = yaml_value_from_dom(document);
    pt_recursive_mutex_fail_lock_for_test = previous;
    const ft_bool missing = result == ft_nullptr;
    yaml_free(result);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(document.get_root() == original);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(FT_TRUE, missing);
    const std::unique_ptr<yaml_value> retry(yaml_value_from_dom(document));
    FT_ASSERT(retry && retry->get_map().size() == 1);
    return (1);
}
#endif
