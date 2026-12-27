#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/api_http_internal.hpp"
#include "../../Modules/API/api.hpp"

// API-BOUND-01U
FT_TEST(test_api_streaming_handler_reset_uninitialised)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::reset", [&]()
    {
        owner.reset();
    }));
    return (1);
}

// API-BOUND-01D
FT_TEST(test_api_streaming_handler_reset_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::reset", [&]()
    {
        owner.reset();
    }));
    return (1);
}

// API-BOUND-02U
FT_TEST(test_api_streaming_handler_set_headers_callback_uninitialised)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::set_headers_callback", [&]()
    {
        owner.set_headers_callback([](int32_t, const char *, void *) {});
    }));
    return (1);
}

// API-BOUND-02D
FT_TEST(test_api_streaming_handler_set_headers_callback_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::set_headers_callback", [&]()
    {
        owner.set_headers_callback([](int32_t, const char *, void *) {});
    }));
    return (1);
}

// API-BOUND-03U
FT_TEST(test_api_streaming_handler_set_body_callback_uninitialised)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::set_body_callback", [&]()
    {
        owner.set_body_callback([](const char *, ft_size_t, ft_bool, void *) -> ft_bool { return (FT_TRUE); });
    }));
    return (1);
}

// API-BOUND-03D
FT_TEST(test_api_streaming_handler_set_body_callback_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::set_body_callback", [&]()
    {
        owner.set_body_callback([](const char *, ft_size_t, ft_bool, void *) -> ft_bool { return (FT_TRUE); });
    }));
    return (1);
}

// API-BOUND-04U
FT_TEST(test_api_streaming_handler_set_user_data_uninitialised)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::set_user_data", [&]()
    {
        owner.set_user_data(&owner);
    }));
    return (1);
}

// API-BOUND-04D
FT_TEST(test_api_streaming_handler_set_user_data_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::set_user_data", [&]()
    {
        owner.set_user_data(&owner);
    }));
    return (1);
}

// API-BOUND-05U
FT_TEST(test_api_streaming_handler_invoke_headers_callback_uninitialised)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::invoke_headers_callback", [&]()
    {
        (void)owner.invoke_headers_callback(200, "X-Test: ok");
    }));
    return (1);
}

// API-BOUND-05D
FT_TEST(test_api_streaming_handler_invoke_headers_callback_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::invoke_headers_callback", [&]()
    {
        (void)owner.invoke_headers_callback(200, "X-Test: ok");
    }));
    return (1);
}

// API-BOUND-06U
FT_TEST(test_api_streaming_handler_invoke_body_callback_uninitialised)
{
    api_streaming_handler owner;
    ft_bool proceed = FT_TRUE;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_streaming_handler::invoke_body_callback", [&]()
    {
        (void)owner.invoke_body_callback("x", 1, FT_FALSE, proceed);
    }));
    return (1);
}

// API-BOUND-06D
FT_TEST(test_api_streaming_handler_invoke_body_callback_destroyed)
{
    api_streaming_handler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool proceed = FT_TRUE;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_streaming_handler::invoke_body_callback", [&]()
    {
        (void)owner.invoke_body_callback("x", 1, FT_FALSE, proceed);
    }));
    return (1);
}

// API-BOUND-07U
FT_TEST(test_api_retry_policy_reset_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::reset", [&]()
    {
        owner.reset();
    }));
    return (1);
}

// API-BOUND-07D
FT_TEST(test_api_retry_policy_reset_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::reset", [&]()
    {
        owner.reset();
    }));
    return (1);
}

// API-BOUND-08U
FT_TEST(test_api_retry_policy_set_max_attempts_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_max_attempts", [&]()
    {
        owner.set_max_attempts(2);
    }));
    return (1);
}

// API-BOUND-08D
FT_TEST(test_api_retry_policy_set_max_attempts_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_max_attempts", [&]()
    {
        owner.set_max_attempts(2);
    }));
    return (1);
}

// API-BOUND-09U
FT_TEST(test_api_retry_policy_set_initial_delay_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_initial_delay_ms", [&]()
    {
        owner.set_initial_delay_ms(2);
    }));
    return (1);
}

// API-BOUND-09D
FT_TEST(test_api_retry_policy_set_initial_delay_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_initial_delay_ms", [&]()
    {
        owner.set_initial_delay_ms(2);
    }));
    return (1);
}

// API-BOUND-10U
FT_TEST(test_api_retry_policy_set_max_delay_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_max_delay_ms", [&]()
    {
        owner.set_max_delay_ms(2);
    }));
    return (1);
}

// API-BOUND-10D
FT_TEST(test_api_retry_policy_set_max_delay_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_max_delay_ms", [&]()
    {
        owner.set_max_delay_ms(2);
    }));
    return (1);
}

// API-BOUND-11U
FT_TEST(test_api_retry_policy_set_backoff_multiplier_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_backoff_multiplier", [&]()
    {
        owner.set_backoff_multiplier(2);
    }));
    return (1);
}

