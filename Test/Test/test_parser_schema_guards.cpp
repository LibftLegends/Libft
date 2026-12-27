#include "test_parser_guard_fixture.hpp"

// PSS-G01U
FT_TEST(test_parser_schema_fresh_enable_thread_safety)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PSS-G01D
FT_TEST(test_parser_schema_destroyed_enable_thread_safety)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_schema::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PSS-G02U
FT_TEST(test_parser_schema_fresh_lock)
{
    ft_dom_schema owner;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PSS-G02D
FT_TEST(test_parser_schema_destroyed_lock)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_schema::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PSS-G03U
FT_TEST(test_parser_schema_fresh_unlock)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PSS-G03D
FT_TEST(test_parser_schema_destroyed_unlock)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_schema::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PSS-G04U
FT_TEST(test_parser_schema_fresh_add_rule)
{
    ft_dom_schema owner;
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::add_rule", [&]()
    {
        (void)owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE);
        return ;
    }));
}

// PSS-G04D
FT_TEST(test_parser_schema_destroyed_add_rule)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_schema::add_rule", [&]()
    {
        (void)owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE);
        return ;
    }));
}

// PSS-G05U
FT_TEST(test_parser_schema_fresh_validate)
{
    ft_dom_schema owner;
    ft_dom_document document;
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_schema::validate", [&]()
    {
        (void)owner.validate(document, report);
        return ;
    }));
}

// PSS-G05D
FT_TEST(test_parser_schema_destroyed_validate)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dom_document document;
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_schema::validate", [&]()
    {
        (void)owner.validate(document, report);
        return ;
    }));
}

// PSRL-01
FT_TEST(test_parser_schema_reinitialize)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(0U, owner._rules.size());
    return (1);
}

// PSRL-03
FT_TEST(test_parser_schema_duplicate_initialize)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_dom_schema::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PSRL-05
FT_TEST(test_parser_schema_destroy_fresh)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PSS-L02U
FT_TEST(test_parser_schema_safety_fresh)
{
    ft_dom_schema owner;
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// PSRL-06
FT_TEST(test_parser_schema_destroy_destroyed)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PSS-L02D
FT_TEST(test_parser_schema_safety_destroyed)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// PSRL-09
FT_TEST(test_parser_schema_disable_fresh)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSS-L03U
FT_TEST(test_parser_schema_scope_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_schema owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSRL-10
FT_TEST(test_parser_schema_disable_live)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSS-L03I
FT_TEST(test_parser_schema_scope_live)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_schema owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        ft_string path;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSS-L01D
FT_TEST(test_parser_schema_disable_destroyed)
{
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSS-L03D
FT_TEST(test_parser_schema_scope_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_schema owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        ft_string path;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT(!owner._mutex);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSRL-13
FT_TEST(test_parser_schema_repeat_enable)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = owner._mutex;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(mutex && mutex == owner._mutex && owner.is_thread_safe());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
