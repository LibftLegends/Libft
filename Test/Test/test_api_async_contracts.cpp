#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/promise.hpp"
#include "../../Modules/Threading/thread.hpp"
#include "../../Modules/Networking/openssl_support.hpp"

namespace
{
struct async_observer
{
    api_transport_hooks previous{};
    ft_bool restore = FT_FALSE;
    uint32_t calls = 0;
    uint32_t callbacks = 0;
    int32_t status = -1;
    ft_bool reject = FT_FALSE;
    ft_bool malformed = FT_FALSE;
    ft_bool empty = FT_FALSE;
    thread_probe::events worker{};
    thread_probe::events *prior = thread_probe::current;

    explicit async_observer(ft_bool launch = FT_FALSE)
    {
        const auto *installed = api_get_transport_hooks();
        if (installed)
        {
            previous = *installed;
            restore = FT_TRUE;
        }
        worker.fail_create = FT_TRUE;
        thread_probe::current = &worker;
        api_transport_hooks hooks{};
        hooks.user_data = this;
        const auto submit = [](const char *, uint16_t, const char *, const char *,
            api_callback callback, void *data, json_group *, const char *, int32_t,
            void *context) -> ft_bool
        {
            auto &probe = *static_cast<async_observer *>(context);
            ++probe.calls;
            if (probe.reject || !callback)
                return (FT_FALSE);
            char *body = ft_nullptr;
            if (probe.malformed)
            {
                body = static_cast<char *>(cma_malloc(2));
                if (!body)
                    return (FT_FALSE);
                ft_memcpy(body, "{", 2);
            }
            callback(body, 555, data);
            return (FT_TRUE);
        };
        if (!launch)
        {
            hooks.request_string_async = submit;
            hooks.request_string_tls_async = submit;
        }
        hooks.request_string = [](const char *, uint16_t, const char *, const char *,
            json_group *, const char *, int32_t *, int32_t, const api_retry_policy *, void *data) -> char *
        {
            ++static_cast<async_observer *>(data)->calls;
            return (ft_nullptr);
        };
        hooks.request_string_tls = hooks.request_string;
        api_set_transport_hooks(&hooks);
    }

    ~async_observer()
    {
        thread_probe::current = prior;
        if (restore)
            api_set_transport_hooks(&previous);
        else
            api_clear_transport_hooks();
    }
};

template <typename T>
void async_result(T *body, int32_t status, void *context)
{
    auto &probe = *static_cast<async_observer *>(context);
    ++probe.callbacks;
    probe.empty = body == ft_nullptr;
    probe.status = status;
}

struct callback_pair
{
    api_json_callback callback;
    void *data;
};
}

