#include "test_api_mutex_failure.hpp"
#include "test_parser_guard_fixture.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

namespace
{
void api_probe_headers(int32_t, const char *, void *)
{
    return ;
}
ft_bool api_probe_body(const char *, ft_size_t, ft_bool, void *)
{
    return (FT_TRUE);
}
}

// API-14a
FT_TEST(test_api_streaming_handler_double_init_guard)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED, "api_streaming_handler::initialize",
        [&]() { (void)source.initialize(); }, "initialize called on initialised instance"));
    return (1);
}

// API-16
FT_TEST(test_api_streaming_handler_restart_empty)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._headers_callback == ft_nullptr);
    FT_ASSERT(source._body_callback == ft_nullptr);
    FT_ASSERT(source._user_data == ft_nullptr);
    return (1);
}

// API-17
FT_TEST(test_api_streaming_handler_enable_thread_safety_uninitialised_guard)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::enable_thread_safety",
        [&]() { (void)source.enable_thread_safety(); }));
    return (1);
}

// API-18
FT_TEST(test_api_streaming_handler_enable_thread_safety_destroyed_guard)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::enable_thread_safety",
        [&]() { (void)source.enable_thread_safety(); }));
    return (1);
}

// API-19
FT_TEST(test_api_streaming_handler_disable_thread_safety_uninitialised_guard)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::disable_thread_safety",
        [&]() { (void)source.disable_thread_safety(); }));
    return (1);
}

// API-20
FT_TEST(test_api_streaming_handler_disable_thread_safety_destroyed_guard)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::disable_thread_safety",
        [&]() { (void)source.disable_thread_safety(); }));
    return (1);
}

// API-21
FT_TEST(test_api_streaming_handler_copy_self_preserves)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._headers_callback == api_probe_headers);
    FT_ASSERT(source._body_callback == api_probe_body);
    FT_ASSERT(source._user_data == &source);
    return (1);
}

// API-22
FT_TEST(test_api_streaming_handler_copy_from_fresh)
{
    api_streaming_handler source;
    api_streaming_handler target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::initialize(copy)",
        [&]() { (void)target.initialize(source); }, "source is uninitialised"));
    return (1);
}

// API-23
FT_TEST(test_api_streaming_handler_copy_from_destroyed)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-24
FT_TEST(test_api_streaming_handler_copy_replacement)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    target.set_user_data(&target);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._headers_callback == api_probe_headers);
    FT_ASSERT(target._body_callback == api_probe_body);
    FT_ASSERT(target._user_data == &source);
    FT_ASSERT(source._headers_callback == api_probe_headers);
    FT_ASSERT(source._body_callback == api_probe_body);
    FT_ASSERT(source._user_data == &source);
    return (1);
}

// API-25
FT_TEST(test_api_streaming_handler_rvalue_self_preserves)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._headers_callback == api_probe_headers);
    FT_ASSERT(source._body_callback == api_probe_body);
    FT_ASSERT(source._user_data == &source);
    return (1);
}

// API-26
FT_TEST(test_api_streaming_handler_rvalue_from_fresh)
{
    api_streaming_handler source;
    api_streaming_handler target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::initialize(move)",
        [&]() { (void)target.initialize(ft_move(source)); }, "source is uninitialised"));
    return (1);
}

// API-27
FT_TEST(test_api_streaming_handler_rvalue_from_destroyed)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-28
FT_TEST(test_api_streaming_handler_rvalue_replacement)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    target.set_user_data(&target);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._headers_callback == api_probe_headers);
    FT_ASSERT(target._body_callback == api_probe_body);
    FT_ASSERT(target._user_data == &source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-29
FT_TEST(test_api_streaming_handler_named_self_preserves)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._headers_callback == api_probe_headers);
    FT_ASSERT(source._body_callback == api_probe_body);
    FT_ASSERT(source._user_data == &source);
    return (1);
}

// API-30
FT_TEST(test_api_streaming_handler_named_from_fresh)
{
    api_streaming_handler source;
    api_streaming_handler target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::initialize(move)",
        [&]() { (void)target.move(source); }, "source is uninitialised"));
    return (1);
}

