#include "../test_internal.hpp"
#include "../../Modules/API/api_request_metrics.hpp"
#include "../../Modules/Observability/observability_networking_metrics.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/JSon/json.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static ft_networking_observability_sample g_api_request_metrics_sample;
static int32_t g_api_request_metrics_export_count = 0;
static char g_api_request_metrics_target[64];

static void api_request_metrics_reset_sample(void)
{
    g_api_request_metrics_sample.labels.component = ft_nullptr;
    g_api_request_metrics_sample.labels.operation = ft_nullptr;
    g_api_request_metrics_sample.labels.target = ft_nullptr;
    g_api_request_metrics_sample.labels.resource = ft_nullptr;
    g_api_request_metrics_sample.duration_ms = 0;
    g_api_request_metrics_sample.request_bytes = 0;
    g_api_request_metrics_sample.response_bytes = 0;
    g_api_request_metrics_sample.status_code = 0;
    g_api_request_metrics_sample.error_code = 0;
    g_api_request_metrics_sample.error_tag = ft_nullptr;
    g_api_request_metrics_sample.success = FT_FALSE;
    g_api_request_metrics_export_count = 0;
    return ;
}

static void api_request_metrics_capture_export(
    const ft_networking_observability_sample &sample)
{
    g_api_request_metrics_sample = sample;
    ft_strlcpy(g_api_request_metrics_target, sample.labels.target,
        sizeof(g_api_request_metrics_target));
    g_api_request_metrics_sample.labels.target = g_api_request_metrics_target;
    g_api_request_metrics_export_count += 1;
    return ;
}

FT_TEST(test_api_request_metrics_guard_initialize_builds_endpoint)
{
    api_request_metrics_guard guard;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.com", 443,
        "GET", "/health", 12, ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, guard._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard._endpoint.get_error());
    FT_ASSERT(guard._endpoint == "example.com:443");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
    return (1);
}

FT_TEST(test_api_request_metrics_guard_destructor_records_sample)
{
    char *result_body;
    int32_t status_code;
    int32_t error_code;

    observability_networking_metrics_shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        observability_networking_metrics_initialize(
            api_request_metrics_capture_export));
    api_request_metrics_reset_sample();
    char name[] = "payload";
    char key[] = "value";
    char value[1025] = {};
    ft_memset(value, 'x', sizeof(value) - 1U);
    json_item item{};
    item.key = key;
    item.value = value;
    json_group payload{};
    payload.name = name;
    payload.items = &item;
    char *payload_text = json_write_to_string(&payload);
    FT_ASSERT(payload_text != ft_nullptr);
    const ft_size_t request_bytes = ft_strlen_size_t(payload_text)
        + sizeof("service.localPOST/submitX: y") - 1U;
    cma_free(payload_text);

    result_body = const_cast<char *>("payload");
    status_code = 204;
    error_code = FT_ERR_SUCCESS;
    {
        api_request_metrics_guard source;
        api_request_metrics_guard guard;

        cma_set_alloc_limit(128U);
        const int32_t initialize_error = source.initialize_for_request("service.local", 8080,
            "POST", "/submit", "X: y", &payload, &result_body, &status_code, &error_code);
        cma_set_alloc_limit(0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
        const char *const endpoint_storage = source._endpoint.c_str();
        cma_set_alloc_limit(1U);
        const int32_t move_error = guard.move(source);
        cma_set_alloc_limit(0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, move_error);
        FT_ASSERT(guard._endpoint.c_str() == endpoint_storage);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("unused", 0,
            "GET", "/", 0, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard._endpoint.get_error());
    }

    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    FT_ASSERT(g_api_request_metrics_sample.labels.target != ft_nullptr);
    FT_ASSERT(ft_strcmp(g_api_request_metrics_sample.labels.target,
        "service.local:8080") == 0);
    FT_ASSERT_EQ(request_bytes, g_api_request_metrics_sample.request_bytes);
    FT_ASSERT_EQ(static_cast<ft_size_t>(7),
        g_api_request_metrics_sample.response_bytes);
    FT_ASSERT_EQ(204, g_api_request_metrics_sample.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_api_request_metrics_sample.error_code);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        observability_networking_metrics_disable_thread_safety());
    return (1);
}

FT_TEST(test_api_request_metrics_disabled_path_skips_allocations)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    (void)observability_networking_metrics_shutdown();
    char name[] = "payload";
    json_group payload{};
    payload.name = name;
    api_request_metrics_reset_sample();
    {
        api_request_metrics_guard guard;
        ft_size_t before = 0;
        ft_size_t after = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize_for_request("example.com", 65535U,
            "POST", "/submit", "X: y", &payload, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, ft_nullptr));
        FT_ASSERT_EQ(before, after);
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, guard._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS,
            observability_networking_metrics_initialize(api_request_metrics_capture_export));
    }
    const int32_t count = g_api_request_metrics_export_count;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_shutdown());
    FT_ASSERT_EQ(0, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    return (1);
}

