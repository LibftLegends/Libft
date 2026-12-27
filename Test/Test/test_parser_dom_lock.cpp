#include "test_parser_dom_fixture.hpp"

// PDL-01
FT_TEST(test_parser_dom_lock_node)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t status;
    {
        parser_lock_error fault;
        status = node.lock(&acquired);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.lock(&acquired));
    FT_ASSERT(acquired);
    node.unlock(acquired);
    return (1);
}

// PDL-15
FT_TEST(test_parser_dom_lock_doc)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t status;
    {
        parser_lock_error fault;
        status = doc.lock(&acquired);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.lock(&acquired));
    FT_ASSERT(acquired);
    doc.unlock(acquired);
    return (1);
}

// PDL-02
FT_TEST(test_parser_dom_lock_read_type)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_dom_node_type status;
    {
        parser_lock_error fault;
        status = node.get_type();
    }
    FT_ASSERT_EQ(FT_DOM_NODE_NULL, status);
    FT_ASSERT_EQ(FT_DOM_NODE_OBJECT, node.get_type());
    return (1);
}

// PDL-03
FT_TEST(test_parser_dom_lock_write_type)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    {
        parser_lock_error fault;
        node.set_type(FT_DOM_NODE_ARRAY);
    }
    FT_ASSERT_EQ(FT_DOM_NODE_OBJECT, node.get_type());
    node.set_type(FT_DOM_NODE_ARRAY);
    FT_ASSERT_EQ(FT_DOM_NODE_ARRAY, node.get_type());
    return (1);
}

// PDL-04
FT_TEST(test_parser_dom_lock_name_counted)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("updated"));
    int32_t status;
    {
        parser_lock_error fault;
        status = node.set_name(text);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, ft_strcmp("root", node.get_name().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(text));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_name().c_str()));
    return (1);
}

// PDL-05
FT_TEST(test_parser_dom_lock_name_cstring)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    int32_t status;
    {
        parser_lock_error fault;
        status = node.set_name("updated");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, ft_strcmp("root", node.get_name().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name("updated"));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_name().c_str()));
    return (1);
}

// PDL-06
FT_TEST(test_parser_dom_lock_value_counted)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("updated"));
    int32_t status;
    {
        parser_lock_error fault;
        status = node.set_value(text);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, ft_strcmp("old", node.get_value().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(text));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_value().c_str()));
    return (1);
}

// PDL-07
FT_TEST(test_parser_dom_lock_value_cstring)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    int32_t status;
    {
        parser_lock_error fault;
        status = node.set_value("updated");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, ft_strcmp("old", node.get_value().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value("updated"));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_value().c_str()));
    return (1);
}

// PDL-08
FT_TEST(test_parser_dom_lock_adopt)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    auto candidate = parser_node("new");
    FT_ASSERT(candidate);
    auto *child = candidate.get();
    int32_t result;
    {
        parser_lock_error fault;
        result = node.add_child(child);
    }
    if (node.get_children().size() == 3U && node.get_children()[2] == child)
        (void)candidate.release();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(2U, node.get_children().size());
    FT_ASSERT_EQ(0, ft_strcmp("new", child->get_name().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_child(child));
    (void)candidate.release();
    FT_ASSERT(node.find_child("new", 3U) == child);
    return (1);
}

// PDL-09
FT_TEST(test_parser_dom_lock_attribute_counted)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("updated"));
    int32_t status;
    {
        parser_lock_error fault;
        status = node.add_attribute(key, text);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(key, text));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_attribute_values()[0].c_str()));
    return (1);
}

// PDL-10
FT_TEST(test_parser_dom_lock_attribute_cstring)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    int32_t status;
    {
        parser_lock_error fault;
        status = node.add_attribute("key", "updated");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute("key", "updated"));
    FT_ASSERT_EQ(0, ft_strcmp("updated", node.get_attribute_values()[0].c_str()));
    return (1);
}

// PDL-11
FT_TEST(test_parser_dom_lock_has_attribute)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    ft_bool status;
    {
        parser_lock_error fault;
        status = node.has_attribute(key);
    }
    FT_ASSERT_EQ(FT_FALSE, status);
    FT_ASSERT(node.has_attribute(key));
    return (1);
}

// PDL-12
FT_TEST(test_parser_dom_lock_get_attribute)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    const auto attempts = heap.control.allocation_attempts;
    std::unique_ptr<ft_string> copy;
    {
        parser_lock_error fault;
        copy.reset(node.get_attribute(key));
    }
    FT_ASSERT(!copy);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    copy.reset(node.get_attribute(key));
    FT_ASSERT(copy);
    FT_ASSERT_EQ(0, ft_strcmp("prior", copy->c_str()));
    return (1);
}

// PDL-13
FT_TEST(test_parser_dom_lock_find_string)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("child"));
    ft_dom_node * status;
    {
        parser_lock_error fault;
        status = node.find_child(text);
    }
    FT_ASSERT_EQ(static_cast<ft_dom_node *>(ft_nullptr), status);
    FT_ASSERT(node.find_child(text) == f.child);
    return (1);
}

// PDL-14
FT_TEST(test_parser_dom_lock_find_slice)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &node = *f.root;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.enable_thread_safety());
    ft_dom_node * status;
    {
        parser_lock_error fault;
        status = node.find_child("child", 5U);
    }
    FT_ASSERT_EQ(static_cast<ft_dom_node *>(ft_nullptr), status);
    FT_ASSERT(node.find_child("child", 5U) == f.child);
    return (1);
}

// PDL-16
FT_TEST(test_parser_dom_lock_read_root)
{
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    ft_dom_node * status;
    {
        parser_lock_error fault;
        status = doc.get_root();
    }
    FT_ASSERT_EQ(static_cast<ft_dom_node *>(ft_nullptr), status);
    FT_ASSERT(doc.get_root() == f.root);
    return (1);
}

// PDL-17
FT_TEST(test_parser_dom_lock_replace_root)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto candidate = parser_node("new");
    FT_ASSERT(candidate);
    auto *next = candidate.get();
    const auto live = heap.control.allocation_slots;
    int32_t result;
    {
        parser_lock_error fault;
        result = doc.replace_root(next);
    }
    if (doc.get_root() == next)
        (void)candidate.release();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT_EQ(0, ft_strcmp("new", next->get_name().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.replace_root(next));
    FT_ASSERT(doc.get_root() == next);
    (void)candidate.release();
    return (1);
}

// PDL-18
FT_TEST(test_parser_dom_lock_set_root)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto candidate = parser_node("new");
    FT_ASSERT(candidate);
    auto *next = candidate.get();
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        doc.set_root(next);
    }
    if (doc.get_root() == next)
        (void)candidate.release();
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT_EQ(0, ft_strcmp("new", next->get_name().c_str()));
    doc.set_root(next);
    FT_ASSERT(doc.get_root() == next);
    (void)candidate.release();
    return (1);
}

// PDL-19
FT_TEST(test_parser_dom_lock_clear)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        doc.clear();
    }
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.root);
    doc.clear();
    FT_ASSERT(!doc.get_root());
    FT_ASSERT(heap.control.allocation_slots < live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
