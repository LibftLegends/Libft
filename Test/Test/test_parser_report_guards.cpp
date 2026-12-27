#include "test_parser_guard_fixture.hpp"

// PSV-G01U
FT_TEST(test_parser_report_fresh_enable_thread_safety)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PSV-G01D
FT_TEST(test_parser_report_destroyed_enable_thread_safety)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PSV-G02U
FT_TEST(test_parser_report_fresh_lock)
{
    ft_dom_validation_report owner;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PSV-G02D
FT_TEST(test_parser_report_destroyed_lock)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PSV-G03U
FT_TEST(test_parser_report_fresh_unlock)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PSV-G03D
FT_TEST(test_parser_report_destroyed_unlock)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PSV-G04U
FT_TEST(test_parser_report_fresh_reset)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::reset", [&]()
    {
        (void)owner.reset();
        return ;
    }));
}

// PSV-G04D
FT_TEST(test_parser_report_destroyed_reset)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::reset", [&]()
    {
        (void)owner.reset();
        return ;
    }));
}

// PSV-G05U
FT_TEST(test_parser_report_fresh_mark_valid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::mark_valid", [&]()
    {
        owner.mark_valid();
        return ;
    }));
}

// PSV-G05D
FT_TEST(test_parser_report_destroyed_mark_valid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::mark_valid", [&]()
    {
        owner.mark_valid();
        return ;
    }));
}

// PSV-G06U
FT_TEST(test_parser_report_fresh_mark_invalid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::mark_invalid", [&]()
    {
        owner.mark_invalid();
        return ;
    }));
}

// PSV-G06D
FT_TEST(test_parser_report_destroyed_mark_invalid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::mark_invalid", [&]()
    {
        owner.mark_invalid();
        return ;
    }));
}

// PSV-G07U
FT_TEST(test_parser_report_fresh_valid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::valid", [&]()
    {
        (void)owner.valid();
        return ;
    }));
}

// PSV-G07D
FT_TEST(test_parser_report_destroyed_valid)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::valid", [&]()
    {
        (void)owner.valid();
        return ;
    }));
}

// PSV-G08U
FT_TEST(test_parser_report_fresh_add_error)
{
    ft_dom_validation_report owner;
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::add_error", [&]()
    {
        (void)owner.add_error(path, message);
        return ;
    }));
}

// PSV-G08D
FT_TEST(test_parser_report_destroyed_add_error)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::add_error", [&]()
    {
        (void)owner.add_error(path, message);
        return ;
    }));
}

// PSV-G09U
FT_TEST(test_parser_report_fresh_errors)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dom_validation_report::errors", [&]()
    {
        (void)owner.errors();
        return ;
    }));
}

// PSV-G09D
FT_TEST(test_parser_report_destroyed_errors)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dom_validation_report::errors", [&]()
    {
        (void)owner.errors();
        return ;
    }));
}

// PSRL-02
FT_TEST(test_parser_report_reinitialize)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    owner.mark_invalid();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(owner.valid() && owner.errors().size() == 0U);
    return (1);
}

// PSRL-04
FT_TEST(test_parser_report_duplicate_initialize)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
    owner.mark_invalid();
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_dom_validation_report::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PSRL-07
FT_TEST(test_parser_report_destroy_fresh)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PSV-L02U
FT_TEST(test_parser_report_safety_fresh)
{
    ft_dom_validation_report owner;
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// PSRL-08
FT_TEST(test_parser_report_destroy_destroyed)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    return (1);
}

// PSV-L02D
FT_TEST(test_parser_report_safety_destroyed)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// PSRL-11
FT_TEST(test_parser_report_disable_fresh)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSV-L03U
FT_TEST(test_parser_report_scope_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_validation_report owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSRL-12
FT_TEST(test_parser_report_disable_live)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSV-L03I
FT_TEST(test_parser_report_scope_live)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_validation_report owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        ft_string path;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
        ft_string message;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
        owner.mark_invalid();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSV-L01D
FT_TEST(test_parser_report_disable_destroyed)
{
    ft_dom_validation_report owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PSV-L03D
FT_TEST(test_parser_report_scope_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_validation_report owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        ft_string path;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
        ft_string message;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_error(path, message));
        owner.mark_invalid();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT(!owner._mutex);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSRL-14
FT_TEST(test_parser_report_repeat_enable)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report owner;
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
