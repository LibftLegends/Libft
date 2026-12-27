#include "test_html_document_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

// HL-35
FT_TEST(test_html_document_reinitialize_destroyed)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, doc._initialised_state);
    FT_ASSERT(!doc.get_root());
    return (1);
}

// HL-38
FT_TEST(test_html_document_copy_destroyed_source)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    return (1);
}

// HL-40
FT_TEST(test_html_document_self_copy)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, doc._initialised_state);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HL-43
FT_TEST(test_html_document_rvalue_destroyed_source)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    return (1);
}

// HL-45
FT_TEST(test_html_document_self_rvalue)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize(ft_move(doc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, doc._initialised_state);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HL-48
FT_TEST(test_html_document_move_destroyed_source)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._root);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    return (1);
}

// HL-51
FT_TEST(test_html_document_self_move)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.move(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, doc._initialised_state);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HL-39
FT_TEST(test_html_document_copy_replaces_tree)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    auto *old = target.create_node("old", "leaf");
    FT_ASSERT(old != ft_nullptr);
    target.append_node(old);
    FT_ASSERT_EQ(15U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT_EQ(24U, f.control.allocation_slots);
    auto *root = target.get_root();
    FT_ASSERT(root && root != f.root && root->tag != f.root->tag);
    FT_ASSERT(root->attributes && root->attributes != f.attr);
    FT_ASSERT(root->children && root->children != f.child);
    FT_ASSERT(root->next && root->next != f.sibling);
    FT_ASSERT_STR_EQ("nested", root->children->text);
    target.clear();
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HL-44
FT_TEST(test_html_document_rvalue_default)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    FT_ASSERT(target.get_root() == f.root);
    FT_ASSERT(target.get_root()->children == f.child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HL-49
FT_TEST(test_html_document_move_default)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    FT_ASSERT(target.get_root() == f.root);
    FT_ASSERT(target.get_root()->children == f.child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HL-50
FT_TEST(test_html_document_move_destroyed_target)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    FT_ASSERT(target.get_root() == f.root);
    FT_ASSERT(target.get_root()->children == f.child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HL-63
FT_TEST(test_html_document_move_safe_source)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    html_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    FT_ASSERT(target.get_root() == f.root);
    FT_ASSERT(target.get_root()->children == f.child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HL-53
FT_TEST(test_html_document_destroy_default)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    return (1);
}

// HL-64
FT_TEST(test_html_document_disable_thread_safety_default)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    return (1);
}

// HL-54
FT_TEST(test_html_document_destroy_destroyed)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    return (1);
}

// HL-65
FT_TEST(test_html_document_disable_thread_safety_destroyed)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._root && !doc._mutex);
    return (1);
}

// HL-55
FT_TEST(test_html_document_destroy_safe)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    FT_ASSERT(doc._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, doc._initialised_state);
    FT_ASSERT(!doc._mutex && !doc._root);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// HL-56
FT_TEST(test_html_document_destructor_default)
{
    html_document peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_size_t before = 0;
    ft_size_t after = 0;
    ft_size_t released = 0;
    ft_size_t prior = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &prior));
    {
        html_document doc;
        (void)html_document::set_error(FT_ERR_INVALID_ARGUMENT);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &released));
    FT_ASSERT_EQ(after - before, released - prior);
    FT_ASSERT_EQ(prior, released);
    return (1);
}

// HL-57
FT_TEST(test_html_document_destructor_destroyed)
{
    html_document peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_size_t before = 0;
    ft_size_t after = 0;
    ft_size_t released = 0;
    ft_size_t prior = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &prior));
    {
        html_document doc;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
        (void)html_document::set_error(FT_ERR_INVALID_ARGUMENT);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &released));
    FT_ASSERT_EQ(after - before, released - prior);
    FT_ASSERT_EQ(prior, released);
    return (1);
}

// HL-58
FT_TEST(test_html_document_destructor_safe)
{
    html_document peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_size_t before = 0;
    ft_size_t after = 0;
    ft_size_t released = 0;
    ft_size_t prior = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &prior));
    {
        html_document doc;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
        auto *root = doc.create_node("p", "body");
        FT_ASSERT(root != ft_nullptr);
        doc.append_node(root);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
        FT_ASSERT(doc._mutex);
        (void)html_document::set_error(FT_ERR_INVALID_ARGUMENT);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &released));
    FT_ASSERT_EQ(after - before, released - prior);
    FT_ASSERT(after - before >= 4U);
    return (1);
}

// HL-61
FT_TEST(test_html_document_repeat_enable)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *mutex = doc._mutex;
    FT_ASSERT(mutex != ft_nullptr);
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    FT_ASSERT(doc._mutex == mutex && doc.is_thread_safe());
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    return (1);
}

// HL-62
FT_TEST(test_html_document_default_root_abort)
{
    html_document doc;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)doc.get_root();
        return ;
    }));
    return (1);
}

// HL-66
FT_TEST(test_html_document_disable_without_mutex)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, doc._initialised_state);
    FT_ASSERT(!doc._mutex);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HO-01
FT_TEST(test_html_document_native_mutex_failure)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = doc.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!doc._mutex && !doc.is_thread_safe());
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HO-02
FT_TEST(test_html_document_native_mutex_retry)
{
    document_case f;
    FT_ASSERT_EQ(1, f.populate());
    auto &doc = f.doc;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = doc.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!doc._mutex && !doc.is_thread_safe());
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    FT_ASSERT(doc.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.disable_thread_safety());
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// HTML-04
FT_TEST(test_html_document_destroyed_diagnostic_code)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    (void)html_document::set_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, doc.get_error());
    return (1);
}

// HTML-05
FT_TEST(test_html_document_destroyed_diagnostic_message)
{
    html_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    (void)html_document::set_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_INVALID_ARGUMENT), doc.get_error_str());
    return (1);
}