// API-31
FT_TEST(test_api_streaming_handler_named_from_destroyed)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-32
FT_TEST(test_api_streaming_handler_destroy_noop_uninitialised)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// API-33
FT_TEST(test_api_streaming_handler_destroy_noop_destroyed)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-54
FT_TEST(test_api_streaming_handler_wrapper_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(1, api_mutex_failure(source, heap, FT_FALSE));
    return (1);
}

// API-55
FT_TEST(test_api_streaming_handler_native_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(1, api_mutex_failure(source, heap, FT_TRUE));
    return (1);
}

// API-56
FT_TEST(test_api_streaming_handler_copy_source_lock_error)
{
    api_streaming_handler source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_headers_callback(api_probe_headers);
    source.set_body_callback(api_probe_body);
    source.set_user_data(&source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    api_streaming_handler target;
    int32_t result;
    {
        parser_lock_error deny;
        result = target.initialize(source);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex);
    FT_ASSERT(source._headers_callback == api_probe_headers);
    FT_ASSERT(source._body_callback == api_probe_body);
    FT_ASSERT(source._user_data == &source);
    return (1);
}

// API-15a
FT_TEST(test_api_retry_policy_double_init_guard)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED, "api_retry_policy::initialize",
        [&]() { (void)source.initialize(); }, "initialize called on initialised instance"));
    return (1);
}

// API-35
FT_TEST(test_api_retry_policy_restart_empty)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source._max_attempts);
    FT_ASSERT_EQ(0, source._initial_delay_ms);
    FT_ASSERT_EQ(0, source._max_delay_ms);
    FT_ASSERT_EQ(0, source._backoff_multiplier);
    FT_ASSERT_EQ(0, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(0, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(0, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-36
FT_TEST(test_api_retry_policy_enable_thread_safety_uninitialised_guard)
{
    api_retry_policy source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::enable_thread_safety",
        [&]() { (void)source.enable_thread_safety(); }));
    return (1);
}

// API-37
FT_TEST(test_api_retry_policy_enable_thread_safety_destroyed_guard)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::enable_thread_safety",
        [&]() { (void)source.enable_thread_safety(); }));
    return (1);
}

// API-38
FT_TEST(test_api_retry_policy_disable_thread_safety_uninitialised_guard)
{
    api_retry_policy source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::disable_thread_safety",
        [&]() { (void)source.disable_thread_safety(); }));
    return (1);
}

// API-39
FT_TEST(test_api_retry_policy_disable_thread_safety_destroyed_guard)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::disable_thread_safety",
        [&]() { (void)source.disable_thread_safety(); }));
    return (1);
}

// API-40
FT_TEST(test_api_retry_policy_copy_self_preserves)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(3, source._max_attempts);
    FT_ASSERT_EQ(4, source._initial_delay_ms);
    FT_ASSERT_EQ(5, source._max_delay_ms);
    FT_ASSERT_EQ(6, source._backoff_multiplier);
    FT_ASSERT_EQ(7, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-41
FT_TEST(test_api_retry_policy_copy_from_fresh)
{
    api_retry_policy source;
    api_retry_policy target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::initialize(copy)",
        [&]() { (void)target.initialize(source); }, "source is uninitialised"));
    return (1);
}

// API-42
FT_TEST(test_api_retry_policy_copy_from_destroyed)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_retry_policy target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-43
FT_TEST(test_api_retry_policy_copy_replacement)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    api_retry_policy target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    target.set_max_attempts(77);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(3, target._max_attempts);
    FT_ASSERT_EQ(4, target._initial_delay_ms);
    FT_ASSERT_EQ(5, target._max_delay_ms);
    FT_ASSERT_EQ(6, target._backoff_multiplier);
    FT_ASSERT_EQ(7, target._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, target._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, target._circuit_breaker_half_open_successes);
    FT_ASSERT_EQ(3, source._max_attempts);
    FT_ASSERT_EQ(4, source._initial_delay_ms);
    FT_ASSERT_EQ(5, source._max_delay_ms);
    FT_ASSERT_EQ(6, source._backoff_multiplier);
    FT_ASSERT_EQ(7, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-44
FT_TEST(test_api_retry_policy_rvalue_self_preserves)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(3, source._max_attempts);
    FT_ASSERT_EQ(4, source._initial_delay_ms);
    FT_ASSERT_EQ(5, source._max_delay_ms);
    FT_ASSERT_EQ(6, source._backoff_multiplier);
    FT_ASSERT_EQ(7, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-45
FT_TEST(test_api_retry_policy_rvalue_from_fresh)
{
    api_retry_policy source;
    api_retry_policy target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::initialize(copy)",
        [&]() { (void)target.initialize(ft_move(source)); }, "source is uninitialised"));
    return (1);
}

