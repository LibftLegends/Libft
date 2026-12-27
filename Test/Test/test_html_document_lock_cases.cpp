#include "test_html_document_fixture.hpp"

// HTML-DLK-01
FT_TEST(test_html_document_lock_create_node)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.create_node("p", "body");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    return (1);
}

// HTML-DLK-02
FT_TEST(test_html_document_lock_create_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.create_attr("id", "main");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    return (1);
}

// HTML-DLK-03
FT_TEST(test_html_document_lock_add_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    f.detached.attributes = html_create_attr("role", "link");
    FT_ASSERT(f.detached.attributes != ft_nullptr);
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.add_attr(f.root, f.detached.attributes);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!f.detached.attributes->next);
    doc.add_attr(f.root, f.detached.attributes);
    FT_ASSERT(f.attr->next == f.detached.attributes);
    f.detached.attributes = ft_nullptr;
    return (1);
}

// HTML-DLK-04
FT_TEST(test_html_document_lock_remove_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_attr(f.root, "id");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    return (1);
}

// HTML-DLK-05
FT_TEST(test_html_document_lock_add_child)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    f.detached.children = html_create_node("em", "extra");
    FT_ASSERT(f.detached.children != ft_nullptr);
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.add_child(f.root, f.detached.children);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!f.detached.children->next);
    doc.add_child(f.root, f.detached.children);
    FT_ASSERT(f.child->next == f.detached.children);
    f.detached.children = ft_nullptr;
    return (1);
}

// HTML-DLK-06
FT_TEST(test_html_document_lock_append_node)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    f.detached.children = html_create_node("em", "extra");
    FT_ASSERT(f.detached.children != ft_nullptr);
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.append_node(f.detached.children);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!f.detached.children->next);
    doc.append_node(f.detached.children);
    FT_ASSERT(f.sibling->next == f.detached.children);
    f.detached.children = ft_nullptr;
    return (1);
}

// HTML-DLK-07
FT_TEST(test_html_document_lock_write_to_file)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto fd = test_create_temp_file_from_template(f.path, sizeof(f.path), "htmlXXXXXX");
    FT_ASSERT(fd >= 0);
    const auto written = write(fd, "old", 3);
    FT_ASSERT_EQ(0, close(fd));
    FT_ASSERT_EQ(3, written);
    f.opens = 0;
    const auto saved = html_writer_open_for_test;
    html_writer_open_for_test = document_case::opened;
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.write_to_file(f.path);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    html_writer_open_for_test = saved;
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, f.opens);
    FILE *input = std::fopen(f.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[4]{};
    const auto count = std::fread(bytes, 1, sizeof(bytes), input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_STR_EQ("old", bytes);
    return (1);
}

// HTML-DLK-08
FT_TEST(test_html_document_lock_write_to_string)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.write_to_string();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    return (1);
}

// HTML-DLK-09
FT_TEST(test_html_document_lock_remove_nodes_by_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_nodes_by_tag("p");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    return (1);
}

// HTML-DLK-10
FT_TEST(test_html_document_lock_remove_nodes_by_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_nodes_by_attr("id", "main");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    return (1);
}

// HTML-DLK-11
FT_TEST(test_html_document_lock_remove_nodes_by_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_nodes_by_text("body");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    return (1);
}

// HTML-DLK-12
FT_TEST(test_html_document_lock_find_by_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.find_by_tag("b");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.find_by_tag("b") == f.sibling);
    return (1);
}

// HTML-DLK-13
FT_TEST(test_html_document_lock_find_by_attr)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.find_by_attr("id", "main");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.find_by_attr("id", "main") == f.root);
    return (1);
}

// HTML-DLK-14
FT_TEST(test_html_document_lock_find_by_text)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.find_by_text("nested");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.find_by_text("nested") == f.child);
    return (1);
}

// HTML-DLK-15
FT_TEST(test_html_document_lock_find_by_selector)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.find_by_selector("#main");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.find_by_selector("#main") == f.root);
    return (1);
}

// HTML-DLK-16
FT_TEST(test_html_document_lock_count_nodes_by_tag)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.count_nodes_by_tag("p");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.count_nodes_by_tag("p") == 2U);
    return (1);
}

// HTML-DLK-17
FT_TEST(test_html_document_lock_get_root)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = doc.get_root();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT(!status);
    FT_ASSERT(doc.get_root() == f.root);
    return (1);
}

// HTML-DLK-18
FT_TEST(test_html_document_lock_clear)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.clear();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    return (1);
}

// HTML-DLK-19
FT_TEST(test_html_document_lock_copy)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    html_document target;
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = target.initialize(doc);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = target.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root && !target._mutex);
    FT_ASSERT(doc.is_thread_safe());
    return (1);
}

// HTML-DLK-20
FT_TEST(test_html_document_lock_rvalue)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    html_document target;
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = target.initialize(ft_move(doc));
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = target.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root && !target._mutex);
    FT_ASSERT(doc.is_thread_safe());
    return (1);
}

// HTML-DLK-21
FT_TEST(test_html_document_lock_move)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    html_document target;
    const auto live = f.control.allocation_slots;
    const auto attempts = f.control.allocation_attempts;
    (void)html_document::set_error(FT_ERR_SUCCESS);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = target.move(doc);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto error = target.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(doc.get_root() == f.root);
    FT_ASSERT(f.root->attributes == f.attr && !f.attr->next);
    FT_ASSERT(f.root->children == f.child && !f.child->next);
    FT_ASSERT(f.root->next == f.sibling && !f.sibling->next);
    FT_ASSERT_STR_EQ("nested", f.child->text);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root && !target._mutex);
    FT_ASSERT(doc.is_thread_safe());
    return (1);
}
