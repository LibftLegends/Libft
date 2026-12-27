#include "../test_internal.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Observability/observability_task_scheduler_bridge.hpp"
#include <atomic>
#include <thread>
#include <future>
#include <chrono>

namespace
{
struct bridge_scope
{
    static inline bridge_scope *active = ft_nullptr;
    int32_t calls = 0;
    int32_t replacements = 0;
    int32_t shutdown_result = FT_ERR_IO;
    ft_otel_span_metrics span{};
    std::promise<void> entered;
    std::promise<void> second;
    std::promise<void> release;
    std::atomic<int32_t> concurrent{0};

    bridge_scope()
    {
        active = this;
    }

    ~bridge_scope()
    {
        observability_task_scheduler_bridge_shutdown();
        active = ft_nullptr;
    }

    static void first(const ft_otel_span_metrics &span)
    {
        ++active->calls;
        active->span = span;
    }

    static void alternate(const ft_otel_span_metrics &span)
    {
        ++active->replacements;
        active->span = span;
    }

    static void stop(const ft_otel_span_metrics &span)
    {
        first(span);
        active->shutdown_result = observability_task_scheduler_bridge_shutdown();
    }

    static void overlap(const ft_otel_span_metrics &)
    {
        if (++active->concurrent == 1)
        {
            active->entered.set_value();
            active->release.get_future().wait();
        }
        else
            active->second.set_value();
    }
};

void emit_phase(e_ft_task_trace_phase phase, int64_t timestamp, uint64_t id = 132, ft_bool timer = FT_FALSE)
{
    ft_task_trace_event event{};
    event.phase = phase;
    event.trace_id = id;
    event.label = g_ft_task_trace_label_async;
    event.timestamp.milliseconds = timestamp;
    event.timer_thread = timer;
    task_scheduler_trace_emit(event);
}
}

// OBS-BR-I01
FT_TEST(test_observability_bridge_replace_exporter)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::alternate));
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(0, scope.calls);
    FT_ASSERT_EQ(1, scope.replacements);
    return (1);
}

// OBS-BR-I02
FT_TEST(test_observability_bridge_self_shutdown)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::stop));
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scope.shutdown_result);
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 40, 133);
    FT_ASSERT_EQ(1, scope.calls);
    return (1);
}

// OBS-BR-I03
FT_TEST(test_observability_bridge_inactive_shutdown)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_shutdown());
    FT_ASSERT_EQ(FT_FALSE, task_scheduler_trace_has_sinks());
    return (1);
}

// OBS-BR-I04
FT_TEST(test_observability_bridge_restart)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::alternate));
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(0, scope.calls);
    FT_ASSERT_EQ(1, scope.replacements);
    return (1);
}

// OBS-BR-I05
FT_TEST(test_observability_bridge_pending_replacement)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    emit_phase(FT_TASK_TRACE_PHASE_SUBMITTED, 10);
    emit_phase(FT_TASK_TRACE_PHASE_STARTED, 17);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::alternate));
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(0, scope.calls);
    FT_ASSERT_EQ(1, scope.replacements);
    FT_ASSERT_EQ(7, scope.span.queue_duration_ms);
    FT_ASSERT_EQ(14, scope.span.execution_duration_ms);
    FT_ASSERT_EQ(21, scope.span.total_duration_ms);
    return (1);
}

// OBS-BR-I06
FT_TEST(test_observability_bridge_discard_pending)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    emit_phase(FT_TASK_TRACE_PHASE_SUBMITTED, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::alternate));
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(0, scope.calls);
    FT_ASSERT_EQ(1, scope.replacements);
    FT_ASSERT_EQ(0, scope.span.queue_duration_ms);
    FT_ASSERT_EQ(0, scope.span.execution_duration_ms);
    FT_ASSERT_EQ(0, scope.span.total_duration_ms);
    return (1);
}

// OBS-BR-I07
FT_TEST(test_observability_bridge_overlap)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::overlap));
    auto entry = scope.entered.get_future();
    auto next = scope.second.get_future();
    std::thread first([]() { emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31); });
    const ft_bool started = entry.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    std::thread second([]() { emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 42, 133); });
    const ft_bool overlapping = next.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    scope.release.set_value();
    first.join();
    second.join();
    FT_ASSERT_EQ(FT_TRUE, started && overlapping);
    FT_ASSERT_EQ(2, scope.concurrent.load());
    return (1);
}

// OBS-BR-O01
FT_TEST(test_observability_bridge_started_only)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    emit_phase(FT_TASK_TRACE_PHASE_STARTED, 17);
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(0, scope.span.queue_duration_ms);
    FT_ASSERT_EQ(14, scope.span.execution_duration_ms);
    FT_ASSERT_EQ(0, scope.span.total_duration_ms);
    return (1);
}

// OBS-BR-O02
FT_TEST(test_observability_bridge_submitted_only)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    emit_phase(FT_TASK_TRACE_PHASE_SUBMITTED, 10);
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(0, scope.span.queue_duration_ms);
    FT_ASSERT_EQ(0, scope.span.execution_duration_ms);
    FT_ASSERT_EQ(21, scope.span.total_duration_ms);
    return (1);
}

// OBS-BR-O03
FT_TEST(test_observability_bridge_retain_timer)
{
    bridge_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_task_scheduler_bridge_initialize(bridge_scope::first));
    emit_phase(FT_TASK_TRACE_PHASE_SUBMITTED, 10, 132, FT_TRUE);
    emit_phase(FT_TASK_TRACE_PHASE_FINISHED, 31);
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(FT_TRUE, scope.span.timer_thread);
    return (1);
}