#include "test_parser_argument_fixture.hpp"
extern thread_local ft_bool *api_metrics_before_measure;

namespace
{
struct metrics_recording
{
    char bytes[4] = "abc";
    char *result = bytes;
    int32_t status = 207;
    int32_t error = FT_ERR_SUCCESS;

    int32_t start()
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_shutdown());
        api_request_metrics_reset_sample();
        FT_ASSERT_EQ(FT_ERR_SUCCESS,
            observability_networking_metrics_initialize(api_request_metrics_capture_export));
        return (1);
    }

    ~metrics_recording()
    {
        (void)observability_networking_metrics_shutdown();
        (void)observability_networking_metrics_disable_thread_safety();
    }
};
}

// API-RS10
FT_TEST(test_api_request_metrics_inactive_preserves_destroyed_state)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_shutdown());
    api_request_metrics_guard guard;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize_for_request("local", 80, "GET", "/", ft_nullptr, ft_nullptr,
        ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
    FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    return (1);
}

// API-RS11
FT_TEST(test_api_request_metrics_null_host_uses_documented_fallback)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(ft_nullptr, 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "(null):443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS12
FT_TEST(test_api_request_metrics_zero_port_omits_port_suffix)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 0, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS13
FT_TEST(test_api_request_metrics_null_method_uses_unknown_label)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, ft_nullptr, "/update", 19,
            &capture.result, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "UNKNOWN"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS14
FT_TEST(test_api_request_metrics_null_resource_uses_root_label)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", ft_nullptr, 19,
            &capture.result, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS15
FT_TEST(test_api_request_metrics_null_result_body_records_zero_bytes)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            ft_nullptr, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(0U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS16
FT_TEST(test_api_request_metrics_null_status_records_minus_one)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, ft_nullptr, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(-1, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS17
FT_TEST(test_api_request_metrics_null_error_records_success)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, ft_nullptr));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS32
FT_TEST(test_api_request_metrics_records_non_success_error_sample)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        capture.error = FT_ERR_IO;
        capture.status = 409;
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(409, record.status_code);
    FT_ASSERT_EQ(FT_ERR_IO, record.error_code);
    FT_ASSERT_EQ(FT_FALSE, record.success);
    return (1);
}

// API-RS18
FT_TEST(test_api_request_metrics_endpoint_allocation_failure_cleans_and_retries)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_request_metrics_guard guard;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const int32_t result = guard.initialize("x", 65535, "GET", "/", 0,
        ft_nullptr, ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
    FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT(guard._endpoint == "previous:80");
    return (1);
}

// API-RS19
FT_TEST(test_api_request_metrics_port_append_failure_cleans_endpoint)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_request_metrics_guard guard;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    const int32_t result = guard.initialize("x", 65535, "GET", "/", 0,
        ft_nullptr, ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
    FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    FT_ASSERT_EQ(1U, heap.control.reallocation_attempts);
    return (1);
}

// API-RS20
FT_TEST(test_api_request_metrics_copy_from_uninitialized_source_aborts)
{
    api_request_metrics_guard guard;
    api_request_metrics_guard source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_request_metrics_guard::initialize(copy)",
        [&]() { (void)guard.initialize(source); }, "source is uninitialised"));
    return (1);
}

// API-RS23
FT_TEST(test_api_request_metrics_move_from_uninitialized_source_aborts)
{
    api_request_metrics_guard guard;
    api_request_metrics_guard source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_request_metrics_guard::initialize(move)",
        [&]() { (void)guard.initialize(ft_move(source)); }, "source is uninitialised"));
    return (1);
}

// API-RS21
FT_TEST(test_api_request_metrics_copy_from_destroyed_source_propagates_destroyed)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        api_request_metrics_guard source;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    }
    FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    return (1);
}

// API-RS24
FT_TEST(test_api_request_metrics_move_from_destroyed_source_propagates_destroyed)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        api_request_metrics_guard source;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(ft_move(source)));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    }
    FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    return (1);
}

// API-RS22
FT_TEST(test_api_request_metrics_copy_replaces_initialized_destination)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        api_request_metrics_guard source;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        const char *bytes = source._endpoint.c_str();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(source));
        FT_ASSERT(guard._endpoint == "example.test:443");
        FT_ASSERT(guard._result_body == &capture.result && guard._status_pointer == &capture.status);
        FT_ASSERT(guard._error_pointer == &capture.error);
        FT_ASSERT(source._endpoint.c_str() == bytes && source._endpoint == guard._endpoint);
        FT_ASSERT(guard._endpoint.c_str() != bytes);
        FT_ASSERT(source._result_body == &capture.result);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS25