// API-46
FT_TEST(test_api_retry_policy_rvalue_from_destroyed)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_retry_policy target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-47
FT_TEST(test_api_retry_policy_rvalue_replacement)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    api_retry_policy target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    target.set_max_attempts(77);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(3, target._max_attempts);
    FT_ASSERT_EQ(4, target._initial_delay_ms);
    FT_ASSERT_EQ(5, target._max_delay_ms);
    FT_ASSERT_EQ(6, target._backoff_multiplier);
    FT_ASSERT_EQ(7, target._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, target._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, target._circuit_breaker_half_open_successes);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-48
FT_TEST(test_api_retry_policy_named_self_preserves)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(3, source._max_attempts);
    FT_ASSERT_EQ(4, source._initial_delay_ms);
    FT_ASSERT_EQ(5, source._max_delay_ms);
    FT_ASSERT_EQ(6, source._backoff_multiplier);
    FT_ASSERT_EQ(7, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-49
FT_TEST(test_api_retry_policy_named_from_fresh)
{
    api_retry_policy source;
    api_retry_policy target;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::initialize(copy)",
        [&]() { (void)target.move(source); }, "source is uninitialised"));
    return (1);
}

// API-50
FT_TEST(test_api_retry_policy_named_from_destroyed)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_retry_policy target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-51
FT_TEST(test_api_retry_policy_destroy_noop_uninitialised)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// API-52
FT_TEST(test_api_retry_policy_destroy_noop_destroyed)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// API-53
FT_TEST(test_api_retry_policy_destroy_resets_all)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex);
    FT_ASSERT_EQ(0, source._max_attempts);
    FT_ASSERT_EQ(0, source._initial_delay_ms);
    FT_ASSERT_EQ(0, source._max_delay_ms);
    FT_ASSERT_EQ(0, source._backoff_multiplier);
    FT_ASSERT_EQ(0, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(0, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(0, source._circuit_breaker_half_open_successes);
    return (1);
}

// API-57
FT_TEST(test_api_retry_policy_wrapper_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(1, api_mutex_failure(source, heap, FT_FALSE));
    return (1);
}

// API-58
FT_TEST(test_api_retry_policy_native_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(1, api_mutex_failure(source, heap, FT_TRUE));
    return (1);
}

// API-59
FT_TEST(test_api_retry_policy_copy_source_lock_error)
{
    api_retry_policy source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_max_attempts(3);
    source.set_initial_delay_ms(4);
    source.set_max_delay_ms(5);
    source.set_backoff_multiplier(6);
    source.set_circuit_breaker_threshold(7);
    source.set_circuit_breaker_cooldown_ms(8);
    source.set_circuit_breaker_half_open_successes(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    api_retry_policy target;
    int32_t result;
    {
        parser_lock_error deny;
        result = target.initialize(source);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex);
    FT_ASSERT_EQ(3, source._max_attempts);
    FT_ASSERT_EQ(4, source._initial_delay_ms);
    FT_ASSERT_EQ(5, source._max_delay_ms);
    FT_ASSERT_EQ(6, source._backoff_multiplier);
    FT_ASSERT_EQ(7, source._circuit_breaker_threshold);
    FT_ASSERT_EQ(8, source._circuit_breaker_cooldown_ms);
    FT_ASSERT_EQ(9, source._circuit_breaker_half_open_successes);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    return (1);
}