// AP-01
FT_TEST(test_api_request_string_async_null_endpoint)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_async(ft_nullptr, 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-02
FT_TEST(test_api_request_string_async_null_method)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-03
FT_TEST(test_api_request_string_async_null_path)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_async("127.0.0.1", 443, "GET", ft_nullptr,
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-04
FT_TEST(test_api_request_json_async_null_endpoint)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async(ft_nullptr, 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-05
FT_TEST(test_api_request_json_async_null_method)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-06
FT_TEST(test_api_request_json_async_null_path)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async("127.0.0.1", 443, "GET", ft_nullptr,
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-07
FT_TEST(test_api_request_json_async_null_callback)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async("127.0.0.1", 443, "GET", "/",
        ft_nullptr, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-08
FT_TEST(test_api_request_string_tls_async_null_endpoint)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_async(ft_nullptr, 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-09
FT_TEST(test_api_request_string_tls_async_null_method)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-10
FT_TEST(test_api_request_string_tls_async_null_path)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_async("127.0.0.1", 443, "GET", ft_nullptr,
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-11
FT_TEST(test_api_request_string_tls_async_null_callback)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_async("127.0.0.1", 443, "GET", "/",
        ft_nullptr, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-12
FT_TEST(test_api_request_json_tls_async_null_endpoint)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async(ft_nullptr, 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-13
FT_TEST(test_api_request_json_tls_async_null_method)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-14
FT_TEST(test_api_request_json_tls_async_null_path)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async("127.0.0.1", 443, "GET", ft_nullptr,
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-15
FT_TEST(test_api_request_json_tls_async_null_callback)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async("127.0.0.1", 443, "GET", "/",
        ft_nullptr, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

// AP-16
FT_TEST(test_api_request_json_async_context_denied)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(sizeof(callback_pair), heap.control.denied_size);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-17
FT_TEST(test_api_request_json_tls_async_context_denied)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(sizeof(callback_pair), heap.control.denied_size);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

// AP-18
FT_TEST(test_api_request_string_http2_async_invalid_clears_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bool used = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_string_http2_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100, &used));
    FT_ASSERT(!used);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// AP-19
FT_TEST(test_api_request_json_http2_async_invalid_clears_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bool used = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_json_http2_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100, &used));
    FT_ASSERT(!used);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-20
FT_TEST(test_api_request_string_tls_http2_async_invalid_clears_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bool used = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_http2_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100, &used));
    FT_ASSERT(!used);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-21
FT_TEST(test_api_request_json_tls_http2_async_invalid_clears_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bool used = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_http2_async("127.0.0.1", 443, ft_nullptr, "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100, &used));
    FT_ASSERT(!used);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

// AP-22
FT_TEST(test_api_request_string_http2_async_optional_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_string_http2_async("127.0.0.1", 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100, ft_nullptr));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}

// AP-23
FT_TEST(test_api_request_json_http2_async_optional_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_json_http2_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100, ft_nullptr));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-24
FT_TEST(test_api_request_string_tls_http2_async_optional_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_string_tls_http2_async("127.0.0.1", 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100, ft_nullptr));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-25
FT_TEST(test_api_request_json_tls_http2_async_optional_flag)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_json_tls_http2_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100, ft_nullptr));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}
#endif

// AP-27
FT_TEST(test_api_request_json_async_transport_refused)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_json_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-28
FT_TEST(test_api_request_json_tls_async_transport_refused)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_json_tls_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

// AP-29
FT_TEST(test_api_request_string_async_transport_refused)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_string_async("127.0.0.1", 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-30
FT_TEST(test_api_request_string_tls_async_transport_refused)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, api_request_string_tls_async("127.0.0.1", 443, "GET", "/",
        async_result<char>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
#endif

// AP-31
FT_TEST(test_api_request_json_async_malformed_response)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.malformed = FT_TRUE;
    FT_ASSERT_EQ(FT_TRUE, api_request_json_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}

// AP-32
FT_TEST(test_api_request_json_async_null_response)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_json_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-33
FT_TEST(test_api_request_json_tls_async_null_response)
{
    async_observer probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_TRUE, api_request_json_tls_async("127.0.0.1", 443, "GET", "/",
        async_result<json_group>, &probe, ft_nullptr, ft_nullptr, 100));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.callbacks);
    FT_ASSERT_EQ(0, probe.worker.creates);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(probe.empty);
    FT_ASSERT_EQ(555, probe.status);
    return (1);
}
#endif

// AP-34U
FT_TEST(test_api_promise_before_transport_uninitialised)
{
    async_observer probe;
    api_promise owner;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}

// AP-34D
FT_TEST(test_api_promise_before_transport_destroyed)
{
    async_observer probe;
    api_promise owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}

// AP-35U
FT_TEST(test_api_string_promise_before_transport_uninitialised)
{
    async_observer probe;
    api_string_promise owner;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_string_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}

// AP-35D
FT_TEST(test_api_string_promise_before_transport_destroyed)
{
    async_observer probe;
    api_string_promise owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_string_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// AP-36U
FT_TEST(test_api_tls_promise_before_transport_uninitialised)
{
    async_observer probe;
    api_tls_promise owner;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-36D
FT_TEST(test_api_tls_promise_before_transport_destroyed)
{
    async_observer probe;
    api_tls_promise owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_tls_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-37U
FT_TEST(test_api_tls_string_promise_before_transport_uninitialised)
{
    async_observer probe;
    api_tls_string_promise owner;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_string_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}
#endif

#if NETWORKING_HAS_OPENSSL

// AP-37D
FT_TEST(test_api_tls_string_promise_before_transport_destroyed)
{
    async_observer probe;
    api_tls_string_promise owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED, "api_tls_string_promise::request", "ft_promise",
        [&]() { (void)owner.request("127.0.0.1", 443, "GET", "/"); },
        [&]() { return (probe.calls == 0 && probe.worker.creates == 0); }));
    return (1);
}
#endif

// AP-26
FT_TEST(test_api_async_failure_launch)
{
    async_observer probe(FT_TRUE);
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(!api_request_string_async("127.0.0.1", 80, "GET", "/",
        async_result<char>, &probe, ft_nullptr, "X-ID: a", 100));
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, probe.worker.creates);
    FT_ASSERT_EQ(1, probe.worker.payloads_freed);
    FT_ASSERT_EQ(1, probe.worker.capsules_freed);
    return (1);
}

// AP-38
FT_TEST(test_api_async_failure_payload)
{
    async_observer probe(FT_TRUE);
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2));
    FT_ASSERT(!api_request_string_async("127.0.0.1", 80, "GET", "/",
        async_result<char>, &probe, ft_nullptr, "X-ID: a", 100));
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(ft_thread::start_payload), heap.control.denied_size);
    FT_ASSERT_EQ(0, probe.worker.creates);
    return (1);
}

// AP-39
FT_TEST(test_api_async_failure_shared_control)
{
    async_observer probe(FT_TRUE);
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.worker.fail_control = FT_TRUE;
    FT_ASSERT(!api_request_string_async("127.0.0.1", 80, "GET", "/",
        async_result<char>, &probe, ft_nullptr, "X-ID: a", 100));
    FT_ASSERT_EQ(0U, probe.callbacks);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, probe.worker.controls);
    FT_ASSERT_EQ(1, probe.worker.payloads_freed);
    FT_ASSERT_EQ(0, probe.worker.creates);
    return (1);
}
