#include "test_html_document_fixture.hpp"

// HTML-DO-01
FT_TEST(test_html_document_null_node_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.begin());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.create_node(ft_nullptr, "body");
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    return (1);
}

// HTML-DO-02
FT_TEST(test_html_document_null_attr_key)
{
    document_case f;
    FT_ASSERT_EQ(1, f.begin());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.create_attr(ft_nullptr, "main");
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    return (1);
}

// HTML-DO-03
FT_TEST(test_html_document_null_attr_value)
{
    document_case f;
    FT_ASSERT_EQ(1, f.begin());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.create_attr("id", ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    return (1);
}

// HTML-DO-04
FT_TEST(test_html_document_null_attr_target)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    char key[] = "role";
    char value[] = "link";
    html_attr detached{key, value, ft_nullptr};
    const auto attempts = f.control.allocation_attempts;
    doc.add_attr(ft_nullptr, &detached);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!detached.next);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-05
FT_TEST(test_html_document_null_attr_input)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.add_attr(f.root, ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-06
FT_TEST(test_html_document_null_remove_target)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_attr(ft_nullptr, "id");
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-07
FT_TEST(test_html_document_null_remove_key)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_attr(f.root, ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-08
FT_TEST(test_html_document_null_parent)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    char tag[] = "span";
    html_node detached{tag, ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr};
    const auto attempts = f.control.allocation_attempts;
    doc.add_child(ft_nullptr, &detached);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!detached.next);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-09
FT_TEST(test_html_document_null_child)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.add_child(f.root, ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-10
FT_TEST(test_html_document_null_append)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.append_node(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-11
FT_TEST(test_html_document_null_path)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto previous = html_writer_open_for_test;
    f.opens = 0;
    html_writer_open_for_test = document_case::opened;
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.write_to_file(ft_nullptr);
    const auto error = doc.get_error();
    html_writer_open_for_test = previous;
    FT_ASSERT_EQ(0, f.opens);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-12
FT_TEST(test_html_document_null_remove_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_nodes_by_tag(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-13
FT_TEST(test_html_document_null_remove_attr_key)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_nodes_by_attr(ft_nullptr, "main");
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-14
FT_TEST(test_html_document_null_remove_attr_value)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_nodes_by_attr("id", ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-15
FT_TEST(test_html_document_null_remove_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    doc.remove_nodes_by_text(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-16
FT_TEST(test_html_document_null_find_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.find_by_tag(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-17
FT_TEST(test_html_document_null_find_key)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.find_by_attr(ft_nullptr, "main");
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-18
FT_TEST(test_html_document_null_find_value)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.find_by_attr("id", ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-19
FT_TEST(test_html_document_null_find_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.find_by_text(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-20
FT_TEST(test_html_document_null_selector)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.find_by_selector(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-21
FT_TEST(test_html_document_null_count_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto attempts = f.control.allocation_attempts;
    const auto result = doc.count_nodes_by_tag(ft_nullptr);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-22
FT_TEST(test_html_document_deny_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.begin());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    auto &control = f.control;
    const auto live = control.allocation_slots;
    const auto target = control.allocation_attempts + 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        control, TEST_CMA_FAILURE_ALLOCATE, target));
    const auto result = doc.create_node("p", "body");
    const auto error = doc.get_error();
    FT_ASSERT(!result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(target, control.allocation_attempts);
    FT_ASSERT_EQ(5U, control.denied_size);
    FT_ASSERT_EQ(live, control.allocation_slots);
    return (1);
}

// HTML-DO-23
FT_TEST(test_html_document_deny_value)
{
    document_case f;
    FT_ASSERT_EQ(1, f.begin());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    auto &control = f.control;
    const auto live = control.allocation_slots;
    const auto target = control.allocation_attempts + 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        control, TEST_CMA_FAILURE_ALLOCATE, target));
    const auto result = doc.create_attr("id", "main");
    const auto error = doc.get_error();
    FT_ASSERT(!result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(target, control.allocation_attempts);
    FT_ASSERT_EQ(5U, control.denied_size);
    FT_ASSERT_EQ(live, control.allocation_slots);
    return (1);
}

// HTML-DO-24
FT_TEST(test_html_document_deny_buffer)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    auto &control = f.control;
    const auto live = control.allocation_slots;
    const auto target = control.allocation_attempts + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        control, TEST_CMA_FAILURE_ALLOCATE, target));
    const auto result = doc.write_to_string();
    const auto error = doc.get_error();
    FT_ASSERT(!result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(target, control.allocation_attempts);
    FT_ASSERT_EQ(64U, control.denied_size);
    FT_ASSERT_EQ(live, control.allocation_slots);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-DO-25
FT_TEST(test_html_document_file_bytes)
{
    document_case f;
    FT_ASSERT_EQ(1, f.leaf());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto fd = test_create_temp_file_from_template(f.path, sizeof(f.path), "htmlXXXXXX");
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(0, close(fd));
    const auto result = doc.write_to_file(f.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FILE *input = std::fopen(f.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[32]{};
    const auto count = std::fread(bytes, 1, sizeof(bytes), input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT_EQ(12U, count);
    FT_ASSERT_EQ(0, std::memcmp("<p>body</p>\n", bytes, count));
    return (1);
}

// HTML-DO-26
FT_TEST(test_html_document_string_bytes)
{
    document_case f;
    FT_ASSERT_EQ(1, f.leaf());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    f.output = doc.write_to_string();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(f.output != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("<p>body</p>\n", f.output));
    return (1);
}

// HTML-DO-27
FT_TEST(test_html_document_clear_and_reuse)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    doc.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_root());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    auto *replacement = doc.create_node("new", "text");
    FT_ASSERT(replacement != ft_nullptr);
    doc.append_node(replacement);
    FT_ASSERT(doc.get_root() == replacement);
    return (1);
}

// HTML-DO-28
FT_TEST(test_html_document_find_by_tag_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.find_by_tag("b");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == f.sibling);
    return (1);
}

// HTML-DO-29
FT_TEST(test_html_document_find_by_attr_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.find_by_attr("id", "main");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == f.root);
    return (1);
}

// HTML-DO-30
FT_TEST(test_html_document_find_by_text_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.find_by_text("nested");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == f.child);
    return (1);
}

// HTML-DO-31
FT_TEST(test_html_document_find_by_selector_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.find_by_selector("#main");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == f.root);
    return (1);
}

// HTML-DO-32
FT_TEST(test_html_document_count_nodes_by_tag_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.count_nodes_by_tag("p");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == 2U);
    return (1);
}

// HTML-DO-33
FT_TEST(test_html_document_get_root_success)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    const auto result = doc.get_root();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(result == f.root);
    return (1);
}

// HTML-DO-34
FT_TEST(test_html_document_attach_attribute)
{
    document_case f;
    FT_ASSERT_EQ(1, f.leaf());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    auto *attr = html_create_attr("id", "main");
    FT_ASSERT(attr != ft_nullptr);
    doc.add_attr(f.root, attr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(f.root->attributes == attr);
    doc.clear();
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HTML-DO-35
FT_TEST(test_html_document_release_attribute)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    doc.remove_attr(f.root, "id");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!f.root->attributes);
    FT_ASSERT_EQ(9U, f.control.allocation_slots);
    return (1);
}

// HTML-DO-36
FT_TEST(test_html_document_attach_child)
{
    document_case f;
    FT_ASSERT_EQ(1, f.leaf());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    auto *child = html_create_node("em", "nested");
    FT_ASSERT(child != ft_nullptr);
    doc.add_child(f.root, child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(f.root->children == child);
    doc.clear();
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HTML-DO-37
FT_TEST(test_html_document_release_by_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    doc.remove_nodes_by_tag("p");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_EQ(3U, f.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.sibling);
    FT_ASSERT(!f.sibling->next);
    FT_ASSERT_EQ(0, std::strcmp("later", f.sibling->text));
    return (1);
}

// HTML-DO-38
FT_TEST(test_html_document_release_by_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    doc.remove_nodes_by_attr("id", "main");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_EQ(3U, f.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.sibling);
    FT_ASSERT(!f.sibling->next);
    FT_ASSERT_EQ(0, std::strcmp("later", f.sibling->text));
    return (1);
}

// HTML-DO-39
FT_TEST(test_html_document_release_by_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    (void)html_document::set_error(FT_ERR_INTERNAL);
    doc.remove_nodes_by_text("body");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_EQ(3U, f.control.allocation_slots);
    FT_ASSERT(doc.get_root() == f.sibling);
    FT_ASSERT(!f.sibling->next);
    FT_ASSERT_EQ(0, std::strcmp("later", f.sibling->text));
    return (1);
}
