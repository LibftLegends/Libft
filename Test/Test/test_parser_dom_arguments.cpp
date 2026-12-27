#include "test_parser_argument_fixture.hpp"

// PAR-ARG-01U
FT_TEST(test_parser_argument_child_fresh)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::add_child", "ft_dom_node::", [&]()
        {
            (void)node.add_child(invalid.get());
            return ;
        }, [&]() { return (node.get_children().size() == 0U); });
    if (node.get_children().size() && node.get_children()[0] == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(parser_adopt(node, "valid"));
    return (1);
}

// PAR-ARG-01D
FT_TEST(test_parser_argument_child_destroyed)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    FT_ASSERT_EQ(1, test_guard_destroy(*invalid));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::add_child", "ft_dom_node::", [&]()
        {
            (void)node.add_child(invalid.get());
            return ;
        }, [&]() { return (node.get_children().size() == 0U); });
    if (node.get_children().size() && node.get_children()[0] == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(parser_adopt(node, "valid"));
    return (1);
}

// PAR-ARG-02U
FT_TEST(test_parser_argument_replace_root_fresh)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_document::replace_root", "ft_dom_node::", [&]()
        {
            (void)f.doc.replace_root(invalid.get());
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    if (f.doc._root == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    auto next = parser_node("valid");
    FT_ASSERT(next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.doc.replace_root(next.get()));
    FT_ASSERT(f.doc.get_root() == next.get());
    (void)next.release();
    return (1);
}

// PAR-ARG-02D
FT_TEST(test_parser_argument_replace_root_destroyed)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    FT_ASSERT_EQ(1, test_guard_destroy(*invalid));
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_document::replace_root", "ft_dom_node::", [&]()
        {
            (void)f.doc.replace_root(invalid.get());
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    if (f.doc._root == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    auto next = parser_node("valid");
    FT_ASSERT(next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.doc.replace_root(next.get()));
    FT_ASSERT(f.doc.get_root() == next.get());
    (void)next.release();
    return (1);
}

// PAR-ARG-03U
FT_TEST(test_parser_argument_set_root_fresh)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_document::set_root", "ft_dom_node::", [&]()
        {
            f.doc.set_root(invalid.get());
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    if (f.doc._root == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    auto next = parser_node("valid");
    FT_ASSERT(next);
    f.doc.set_root(next.get());
    FT_ASSERT(f.doc.get_root() == next.get());
    (void)next.release();
    return (1);
}

// PAR-ARG-03D
FT_TEST(test_parser_argument_set_root_destroyed)
{
    detached_node invalid(new (std::nothrow) ft_dom_node());
    FT_ASSERT(invalid);
    FT_ASSERT_EQ(1, test_guard_destroy(*invalid));
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_document::set_root", "ft_dom_node::", [&]()
        {
            f.doc.set_root(invalid.get());
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    if (f.doc._root == invalid.get())
        (void)invalid.release();
    FT_ASSERT_EQ(1, guarded);
    auto next = parser_node("valid");
    FT_ASSERT(next);
    f.doc.set_root(next.get());
    FT_ASSERT(f.doc.get_root() == next.get());
    (void)next.release();
    return (1);
}

// PAR-ARG-04U
FT_TEST(test_parser_argument_set_name_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name("old"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::set_name", "ft_string::assign(const ft_string &) source", [&]()
        {
            (void)node.set_name(invalid);
            return ;
        }, [&]() { return (ft_strcmp("old", node.get_name().c_str()) == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(good));
    FT_ASSERT_STR_EQ("child", node.get_name().c_str());
    return (1);
}

// PAR-ARG-04D
FT_TEST(test_parser_argument_set_name_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name("old"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::set_name", "ft_string::assign(const ft_string &) source", [&]()
        {
            (void)node.set_name(invalid);
            return ;
        }, [&]() { return (ft_strcmp("old", node.get_name().c_str()) == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(good));
    FT_ASSERT_STR_EQ("child", node.get_name().c_str());
    return (1);
}

// PAR-ARG-05U
FT_TEST(test_parser_argument_set_value_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value("old"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::set_value", "ft_string::assign(const ft_string &) source", [&]()
        {
            (void)node.set_value(invalid);
            return ;
        }, [&]() { return (ft_strcmp("old", node.get_value().c_str()) == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(good));
    FT_ASSERT_STR_EQ("child", node.get_value().c_str());
    return (1);
}

// PAR-ARG-05D
FT_TEST(test_parser_argument_set_value_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value("old"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::set_value", "ft_string::assign(const ft_string &) source", [&]()
        {
            (void)node.set_value(invalid);
            return ;
        }, [&]() { return (ft_strcmp("old", node.get_value().c_str()) == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(good));
    FT_ASSERT_STR_EQ("child", node.get_value().c_str());
    return (1);
}

// PAR-ARG-06U
FT_TEST(test_parser_argument_attribute_key_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::add_attribute", "ft_string::", [&]()
        {
            (void)node.add_attribute(invalid, good);
            return ;
        }, [&]() { return (node.get_attribute_keys().size() == 0U && node.get_attribute_values().size() == 0U
            && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(good, good));
    FT_ASSERT(node.has_attribute(good));
    return (1);
}

// PAR-ARG-06D
FT_TEST(test_parser_argument_attribute_key_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::add_attribute", "ft_string::", [&]()
        {
            (void)node.add_attribute(invalid, good);
            return ;
        }, [&]() { return (node.get_attribute_keys().size() == 0U && node.get_attribute_values().size() == 0U
            && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(good, good));
    FT_ASSERT(node.has_attribute(good));
    return (1);
}

// PAR-ARG-07U
FT_TEST(test_parser_argument_attribute_value_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::add_attribute", "ft_string::", [&]()
        {
            (void)node.add_attribute(good, invalid);
            return ;
        }, [&]() { return (node.get_attribute_keys().size() == 0U && node.get_attribute_values().size() == 0U
            && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(good, good));
    FT_ASSERT(node.has_attribute(good));
    return (1);
}

// PAR-ARG-07D
FT_TEST(test_parser_argument_attribute_value_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::add_attribute", "ft_string::", [&]()
        {
            (void)node.add_attribute(good, invalid);
            return ;
        }, [&]() { return (node.get_attribute_keys().size() == 0U && node.get_attribute_values().size() == 0U
            && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.add_attribute(good, good));
    FT_ASSERT(node.has_attribute(good));
    return (1);
}

// PAR-ARG-08U
FT_TEST(test_parser_argument_has_key_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::has_attribute", "ft_string::", [&]()
        {
            (void)node.has_attribute(invalid);
            return ;
        }, [&]() { return (node.get_attribute_keys().empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(!node.has_attribute(good));
    return (1);
}

// PAR-ARG-08D
FT_TEST(test_parser_argument_has_key_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::has_attribute", "ft_string::", [&]()
        {
            (void)node.has_attribute(invalid);
            return ;
        }, [&]() { return (node.get_attribute_keys().empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(!node.has_attribute(good));
    return (1);
}

// PAR-ARG-09U
FT_TEST(test_parser_argument_get_key_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::get_attribute", "ft_string::", [&]()
        {
            delete node.get_attribute(invalid);
            return ;
        }, [&]() { return (heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    std::unique_ptr<ft_string> copy(node.get_attribute(good));
    FT_ASSERT(copy && copy->empty());
    return (1);
}

// PAR-ARG-09D
FT_TEST(test_parser_argument_get_key_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::get_attribute", "ft_string::", [&]()
        {
            delete node.get_attribute(invalid);
            return ;
        }, [&]() { return (heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    std::unique_ptr<ft_string> copy(node.get_attribute(good));
    FT_ASSERT(copy && copy->empty());
    return (1);
}

// PAR-ARG-10U
FT_TEST(test_parser_argument_child_name_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_node::find_child", "ft_string::", [&]()
        {
            (void)node.find_child(invalid);
            return ;
        }, [&]() { return (node.get_children().empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(!node.find_child(good));
    return (1);
}

// PAR-ARG-10D
FT_TEST(test_parser_argument_child_name_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_node::find_child", "ft_string::", [&]()
        {
            (void)node.find_child(invalid);
            return ;
        }, [&]() { return (node.get_children().empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT(!node.find_child(good));
    return (1);
}

// PAR-ARG-11U
FT_TEST(test_parser_argument_validation_document_fresh)
{
    ft_dom_document invalid;
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_schema::validate", "ft_dom_document::", [&]()
        {
            (void)schema.validate(invalid, report);
            return ;
        }, [&]() { return (!report._valid && report._errors.size() == 1U); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(f.doc, report));
    FT_ASSERT(report.valid() && report.errors().empty());
    return (1);
}

// PAR-ARG-11D
FT_TEST(test_parser_argument_validation_document_destroyed)
{
    ft_dom_document invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_schema::validate", "ft_dom_document::", [&]()
        {
            (void)schema.validate(invalid, report);
            return ;
        }, [&]() { return (!report._valid && report._errors.size() == 1U); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(f.doc, report));
    FT_ASSERT(report.valid() && report.errors().empty());
    return (1);
}

// PAR-ARG-12U
FT_TEST(test_parser_argument_validation_report_fresh)
{
    ft_dom_validation_report invalid;
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_schema::validate", "ft_dom_validation_report::reset", [&]()
        {
            (void)schema.validate(f.doc, invalid);
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(f.doc, report));
    FT_ASSERT(report.valid());
    return (1);
}

// PAR-ARG-12D
FT_TEST(test_parser_argument_validation_report_destroyed)
{
    ft_dom_validation_report invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_schema::validate", "ft_dom_validation_report::reset", [&]()
        {
            (void)schema.validate(f.doc, invalid);
            return ;
        }, [&]() { return (f.doc._root == f.root); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(f.doc, report));
    FT_ASSERT(report.valid());
    return (1);
}

// PAR-ARG-13U
FT_TEST(test_parser_argument_rule_path_fresh)
{
    ft_string invalid;
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_schema::add_rule", "ft_string::", [&]()
        {
            (void)schema.add_rule(invalid, FT_DOM_NODE_VALUE, FT_TRUE);
            return ;
        }, [&]() { return (schema._rules.empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    return (1);
}

// PAR-ARG-13D
FT_TEST(test_parser_argument_rule_path_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_schema::add_rule", "ft_string::", [&]()
        {
            (void)schema.add_rule(invalid, FT_DOM_NODE_VALUE, FT_TRUE);
            return ;
        }, [&]() { return (schema._rules.empty()); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    return (1);
}

// PAR-ARG-14U
FT_TEST(test_parser_argument_error_path_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_validation_report::add_error", "ft_string::", [&]()
        {
            (void)report.add_error(invalid, good);
            return ;
        }, [&]() { return (report._errors.empty() && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(good, good));
    FT_ASSERT_EQ(1U, report.errors().size());
    return (1);
}

// PAR-ARG-14D
FT_TEST(test_parser_argument_error_path_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_validation_report::add_error", "ft_string::", [&]()
        {
            (void)report.add_error(invalid, good);
            return ;
        }, [&]() { return (report._errors.empty() && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(good, good));
    FT_ASSERT_EQ(1U, report.errors().size());
    return (1);
}

// PAR-ARG-15U
FT_TEST(test_parser_argument_error_message_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_validation_report::add_error", "ft_string::", [&]()
        {
            (void)report.add_error(good, invalid);
            return ;
        }, [&]() { return (report._errors.empty() && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(good, good));
    FT_ASSERT_EQ(1U, report.errors().size());
    return (1);
}

// PAR-ARG-15D
FT_TEST(test_parser_argument_error_message_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    const auto attempts = heap.control.allocation_attempts;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_validation_report::add_error", "ft_string::", [&]()
        {
            (void)report.add_error(good, invalid);
            return ;
        }, [&]() { return (report._errors.empty() && heap.control.allocation_attempts == attempts); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(good, good));
    FT_ASSERT_EQ(1U, report.errors().size());
    return (1);
}

// PAR-ARG-16U
FT_TEST(test_parser_argument_path_root_fresh)
{
    ft_dom_node invalid;
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const ft_dom_node *result = ft_nullptr;
    ft_string empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize(""));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_find_path", "ft_dom_node::", [&]()
        {
            (void)ft_dom_find_path(&invalid, empty, &result);
            return ;
        }, [&]() { return (!result); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_dom_find_path(&node, empty, &result));
    FT_ASSERT(result == &node);
    return (1);
}

// PAR-ARG-16D
FT_TEST(test_parser_argument_path_root_destroyed)
{
    ft_dom_node invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const ft_dom_node *result = ft_nullptr;
    ft_string empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize(""));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_find_path", "ft_dom_node::", [&]()
        {
            (void)ft_dom_find_path(&invalid, empty, &result);
            return ;
        }, [&]() { return (!result); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_dom_find_path(&node, empty, &result));
    FT_ASSERT(result == &node);
    return (1);
}

// PAR-ARG-17U
FT_TEST(test_parser_argument_path_string_fresh)
{
    ft_string invalid;
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const ft_dom_node *result = ft_nullptr;
    ft_string empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize(""));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dom_find_path", "ft_string::c_str", [&]()
        {
            (void)ft_dom_find_path(&node, invalid, &result);
            return ;
        }, [&]() { return (!result); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_dom_find_path(&node, empty, &result));
    FT_ASSERT(result == &node);
    return (1);
}

// PAR-ARG-17D
FT_TEST(test_parser_argument_path_string_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_dom_node node;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    const ft_dom_node *result = ft_nullptr;
    ft_string empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize(""));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_dom_find_path", "ft_string::c_str", [&]()
        {
            (void)ft_dom_find_path(&node, invalid, &result);
            return ;
        }, [&]() { return (!result); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_dom_find_path(&node, empty, &result));
    FT_ASSERT(result == &node);
    return (1);
}
