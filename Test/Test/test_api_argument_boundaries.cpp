#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/API/api_http_internal.hpp"

namespace
{
thread_local uint32_t api_boundary_events;

struct boundary_transport
{
    api_transport_hooks previous{};
    ft_bool restore = FT_FALSE;
    boundary_transport()
    {
        const auto *installed = api_get_transport_hooks();
        if (installed)
        {
            previous = *installed;
            restore = FT_TRUE;
        }
        api_boundary_events = 0;
        api_transport_hooks hooks{};
        const auto stream = [](auto...) -> ft_bool
        {
            ++api_boundary_events;
            return (FT_FALSE);
        };
        const auto response = [](auto...) -> char *
        {
            ++api_boundary_events;
            return (ft_nullptr);
        };
        hooks.request_stream = stream;
        hooks.request_stream_http2 = stream;
        hooks.request_stream_host = stream;
        hooks.request_stream_tls = stream;
        hooks.request_stream_tls_http2 = stream;
        hooks.request_string = response;
        hooks.request_string_http2 = response;
        hooks.request_string_host = response;
        hooks.request_string_tls = response;
        hooks.request_string_tls_http2 = response;
        hooks.request_https = response;
        hooks.request_https_http2 = response;
        hooks.request_string_async = stream;
        hooks.request_string_tls_async = stream;
        api_set_transport_hooks(&hooks);
    }
    ~boundary_transport()
    {
        if (restore)
            api_set_transport_hooks(&previous);
        else
            api_clear_transport_hooks();
    }
};

void boundary_callbacks(api_streaming_handler &handler)
{
    handler.set_headers_callback([](int32_t, const char *, void *)
    {
        ++api_boundary_events;
    });
    handler.set_body_callback([](const char *, ft_size_t, ft_bool, void *) -> ft_bool
    {
        ++api_boundary_events;
        return (FT_TRUE);
    });
}
}

