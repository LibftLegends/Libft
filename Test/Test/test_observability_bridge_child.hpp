#pragma once
#include "../../Modules/Observability/observability_task_scheduler_bridge.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_cma_failure_injection.hpp"

namespace bridge_child
{
static int32_t calls;
static int32_t other_calls;
static ft_otel_span_metrics latest;
static int32_t hits[8];

static void capture(const ft_otel_span_metrics &span)
{
    ++calls;
    latest = span;
}

static void alternate(const ft_otel_span_metrics &)
{
    ++other_calls;
}

static void emit(e_ft_task_trace_phase phase, uint64_t id, int64_t timestamp)
{
    ft_task_trace_event event{};
    event.phase = phase;
    event.trace_id = id;
    event.timestamp.milliseconds = timestamp;
    event.label = g_ft_task_trace_label_async;
    task_scheduler_trace_emit(event);
}

static int32_t first_use(int32_t id)
{
    test_cma_failure_controller control{};
    if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
        return (10);
    if (id == 1)
        pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    else if (id == 5)
        pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    else if (test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, id)
        != FT_ERR_SUCCESS)
        return (11);
    const int32_t status = observability_task_scheduler_bridge_initialize(capture);
    const ft_size_t sizes[] = {0, 0, 10 * observability_bridge_entry_size_for_tests(),
        10 * sizeof(ft_bool), sizeof(pt_recursive_mutex), 0};
    const ft_size_t attempts[] = {0, 0, 2, 3, 4, 4};
    const ft_bool exact = control.allocation_attempts == attempts[id]
        && control.denied_size == sizes[id] && !pt_mutex_fail_native_allocation_for_test
        && !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_mutex *mutex = observability_bridge_mutex_for_tests();
    const ft_bool clean = !mutex->_native_mutex && !control.allocation_slots;
    const ft_bool published = observability_bridge_published_for_tests() || task_scheduler_trace_has_sinks();
    if (mutex->_native_mutex)
        (void)mutex->destroy();
    test_cma_failure_controller_end(control);
    if (status != FT_ERR_NO_MEMORY || published)
        return (12);
    if (!exact)
        return (13);
    if (!clean)
        return (14);
    return (0);
}

template<int32_t Index>
static void inert(const ft_task_trace_event &)
{
    ++hits[Index];
}

static int32_t registration_growth()
{
    if (observability_task_scheduler_bridge_shutdown() != FT_ERR_SUCCESS)
        return (20);
    const task_scheduler_trace_sink sinks[] = {inert<0>, inert<1>, inert<2>, inert<3>,
        inert<4>, inert<5>, inert<6>, inert<7>};
    int32_t index = 0;
    while (index < 8)
    {
        if (task_scheduler_register_trace_sink(sinks[index++]) != FT_ERR_SUCCESS)
            return (21);
    }
    test_cma_failure_controller control{};
    if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE) != FT_ERR_SUCCESS)
        return (22);
    const int32_t status = observability_task_scheduler_bridge_initialize(capture);
    const ft_bool exact = control.denied_size == 16 * sizeof(task_scheduler_trace_sink)
        && control.allocation_attempts == 1 && control.allocation_slots == 0;
    test_cma_failure_controller_end(control);
    if (status != FT_ERR_INVALID_OPERATION || !exact || observability_bridge_published_for_tests())
        return (23);
    emit(FT_TASK_TRACE_PHASE_FINISHED, 1, 21);
    index = 0;
    while (index < 8)
    {
        if (hits[index++] != 1)
            return (24);
    }
    if (calls || observability_task_scheduler_bridge_initialize(capture) != FT_ERR_SUCCESS)
        return (25);
    emit(FT_TASK_TRACE_PHASE_FINISHED, 2, 22);
    if (calls != 1 || latest.span_id != 2)
        return (26);
    index = 0;
    while (index < 8)
    {
        if (hits[index] != 2 || task_scheduler_unregister_trace_sink(sinks[index++]) != FT_ERR_SUCCESS)
            return (27);
    }
    return (0);
}

static int32_t lock_failure(int32_t id)
{
    pt_mutex_fail_lock_for_test = observability_bridge_mutex_for_tests();
    int32_t status;
    if (id == 7)
        status = observability_task_scheduler_bridge_initialize(alternate);
    else
        status = observability_task_scheduler_bridge_shutdown();
    pt_mutex_fail_lock_for_test = ft_nullptr;
    if (status != FT_ERR_SYS_MUTEX_LOCK_FAILED || !task_scheduler_trace_has_sinks())
        return (30);
    emit(FT_TASK_TRACE_PHASE_FINISHED, 7, 42);
    if (calls != 1 || other_calls || latest.span_id != 7)
        return (31);
    return (0);
}

static int32_t map_growth(int32_t id)
{
    uint64_t trace = 1;
    while (trace <= 5)
        emit(FT_TASK_TRACE_PHASE_SUBMITTED, trace++, 100);
    emit(FT_TASK_TRACE_PHASE_STARTED, 1, 107);
    test_cma_failure_controller control{};
    if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, id - 8)
            != FT_ERR_SUCCESS)
        return (40);
    emit(FT_TASK_TRACE_PHASE_SUBMITTED, 6, 117);
    ft_size_t expected = 20 * observability_bridge_entry_size_for_tests();
    if (id == 10)
        expected = 20 * sizeof(ft_bool);
    const ft_bool exact = control.denied_size == expected && !control.allocation_slots
        && control.allocation_attempts == static_cast<ft_size_t>(id - 8);
    test_cma_failure_controller_end(control);
    if (!exact)
        return (41);
    emit(FT_TASK_TRACE_PHASE_FINISHED, 1, 130);
    if (calls != 1 || latest.span_id != 1 || latest.submit_timestamp.milliseconds != 100
        || latest.start_timestamp.milliseconds != 107 || latest.finish_timestamp.milliseconds != 130
        || latest.queue_duration_ms != 7 || latest.execution_duration_ms != 23
        || latest.total_duration_ms != 30)
        return (42);
    return (0);
}

static int32_t run(int32_t id)
{
    if (id < 1 || id > 10)
        return (1);
    if (id <= 5)
        return (first_use(id));
    if (observability_task_scheduler_bridge_initialize(capture) != FT_ERR_SUCCESS)
        return (2);
    int32_t result;
    if (id == 6)
        result = registration_growth();
    else if (id <= 8)
        result = lock_failure(id);
    else
        result = map_growth(id);
    if (observability_task_scheduler_bridge_shutdown() != FT_ERR_SUCCESS && result == 0)
        return (3);
    return (result);
}
}