FT_TEST(test_api_request_metrics_move_replaces_initialized_destination)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        api_request_metrics_guard source;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        const char *bytes = source._endpoint.c_str();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(ft_move(source)));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT(guard._endpoint == "example.test:443");
        FT_ASSERT(guard._result_body == &capture.result && guard._status_pointer == &capture.status);
        FT_ASSERT(guard._error_pointer == &capture.error);
        FT_ASSERT(guard._endpoint.c_str() == bytes);
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS26
FT_TEST(test_api_request_metrics_copy_self_is_noop)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        const char *bytes = guard._endpoint.c_str();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(guard));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, guard._initialised_state);
        FT_ASSERT(guard._endpoint.c_str() == bytes);
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS27
FT_TEST(test_api_request_metrics_move_self_is_noop)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
        const char *bytes = guard._endpoint.c_str();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(ft_move(guard)));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, guard._initialised_state);
        FT_ASSERT(guard._endpoint.c_str() == bytes);
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS28
FT_TEST(test_api_request_metrics_destroy_uninitialized_is_successful_noop)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, guard._initialised_state);
    }
    FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    return (1);
}

// API-RS29
FT_TEST(test_api_request_metrics_destroy_destroyed_is_successful_noop)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    }
    FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    return (1);
}

// API-RS30
FT_TEST(test_api_request_metrics_destroy_initialized_clears_endpoint_and_disables_guard)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
    }
    FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    return (1);
}

// API-RS31
FT_TEST(test_api_request_metrics_initialize_after_destroy_starts_fresh_sample)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("example.test", 443, "PUT", "/update", 19,
            &capture.result, &capture.status, &capture.error));
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}

// API-RS33
FT_TEST(test_api_metrics_duplicate_direct)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    api_request_metrics_guard guard;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED,
        "api_request_metrics_guard::initialize", [&]()
        {
            (void)guard.initialize("next", 80, "POST", "/x", 10, ft_nullptr, ft_nullptr, ft_nullptr);
        }, "called while object is already initialised"));
    return (1);
}

// API-RS34
FT_TEST(test_api_metrics_duplicate_before_measurement)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    api_request_metrics_guard guard;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize("previous", 80, "GET", "/old", 2, ft_nullptr, ft_nullptr, ft_nullptr));
    json_group payload{};
    char name[] = "probe";
    payload.name = name;
    static thread_local ft_bool measured;
    measured = FT_FALSE;
    const auto previous = api_metrics_before_measure;
    api_metrics_before_measure = &measured;
    const int32_t guarded = argument_guard(FT_CLASS_STATE_INITIALISED,
        "api_request_metrics_guard::initialize", "api_request_metrics_guard::initialize_for_request",
        [&]() { (void)guard.initialize_for_request("next", 80, "POST", "/x",
            "X-ID: a", &payload, ft_nullptr, ft_nullptr, ft_nullptr); },
        [&]() { return (!measured); });
    api_metrics_before_measure = previous;
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// API-RS35
FT_TEST(test_api_metrics_copy_failure_preserves_source)
{
    metrics_recording capture;
    FT_ASSERT_EQ(1, capture.start());
    {
        api_request_metrics_guard source;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("longer-endpoint.example.test", 443,
            "PUT", "/update", 19, &capture.result, &capture.status, &capture.error));
        parser_heap heap;
        FT_ASSERT(heap.begin());
        api_request_metrics_guard guard;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, guard.initialize(source));
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, guard._initialised_state);
        FT_ASSERT(!guard._enabled && !guard._endpoint.is_initialised());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
        FT_ASSERT(source._endpoint == "longer-endpoint.example.test:443");
        FT_ASSERT_EQ(0, g_api_request_metrics_export_count);
    }
    FT_ASSERT_EQ(1, g_api_request_metrics_export_count);
    const auto &record = g_api_request_metrics_sample;
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.target, "longer-endpoint.example.test:443"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.operation, "PUT"));
    FT_ASSERT_EQ(0, ft_strcmp(record.labels.resource, "/update"));
    FT_ASSERT_EQ(19U, record.request_bytes);
    FT_ASSERT_EQ(3U, record.response_bytes);
    FT_ASSERT_EQ(207, record.status_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, record.error_code);
    FT_ASSERT_EQ(FT_TRUE, record.success);
    return (1);
}