// API-BOUND-22U
FT_TEST(test_api_request_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request", "api_streaming_handler::",
        [&]() { (void)api_request("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-22D
FT_TEST(test_api_request_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request", "api_streaming_handler::",
        [&]() { (void)api_request("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-23U
FT_TEST(test_api_request_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request", "api_retry_policy::",
        [&]() { (void)api_request("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-23D
FT_TEST(test_api_request_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request", "api_retry_policy::",
        [&]() { (void)api_request("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-24U
FT_TEST(test_api_request_stream_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream", "api_streaming_handler::",
        [&]() { (void)api_request_stream("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-24D
FT_TEST(test_api_request_stream_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream", "api_streaming_handler::",
        [&]() { (void)api_request_stream("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-25U
FT_TEST(test_api_request_stream_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream", "api_retry_policy::",
        [&]() { (void)api_request_stream("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-25D
FT_TEST(test_api_request_stream_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream", "api_retry_policy::",
        [&]() { (void)api_request_stream("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-26U
FT_TEST(test_api_request_stream_http2_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_http2", "api_streaming_handler::",
        [&]() { (void)api_request_stream_http2("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-26D
FT_TEST(test_api_request_stream_http2_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_http2", "api_streaming_handler::",
        [&]() { (void)api_request_stream_http2("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-27U
FT_TEST(test_api_request_stream_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_http2", "api_retry_policy::",
        [&]() { (void)api_request_stream_http2("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-27D
FT_TEST(test_api_request_stream_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_http2", "api_retry_policy::",
        [&]() { (void)api_request_stream_http2("127.0.0.1", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-28U
FT_TEST(test_api_request_stream_host_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_host", "api_streaming_handler::",
        [&]() { (void)api_request_stream_host("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-28D
FT_TEST(test_api_request_stream_host_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_host", "api_streaming_handler::",
        [&]() { (void)api_request_stream_host("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-29U
FT_TEST(test_api_request_stream_host_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_host", "api_retry_policy::",
        [&]() { (void)api_request_stream_host("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-29D
FT_TEST(test_api_request_stream_host_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_host", "api_retry_policy::",
        [&]() { (void)api_request_stream_host("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-30U
FT_TEST(test_api_request_stream_tls_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_tls", "api_streaming_handler::",
        [&]() { (void)api_request_stream_tls("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-30D
FT_TEST(test_api_request_stream_tls_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_tls", "api_streaming_handler::",
        [&]() { (void)api_request_stream_tls("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-31U
FT_TEST(test_api_request_stream_tls_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_tls", "api_retry_policy::",
        [&]() { (void)api_request_stream_tls("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-31D
FT_TEST(test_api_request_stream_tls_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_tls", "api_retry_policy::",
        [&]() { (void)api_request_stream_tls("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-32U
FT_TEST(test_api_request_stream_tls_http2_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_tls_http2", "api_streaming_handler::",
        [&]() { (void)api_request_stream_tls_http2("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-32D
FT_TEST(test_api_request_stream_tls_http2_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_tls_http2", "api_streaming_handler::",
        [&]() { (void)api_request_stream_tls_http2("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-33U
FT_TEST(test_api_request_stream_tls_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_stream_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_stream_tls_http2("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-33D
FT_TEST(test_api_request_stream_tls_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_stream_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_stream_tls_http2("localhost", 8080, "GET", "/check", &handler, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-34U
FT_TEST(test_api_request_string_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string", "api_retry_policy::",
        [&]() { (void)api_request_string("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-34D
FT_TEST(test_api_request_string_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string", "api_retry_policy::",
        [&]() { (void)api_request_string("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-35U
FT_TEST(test_api_request_string_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_http2", "api_retry_policy::",
        [&]() { (void)api_request_string_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-35D
FT_TEST(test_api_request_string_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_http2", "api_retry_policy::",
        [&]() { (void)api_request_string_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-36U
FT_TEST(test_api_request_string_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_bearer("127.0.0.1", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-36D
FT_TEST(test_api_request_string_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_bearer("127.0.0.1", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-37U
FT_TEST(test_api_request_string_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_basic("127.0.0.1", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-37D
FT_TEST(test_api_request_string_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_basic("127.0.0.1", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-38U
FT_TEST(test_api_request_https_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_https", "api_retry_policy::",
        [&]() { (void)api_request_https("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-38D
FT_TEST(test_api_request_https_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_https", "api_retry_policy::",
        [&]() { (void)api_request_https("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-39U
FT_TEST(test_api_request_https_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_https_http2", "api_retry_policy::",
        [&]() { (void)api_request_https_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-39D
FT_TEST(test_api_request_https_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_https_http2", "api_retry_policy::",
        [&]() { (void)api_request_https_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, FT_TRUE, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-40U
FT_TEST(test_api_request_string_tls_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_tls", "api_retry_policy::",
        [&]() { (void)api_request_string_tls("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-40D
FT_TEST(test_api_request_string_tls_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_tls", "api_retry_policy::",
        [&]() { (void)api_request_string_tls("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-41U
FT_TEST(test_api_request_string_tls_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_http2("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-41D
FT_TEST(test_api_request_string_tls_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_http2("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-42U
FT_TEST(test_api_request_string_host_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_host", "api_retry_policy::",
        [&]() { (void)api_request_string_host("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-42D
FT_TEST(test_api_request_string_host_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_host", "api_retry_policy::",
        [&]() { (void)api_request_string_host("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-43U
FT_TEST(test_api_request_string_host_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_host_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_host_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-43D
FT_TEST(test_api_request_string_host_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_host_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_host_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-44U
FT_TEST(test_api_request_string_host_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_host_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_host_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-44D
FT_TEST(test_api_request_string_host_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_host_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_host_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-45U
FT_TEST(test_api_request_json_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json", "api_retry_policy::",
        [&]() { (void)api_request_json("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-45D
FT_TEST(test_api_request_json_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json", "api_retry_policy::",
        [&]() { (void)api_request_json("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-46U
FT_TEST(test_api_request_json_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_http2", "api_retry_policy::",
        [&]() { (void)api_request_json_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-46D
FT_TEST(test_api_request_json_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_http2", "api_retry_policy::",
        [&]() { (void)api_request_json_http2("127.0.0.1", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-47U
FT_TEST(test_api_request_json_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_bearer("127.0.0.1", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-47D
FT_TEST(test_api_request_json_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_bearer("127.0.0.1", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-48U
FT_TEST(test_api_request_json_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_basic("127.0.0.1", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-48D
FT_TEST(test_api_request_json_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_basic("127.0.0.1", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-49U
FT_TEST(test_api_request_json_tls_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_tls", "api_retry_policy::",
        [&]() { (void)api_request_json_tls("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-49D
FT_TEST(test_api_request_json_tls_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_tls", "api_retry_policy::",
        [&]() { (void)api_request_json_tls("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-50U
FT_TEST(test_api_request_json_tls_http2_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_http2("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-50D
FT_TEST(test_api_request_json_tls_http2_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_tls_http2", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_http2("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, ft_nullptr, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-51U
FT_TEST(test_api_request_json_host_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_host", "api_retry_policy::",
        [&]() { (void)api_request_json_host("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-51D
FT_TEST(test_api_request_json_host_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_host", "api_retry_policy::",
        [&]() { (void)api_request_json_host("localhost", 8080, "GET", "/check", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-52U
FT_TEST(test_api_request_json_host_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_host_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_host_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-52D
FT_TEST(test_api_request_json_host_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_host_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_host_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-53U
FT_TEST(test_api_request_json_host_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_host_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_host_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-53D
FT_TEST(test_api_request_json_host_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_host_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_host_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-54U
FT_TEST(test_api_request_string_tls_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_tls_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-54D
FT_TEST(test_api_request_string_tls_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_tls_bearer", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-55U
FT_TEST(test_api_request_json_tls_bearer_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_tls_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-55D
FT_TEST(test_api_request_json_tls_bearer_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_tls_bearer", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_bearer("localhost", 8080, "GET", "/check", "fixture", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-56U
FT_TEST(test_api_request_string_tls_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_tls_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-56D
FT_TEST(test_api_request_string_tls_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_tls_basic", "api_retry_policy::",
        [&]() { (void)api_request_string_tls_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-57U
FT_TEST(test_api_request_json_tls_basic_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_tls_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-57D
FT_TEST(test_api_request_json_tls_basic_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_tls_basic", "api_retry_policy::",
        [&]() { (void)api_request_json_tls_basic("localhost", 8080, "GET", "/check", "fixture:local", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-58U
FT_TEST(test_api_request_string_url_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_string_url", "api_retry_policy::",
        [&]() { (void)api_request_string_url("http://127.0.0.1:8080/check", "GET", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-58D
FT_TEST(test_api_request_string_url_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_string_url", "api_retry_policy::",
        [&]() { (void)api_request_string_url("http://127.0.0.1:8080/check", "GET", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-59U
FT_TEST(test_api_request_json_url_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_request_json_url", "api_retry_policy::",
        [&]() { (void)api_request_json_url("http://127.0.0.1:8080/check", "GET", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-59D
FT_TEST(test_api_request_json_url_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_request_json_url", "api_retry_policy::",
        [&]() { (void)api_request_json_url("http://127.0.0.1:8080/check", "GET", ft_nullptr, ft_nullptr, ft_nullptr, 10, &policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-60U
FT_TEST(test_api_retry_get_attempt_settings_policy_uninitialised)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_retry_get_attempt_settings", "api_retry_policy::",
        [&]() { (void)api_retry_get_attempt_settings(&policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-60D
FT_TEST(test_api_retry_get_attempt_settings_policy_destroyed)
{
    boundary_transport transport;
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_retry_get_attempt_settings", "api_retry_policy::",
        [&]() { (void)api_retry_get_attempt_settings(&policy); },
        [&]() { return (api_boundary_events == 0); }));
    return (1);
}

// API-BOUND-61U
FT_TEST(test_api_http_stream_process_chunked_buffer_buffer_uninitialised)
{
    boundary_transport transport;
    ft_string buffer;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    int64_t remaining = 17;
    ft_bool trailers = FT_FALSE;
    ft_bool final_sent = FT_TRUE;
    int32_t error = -44;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_http_stream_process_chunked_buffer", "ft_string::",
        [&]() { (void)api_http_stream_process_chunked_buffer(buffer, remaining, trailers, final_sent, &handler, error); },
        [&]() { return (api_boundary_events == 0 && remaining == 17 && !trailers && final_sent); }));
    return (1);
}

// API-BOUND-61D
FT_TEST(test_api_http_stream_process_chunked_buffer_buffer_destroyed)
{
    boundary_transport transport;
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    boundary_callbacks(handler);
    int64_t remaining = 17;
    ft_bool trailers = FT_FALSE;
    ft_bool final_sent = FT_TRUE;
    int32_t error = -44;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_http_stream_process_chunked_buffer", "ft_string::",
        [&]() { (void)api_http_stream_process_chunked_buffer(buffer, remaining, trailers, final_sent, &handler, error); },
        [&]() { return (api_boundary_events == 0 && remaining == 17 && !trailers && final_sent); }));
    return (1);
}

// API-BOUND-62U
FT_TEST(test_api_http_stream_process_chunked_buffer_handler_uninitialised)
{
    boundary_transport transport;
    api_streaming_handler handler;
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize("0\r\n\r\n"));
    int64_t remaining = 17;
    ft_bool trailers = FT_FALSE;
    ft_bool final_sent = FT_TRUE;
    int32_t error = -44;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_http_stream_process_chunked_buffer", "api_streaming_handler::",
        [&]() { (void)api_http_stream_process_chunked_buffer(buffer, remaining, trailers, final_sent, &handler, error); },
        [&]() { return (api_boundary_events == 0 && remaining == 17 && !trailers && final_sent); }));
    return (1);
}

// API-BOUND-62D
FT_TEST(test_api_http_stream_process_chunked_buffer_handler_destroyed)
{
    boundary_transport transport;
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.destroy());
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize("0\r\n\r\n"));
    int64_t remaining = 17;
    ft_bool trailers = FT_FALSE;
    ft_bool final_sent = FT_TRUE;
    int32_t error = -44;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_http_stream_process_chunked_buffer", "api_streaming_handler::",
        [&]() { (void)api_http_stream_process_chunked_buffer(buffer, remaining, trailers, final_sent, &handler, error); },
        [&]() { return (api_boundary_events == 0 && remaining == 17 && !trailers && final_sent); }));
    return (1);
}