// API-BOUND-11D
FT_TEST(test_api_retry_policy_set_backoff_multiplier_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_backoff_multiplier", [&]()
    {
        owner.set_backoff_multiplier(2);
    }));
    return (1);
}

// API-BOUND-12U
FT_TEST(test_api_retry_policy_set_circuit_breaker_threshold_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_circuit_breaker_threshold", [&]()
    {
        owner.set_circuit_breaker_threshold(2);
    }));
    return (1);
}

// API-BOUND-12D
FT_TEST(test_api_retry_policy_set_circuit_breaker_threshold_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_circuit_breaker_threshold", [&]()
    {
        owner.set_circuit_breaker_threshold(2);
    }));
    return (1);
}

// API-BOUND-13U
FT_TEST(test_api_retry_policy_set_circuit_breaker_cooldown_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_circuit_breaker_cooldown_ms", [&]()
    {
        owner.set_circuit_breaker_cooldown_ms(2);
    }));
    return (1);
}

// API-BOUND-13D
FT_TEST(test_api_retry_policy_set_circuit_breaker_cooldown_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_circuit_breaker_cooldown_ms", [&]()
    {
        owner.set_circuit_breaker_cooldown_ms(2);
    }));
    return (1);
}

// API-BOUND-14U
FT_TEST(test_api_retry_policy_set_circuit_breaker_half_open_successes_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::set_circuit_breaker_half_open_successes", [&]()
    {
        owner.set_circuit_breaker_half_open_successes(2);
    }));
    return (1);
}

// API-BOUND-14D
FT_TEST(test_api_retry_policy_set_circuit_breaker_half_open_successes_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::set_circuit_breaker_half_open_successes", [&]()
    {
        owner.set_circuit_breaker_half_open_successes(2);
    }));
    return (1);
}

// API-BOUND-15U
FT_TEST(test_api_retry_policy_get_max_attempts_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_max_attempts", [&]()
    {
        (void)owner.get_max_attempts();
    }));
    return (1);
}

// API-BOUND-15D
FT_TEST(test_api_retry_policy_get_max_attempts_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_max_attempts", [&]()
    {
        (void)owner.get_max_attempts();
    }));
    return (1);
}

// API-BOUND-16U
FT_TEST(test_api_retry_policy_get_initial_delay_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_initial_delay_ms", [&]()
    {
        (void)owner.get_initial_delay_ms();
    }));
    return (1);
}

// API-BOUND-16D
FT_TEST(test_api_retry_policy_get_initial_delay_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_initial_delay_ms", [&]()
    {
        (void)owner.get_initial_delay_ms();
    }));
    return (1);
}

// API-BOUND-17U
FT_TEST(test_api_retry_policy_get_max_delay_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_max_delay_ms", [&]()
    {
        (void)owner.get_max_delay_ms();
    }));
    return (1);
}

// API-BOUND-17D
FT_TEST(test_api_retry_policy_get_max_delay_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_max_delay_ms", [&]()
    {
        (void)owner.get_max_delay_ms();
    }));
    return (1);
}

// API-BOUND-18U
FT_TEST(test_api_retry_policy_get_backoff_multiplier_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_backoff_multiplier", [&]()
    {
        (void)owner.get_backoff_multiplier();
    }));
    return (1);
}

// API-BOUND-18D
FT_TEST(test_api_retry_policy_get_backoff_multiplier_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_backoff_multiplier", [&]()
    {
        (void)owner.get_backoff_multiplier();
    }));
    return (1);
}

// API-BOUND-19U
FT_TEST(test_api_retry_policy_get_circuit_breaker_threshold_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_circuit_breaker_threshold", [&]()
    {
        (void)owner.get_circuit_breaker_threshold();
    }));
    return (1);
}

// API-BOUND-19D
FT_TEST(test_api_retry_policy_get_circuit_breaker_threshold_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_circuit_breaker_threshold", [&]()
    {
        (void)owner.get_circuit_breaker_threshold();
    }));
    return (1);
}

// API-BOUND-20U
FT_TEST(test_api_retry_policy_get_circuit_breaker_cooldown_ms_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_circuit_breaker_cooldown_ms", [&]()
    {
        (void)owner.get_circuit_breaker_cooldown_ms();
    }));
    return (1);
}

// API-BOUND-20D
FT_TEST(test_api_retry_policy_get_circuit_breaker_cooldown_ms_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_circuit_breaker_cooldown_ms", [&]()
    {
        (void)owner.get_circuit_breaker_cooldown_ms();
    }));
    return (1);
}

// API-BOUND-21U
FT_TEST(test_api_retry_policy_get_circuit_breaker_half_open_successes_uninitialised)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_policy::get_circuit_breaker_half_open_successes", [&]()
    {
        (void)owner.get_circuit_breaker_half_open_successes();
    }));
    return (1);
}

// API-BOUND-21D
FT_TEST(test_api_retry_policy_get_circuit_breaker_half_open_successes_destroyed)
{
    api_retry_policy owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_retry_policy::get_circuit_breaker_half_open_successes", [&]()
    {
        (void)owner.get_circuit_breaker_half_open_successes();
    }));
    return (1);
}
