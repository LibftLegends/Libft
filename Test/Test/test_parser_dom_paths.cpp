#include "test_parser_dom_fixture.hpp"

// PDOM-PN-01
FT_TEST(test_parser_dom_nested)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child/leaf"));
    const ft_dom_node *result = f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_dom_find_path(f.root, path, &result));
    FT_ASSERT(result == f.leaf);
    return (1);
}

// PDOM-PN-02
FT_TEST(test_parser_dom_missing_leaf)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child/missing"));
    const ft_dom_node *result = f.root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ft_dom_find_path(f.root, path, &result));
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

// PDOM-PN-03
FT_TEST(test_parser_dom_null_root)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child/leaf"));
    const ft_dom_node *result = f.root;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_dom_find_path(ft_nullptr, path, &result));
    FT_ASSERT(result == f.root);
    return (1);
}

// PDOM-PN-04
FT_TEST(test_parser_dom_null_output)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child/leaf"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_dom_find_path(f.root, path, ft_nullptr));
    return (1);
}

// PDOM-PN-05
FT_TEST(test_parser_dom_slice_exact)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT(node.find_child("child-extra", 5U) == f.child);
    return (1);
}

// PDOM-PN-06
FT_TEST(test_parser_dom_slice_prefix)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT(node.find_child("child-extra", 4U) == ft_nullptr);
    return (1);
}

// PDOM-PN-07
FT_TEST(test_parser_dom_string_exact)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("child"));
    FT_ASSERT(node.find_child(name) == f.child);
    return (1);
}

// PDOM-PN-08
FT_TEST(test_parser_dom_string_prefix)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("chil"));
    FT_ASSERT(node.find_child(name) == ft_nullptr);
    return (1);
}

// PDOM-PN-09
FT_TEST(test_parser_dom_type_roundtrip)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    node.set_type(FT_DOM_NODE_ELEMENT);
    FT_ASSERT_EQ(FT_DOM_NODE_ELEMENT, node.get_type());
    return (1);
}

// PDOM-PN-10
FT_TEST(test_parser_dom_name_roundtrip)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name("updated"));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_name().c_str()));
    return (1);
}

// PDOM-PN-12
FT_TEST(test_parser_dom_null_name)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char *missing = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, node.set_name(missing));
    FT_ASSERT_EQ(0, ft_strcmp("root", node.get_name().c_str()));
    return (1);
}

// PDOM-PN-11
FT_TEST(test_parser_dom_value_roundtrip)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value("updated"));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_value().c_str()));
    return (1);
}

// PDOM-PN-13
FT_TEST(test_parser_dom_null_value)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char *missing = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, node.set_value(missing));
    FT_ASSERT_EQ(0, ft_strcmp("old", node.get_value().c_str()));
    return (1);
}

// PDOM-PN-14
FT_TEST(test_parser_dom_null_attribute_key)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char *missing = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, node.add_attribute(missing, "new"));
    FT_ASSERT(f.original_pair());
    return (1);
}

// PDOM-PN-15
FT_TEST(test_parser_dom_null_attribute_value)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    const char *missing = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, node.add_attribute("key", missing));
    FT_ASSERT(f.original_pair());
    return (1);
}

// PDOM-PN-16
FT_TEST(test_parser_dom_binary_attribute_update)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    const char bytes[] = {'a', '\0', 'b'};
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(key, value));
    FT_ASSERT_EQ(1U, node.get_attribute_keys().size());
    FT_ASSERT_EQ(1U, node.get_attribute_values().size());
    FT_ASSERT_EQ(0, ft_strcmp("key", node.get_attribute_keys()[0].c_str()));
    const auto &stored = node.get_attribute_values()[0];
    FT_ASSERT_EQ(sizeof(bytes), stored.size());
    FT_ASSERT_EQ(0, std::memcmp(stored.c_str(), bytes, sizeof(bytes)));
    return (1);
}

// PDOM-PN-17
FT_TEST(test_parser_dom_attribute_present)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT(node.has_attribute(key));
    return (1);
}

// PDOM-PN-18
FT_TEST(test_parser_dom_attribute_absent)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("absent"));
    FT_ASSERT(!node.has_attribute(key));
    return (1);
}

// PDOM-PN-19
FT_TEST(test_parser_dom_missing_attribute_copy)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("absent"));
    std::unique_ptr<ft_string> copy(node.get_attribute(key));
    FT_ASSERT(copy && copy->is_initialised());
    FT_ASSERT(copy->empty());
    return (1);
}

// PDOM-PN-20
FT_TEST(test_parser_dom_same_root)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.doc.replace_root(f.root));
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.doc.get_root() == f.root);
    FT_ASSERT_EQ(0, ft_strcmp("root", f.root->get_name().c_str()));
    FT_ASSERT(f.root->find_child("child", 5U) == f.child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.doc.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
