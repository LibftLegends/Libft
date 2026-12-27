#include "../test_internal.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <thread>
#include <chrono>
#include <future>
#include <atomic>

namespace
{
constexpr auto file_module = FT_OBSERVABILITY_MODULE_FILE;
constexpr auto parser_module = FT_OBSERVABILITY_MODULE_PARSER;
constexpr auto unknown_module = static_cast<ft_observability_module>(0);

struct counter_scope
{
    counter_scope()
    {
        observability_reset_counters(file_module);
        observability_reset_counters(parser_module);
    }

    ~counter_scope()
    {
        observability_reset_counters(file_module);
        observability_reset_counters(parser_module);
    }
};

ft_bool matches_totals(const ft_observability_counters &c, uint64_t successes,
    uint64_t failures, uint64_t read, uint64_t written)
{
    return (c.operations == successes + failures && c.successes == successes
        && c.failures == failures && c.bytes_read == read && c.bytes_written == written);
}

void record_many(ft_bool success, ft_size_t read, ft_size_t written, std::atomic<int32_t> &errors)
{
    int32_t remaining = 1000;
    while (remaining > 0)
    {
        if (observability_record_operation(file_module, success, read, written) != FT_ERR_SUCCESS)
            ++errors;
        --remaining;
    }
}

struct hook_scope
{
    ft_observability_trace_event event{file_module, FT_OBSERVABILITY_TRACE_START,
        "read", "path", FT_ERR_SUCCESS, 1, 2};
    const ft_observability_trace_event *seen = ft_nullptr;
    const char *resource = ft_nullptr;
    std::atomic<int32_t> deliveries{0};
    std::atomic<int32_t> replacements{0};
    std::promise<void> entered;
    std::promise<void> release;
    static inline hook_scope *active = ft_nullptr;

    hook_scope()
    {
        observability_clear_trace_hook();
        active = this;
    }

    ~hook_scope()
    {
        observability_clear_trace_hook();
        active = ft_nullptr;
    }

    static void count(const ft_observability_trace_event &event)
    {
        ++active->deliveries;
        active->seen = &event;
        active->resource = event.resource;
    }

    static void remove_self(const ft_observability_trace_event &event)
    {
        count(event);
        observability_clear_trace_hook();
    }

    static void block(const ft_observability_trace_event &)
    {
        if (++active->deliveries == 1)
        {
            active->entered.set_value();
            active->release.get_future().wait();
        }
    }

    static void replacement(const ft_observability_trace_event &)
    {
        ++active->replacements;
    }
};

int32_t check_in_flight(ft_bool replace)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::block));
    auto entered = scope.entered.get_future();
    int32_t status = FT_ERR_IO;
    std::thread emitter([&]() { status = observability_trace_emit(&scope.event); });
    const ft_bool started = entered.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    std::promise<int32_t> updated;
    auto done = updated.get_future();
    std::thread setter([&]() {
        if (replace)
            updated.set_value(observability_set_trace_hook(hook_scope::replacement));
        else
        {
            observability_clear_trace_hook();
            updated.set_value(FT_ERR_SUCCESS);
        }
    });
    const ft_bool changed = done.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    scope.release.set_value();
    emitter.join();
    setter.join();
    FT_ASSERT_EQ(FT_TRUE, started && changed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, done.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    FT_ASSERT_EQ(replace, scope.replacements.load());
    return (1);
}
}

// OBS-01
FT_TEST(test_observability_null_counter_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_get_counters(file_module, ft_nullptr));
    return (1);
}

// OBS-L6
FT_TEST(test_observability_isolated_module_reset)
{
    counter_scope scope;
    ft_observability_counters out{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_record_operation(file_module, FT_TRUE, 3, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_record_operation(parser_module, FT_FALSE, 4, 9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_reset_counters(file_module));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(file_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 0, 0, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(parser_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 0, 1, 4, 9));
    return (1);
}

// OBS-CT-01
FT_TEST(test_observability_unknown_record)
{
    counter_scope scope;
    ft_observability_counters out{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_record_operation(file_module, FT_TRUE, 3, 5));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_record_operation(unknown_module, FT_TRUE, 2, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(file_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 1, 0, 3, 5));
    return (1);
}

// OBS-CT-03
FT_TEST(test_observability_unknown_reset)
{
    counter_scope scope;
    ft_observability_counters out{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_record_operation(file_module, FT_TRUE, 3, 5));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_reset_counters(unknown_module));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(file_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 1, 0, 3, 5));
    return (1);
}

// OBS-CT-02
FT_TEST(test_observability_unknown_query)
{
    ft_observability_counters out{7, 3, 4, 9, 2};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_get_counters(unknown_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 3, 4, 9, 2));
    return (1);
}

