#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/api_internal.hpp"
#include "../../Modules/Template/move.hpp"

// API-POOL-H01
FT_TEST(test_api_pool_enable_thread_safety_uninitialised)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::enable_thread_safety", "api_connection_pool_handle::enable_thread_safety",
        [&]() { (void)handle.enable_thread_safety(); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-H03
FT_TEST(test_api_pool_disable_thread_safety_uninitialised)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::disable_thread_safety", "api_connection_pool_handle::disable_thread_safety",
        [&]() { (void)handle.disable_thread_safety(); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-H05
FT_TEST(test_api_pool_lock_uninitialised)
{
    api_connection_pool_handle handle;
    ft_bool locked = FT_TRUE;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)handle.lock(&locked); },
        [&]() { return (!locked); }));
    return (1);
}

// API-POOL-H07
FT_TEST(test_api_pool_lock_null_uninitialised)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)handle.lock(ft_nullptr); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-P01-U
FT_TEST(test_api_pool_acquire_uninitialised)
{
    api_connection_pool_handle handle;
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)api_connection_pool_acquire(handle, "localhost", 8080, api_connection_security_mode::PLAIN, ft_nullptr); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P02-U
FT_TEST(test_api_pool_mark_idle_uninitialised)
{
    api_connection_pool_handle handle;
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_mark_idle(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P03-U
FT_TEST(test_api_pool_evict_uninitialised)
{
    api_connection_pool_handle handle;
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_evict(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P04-U
FT_TEST(test_api_pool_disable_store_uninitialised)
{
    api_connection_pool_handle handle;
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_disable_store(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-H02
FT_TEST(test_api_pool_enable_thread_safety_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::enable_thread_safety", "api_connection_pool_handle::enable_thread_safety",
        [&]() { (void)handle.enable_thread_safety(); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-H04
FT_TEST(test_api_pool_disable_thread_safety_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::disable_thread_safety", "api_connection_pool_handle::disable_thread_safety",
        [&]() { (void)handle.disable_thread_safety(); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-H06
FT_TEST(test_api_pool_lock_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    ft_bool locked = FT_TRUE;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)handle.lock(&locked); },
        [&]() { return (!locked); }));
    return (1);
}

// API-POOL-H08
FT_TEST(test_api_pool_lock_null_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)handle.lock(ft_nullptr); },
        [&]() { return (handle._mutex == ft_nullptr); }));
    return (1);
}

// API-POOL-P01-D
FT_TEST(test_api_pool_acquire_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { (void)api_connection_pool_acquire(handle, "localhost", 8080, api_connection_security_mode::PLAIN, ft_nullptr); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P02-D
FT_TEST(test_api_pool_mark_idle_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_mark_idle(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P03-D
FT_TEST(test_api_pool_evict_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_evict(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-P04-D
FT_TEST(test_api_pool_disable_store_destroyed)
{
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.destroy());
    const ft_size_t acquires = api_debug_get_connection_pool_acquires();
    const ft_size_t reuses = api_debug_get_connection_pool_reuses();
    const ft_size_t misses = api_debug_get_connection_pool_misses();
    handle.should_store = FT_TRUE;
    handle.socket_timeout_ms = 76;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_connection_pool_handle::lock", "api_connection_pool_handle::lock",
        [&]() { api_connection_pool_disable_store(handle); },
        [&]() { return (handle.should_store && !handle.has_socket && handle.socket_timeout_ms == 76
            && acquires == api_debug_get_connection_pool_acquires()
            && reuses == api_debug_get_connection_pool_reuses()
            && misses == api_debug_get_connection_pool_misses()); }));
    return (1);
}

// API-POOL-L01
FT_TEST(test_api_pool_duplicate_initialize)
{
    api_connection_pool_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED,
        "api_connection_pool_handle::initialize", [&]() { (void)owner.initialize(); },
        "initialize called on initialised instance"));
    return (1);
}

// API-POOL-L02
FT_TEST(test_api_pool_destroy_fresh)
{
    api_connection_pool_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// API-POOL-L03
FT_TEST(test_api_pool_destroy_twice)
{
    api_connection_pool_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// API-POOL-L04
FT_TEST(test_api_pool_reinitialize_defaults)
{
    api_connection_pool_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner.key.size());
    FT_ASSERT(!owner.has_socket && !owner.from_pool && !owner.should_store);
    FT_ASSERT(owner.security_mode == api_connection_security_mode::PLAIN);
    return (1);
}

// API-POOL-L05
FT_TEST(test_api_pool_copy_fresh_source)
{
    api_connection_pool_handle owner;
    api_connection_pool_handle source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::initialize(copy)", [&]() { (void)owner.initialize(source); },
        "source is uninitialised"));
    return (1);
}

// API-POOL-L06
FT_TEST(test_api_pool_rvalue_fresh_source)
{
    api_connection_pool_handle owner;
    api_connection_pool_handle source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::initialize(move)", [&]() { (void)owner.initialize(ft_move(source)); },
        "source is uninitialised"));
    return (1);
}

// API-POOL-L07
FT_TEST(test_api_pool_move_fresh_source)
{
    api_connection_pool_handle owner;
    api_connection_pool_handle source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_connection_pool_handle::initialize(move)", [&]() { (void)owner.move(source); },
        "source is uninitialised"));
    return (1);
}
