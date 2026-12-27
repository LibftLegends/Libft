#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Parser/document_backend.hpp"

// PR-L01
FT_TEST(test_parser_dom_node_fresh_get_type)
{
    ft_dom_node owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_node::get_type", [&]()
    {
        (void)owner.get_type();
        return ;
    }));
}

// PF-G01
FT_TEST(test_parser_dom_node_destroyed_get_type)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_node::get_type", [&]()
    {
        (void)owner.get_type();
        return ;
    }));
}

// PF-G02
FT_TEST(test_parser_dom_document_fresh_get_root)
{
    ft_dom_document owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_document::get_root", [&]()
    {
        (void)owner.get_root();
        return ;
    }));
}

// PF-G03
FT_TEST(test_parser_dom_document_destroyed_get_root)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_document::get_root", [&]()
    {
        (void)owner.get_root();
        return ;
    }));
}

// PF-G04
FT_TEST(test_parser_dom_validation_report_fresh_get_error)
{
    ft_dom_validation_report owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::get_error", [&]()
    {
        (void)owner.get_error();
        return ;
    }, "called while object is uninitialised"));
}

// PF-G05
FT_TEST(test_parser_dom_validation_report_fresh_get_error_str)
{
    ft_dom_validation_report owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::get_error_str", [&]()
    {
        (void)owner.get_error_str();
        return ;
    }, "called while object is uninitialised"));
}

// PF-G06
FT_TEST(test_parser_dom_schema_fresh_get_error)
{
    ft_dom_schema owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::get_error", [&]()
    {
        (void)owner.get_error();
        return ;
    }, "called while object is uninitialised"));
}

// PF-G07
FT_TEST(test_parser_dom_schema_fresh_get_error_str)
{
    ft_dom_schema owner;
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::get_error_str", [&]()
    {
        (void)owner.get_error_str();
        return ;
    }, "called while object is uninitialised"));
}

// PR-L02
FT_TEST(test_parser_document_initial_root)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.get_root());
    return (1);
}

// PR-L06
FT_TEST(test_parser_document_reinitialize_empty)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto root = parser_node("first");
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
    auto *installed = root.release();
    FT_ASSERT(owner.get_root() == installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.get_root() && !owner._mutex);
    return (1);
}

// PR-L07
FT_TEST(test_parser_document_scope_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_document doc;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, doc._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PR-L08
FT_TEST(test_parser_dom_validation_report_destroyed_get_error)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    (void)owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    return (1);
}

// PR-L09
FT_TEST(test_parser_dom_validation_report_destroyed_get_error_str)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    (void)owner.set_error(FT_ERR_IO);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_IO), owner.get_error_str());
    return (1);
}

// PR-L10
FT_TEST(test_parser_dom_schema_destroyed_get_error)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    (void)owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    return (1);
}

// PR-L11
FT_TEST(test_parser_dom_schema_destroyed_get_error_str)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    (void)owner.set_error(FT_ERR_IO);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_IO), owner.get_error_str());
    return (1);
}

// PR-B10
FT_TEST(test_parser_file_document_source_destroy_fresh)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B11
FT_TEST(test_parser_file_document_sink_destroy_fresh)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B12
FT_TEST(test_parser_memory_document_source_destroy_fresh)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B13
FT_TEST(test_parser_memory_document_sink_destroy_fresh)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// PR-B14
FT_TEST(test_parser_http_document_source_destroy_fresh)
{
    ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B15
FT_TEST(test_parser_http_document_sink_destroy_fresh)
{
    ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}
#endif

// PR-B16
FT_TEST(test_parser_file_document_source_destroy_destroyed)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B17
FT_TEST(test_parser_file_document_sink_destroy_destroyed)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B18
FT_TEST(test_parser_memory_document_source_destroy_destroyed)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B19
FT_TEST(test_parser_memory_document_sink_destroy_destroyed)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// PR-B20
FT_TEST(test_parser_http_document_source_destroy_destroyed)
{
    ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PR-B21
FT_TEST(test_parser_http_document_sink_destroy_destroyed)
{
    ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}
#endif

// PDOM-OWN-01
FT_TEST(test_parser_document_replace_release)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto root = parser_node("first");
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
    auto *installed = root.release();
    FT_ASSERT(owner.get_root() == installed);
    auto next = parser_node("second");
    FT_ASSERT(next);
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(next.get()));
    auto *adopted = next.release();
    FT_ASSERT(owner.get_root() == adopted);
    FT_ASSERT_STR_EQ("second", adopted->get_name().c_str());
    FT_ASSERT(heap.control.allocation_slots < live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PDOM-OWN-02
FT_TEST(test_parser_node_destroy_adopted_child)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto child = parser_node("child");
    FT_ASSERT(child);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, child->set_value("owned"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_child(child.get()));
    auto *adopted = child.release();
    FT_ASSERT_EQ(1U, owner.get_children().size());
    FT_ASSERT(owner.get_children()[0] == adopted);
    FT_ASSERT(heap.control.allocation_slots > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