// OBS-CT-04
FT_TEST(test_observability_partial_transfer_failure)
{
    counter_scope scope;
    ft_observability_counters out{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_record_operation(file_module, FT_FALSE, 3, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(file_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 0, 1, 3, 5));
    return (1);
}

// OBS-CT-05
FT_TEST(test_observability_concurrent_counter_totals)
{
    counter_scope scope;
    std::atomic<int32_t> errors{0};
    std::thread reader(record_many, FT_TRUE, 2, 3, std::ref(errors));
    std::thread writer(record_many, FT_FALSE, 7, 11, std::ref(errors));
    reader.join();
    writer.join();
    FT_ASSERT_EQ(0, errors.load());
    ft_observability_counters out{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_get_counters(file_module, &out));
    FT_ASSERT_EQ(FT_TRUE, matches_totals(out, 1000, 1000, 9000, 14000));
    return (1);
}

// OBS-OC-01
FT_TEST(test_observability_clear_null_context)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    observability_error_context_clear(ft_nullptr);
    FT_ASSERT_EQ(0, scope.deliveries.load());
    return (1);
}

// OBS-OC-02
FT_TEST(test_observability_context_null_resource)
{
    ft_error_context context{};
    const char *resource = ft_nullptr;
    const char *detail = "info";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_error_context_set(&context, "io", "open", resource, FT_ERR_IO, detail, 42));
    FT_ASSERT_EQ(FT_TRUE, context.resource == resource && context.detail == detail);
    return (1);
}

// OBS-OC-03
FT_TEST(test_observability_context_null_detail)
{
    ft_error_context context{};
    const char *resource = "file";
    const char *detail = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_error_context_set(&context, "io", "open", resource, FT_ERR_IO, detail, 42));
    FT_ASSERT_EQ(FT_TRUE, context.resource == resource && context.detail == detail);
    return (1);
}

// OBS-OC-04
FT_TEST(test_observability_context_empty_resource)
{
    ft_error_context context{};
    const char *resource = "";
    const char *detail = "info";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_error_context_set(&context, "io", "open", resource, FT_ERR_IO, detail, 42));
    FT_ASSERT_EQ(FT_TRUE, context.resource == resource && context.detail == detail);
    return (1);
}

// OBS-OC-05
FT_TEST(test_observability_context_empty_detail)
{
    ft_error_context context{};
    const char *resource = "file";
    const char *detail = "";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_error_context_set(&context, "io", "open", resource, FT_ERR_IO, detail, 42));
    FT_ASSERT_EQ(FT_TRUE, context.resource == resource && context.detail == detail);
    return (1);
}

// OBS-OC-06
FT_TEST(test_observability_context_invalid_module)
{
    ft_error_context context{};
    const char *resource = "file";
    const char *detail = "info";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_error_context_set(&context, "io", "open", resource, FT_ERR_IO, detail, 42));
    const ft_error_context prior = context;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_error_context_set(&context, ft_nullptr, "read", "x", FT_ERR_SUCCESS, "y", 7));
    FT_ASSERT_EQ(FT_TRUE, context.module == prior.module && context.operation == prior.operation);
    FT_ASSERT_EQ(FT_ERR_IO, context.error_code);
    FT_ASSERT_EQ(42, context.platform_error);
    FT_ASSERT_EQ(FT_TRUE, context.resource == resource && context.detail == detail);
    return (1);
}

// OBS-OT-01
FT_TEST(test_observability_trace_null_event)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_trace_emit(ft_nullptr));
    FT_ASSERT_EQ(0, scope.deliveries.load());
    return (1);
}

// OBS-OT-02
FT_TEST(test_observability_trace_no_hook)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(0, scope.deliveries.load());
    return (1);
}

// OBS-OT-03
FT_TEST(test_observability_trace_clear_hook)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    observability_clear_trace_hook();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    return (1);
}

// OBS-OT-04
FT_TEST(test_observability_trace_set_null)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(0, scope.deliveries.load());
    return (1);
}

// OBS-OT-05
FT_TEST(test_observability_trace_replace_inflight)
{
    FT_ASSERT_EQ(1, check_in_flight(FT_TRUE));
    return (1);
}

// OBS-OT-06
FT_TEST(test_observability_trace_clear_inflight)
{
    FT_ASSERT_EQ(1, check_in_flight(FT_FALSE));
    return (1);
}

// OBS-OT-07
FT_TEST(test_observability_trace_self_clear)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::remove_self));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    return (1);
}

// OBS-OT-08
FT_TEST(test_observability_trace_null_resource)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    scope.event.resource = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    FT_ASSERT_EQ(FT_TRUE, scope.seen == &scope.event && scope.resource == scope.event.resource);
    return (1);
}

// OBS-OT-09
FT_TEST(test_observability_trace_empty_resource)
{
    hook_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_set_trace_hook(hook_scope::count));
    scope.event.resource = "";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_trace_emit(&scope.event));
    FT_ASSERT_EQ(1, scope.deliveries.load());
    FT_ASSERT_EQ(FT_TRUE, scope.seen == &scope.event && scope.resource == scope.event.resource);
    return (1);
}
