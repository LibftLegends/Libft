#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>
#include "test_isolated_case.hpp"
#include "../../Modules/Threading/thread_test_probe.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <thread>
#include <cstdlib>
#include <cstring>

extern thread_local ft_size_t cma_test_request_ordinal;
extern thread_local ft_size_t cma_test_denied_bytes;

namespace
{
ft_task_scheduler *target;
const char *site;
std::atomic<bool> hit{};
std::atomic<int32_t> executions{};
std::atomic<bool> inline_call{};
std::atomic<bool> injected{};
ft_size_t ordinal = 1U;
thread_local bool timer_caller;

bool select_fault(const void *owner, const char *name)
{
    if (owner != target || !site || std::strcmp(site, name) || hit.exchange(true))
        return (false);
    auto &task = *target;
    if (!std::strcmp(name, "submit_metric") || !std::strcmp(name, "timer_metric")
        || !std::strcmp(name, "worker_decrement"))
        pt_mutex_fail_lock_for_test = &task._queue_metrics_mutex;
    else if (!std::strcmp(name, "worker_idle") || !std::strcmp(name, "worker_active"))
        pt_mutex_fail_lock_for_test = &task._worker_metrics_mutex;
    else if (!std::strcmp(name, "timer_lock"))
    {
        while (!injected.load())
            std::this_thread::yield();
        pt_mutex_fail_lock_for_test = &task._scheduled_mutex;
    }
    else if (!std::strncmp(name, "init_", 5U))
        pt_mutex_fail_native_allocation_for_test = true;
    else if (!std::strcmp(name, "reinsert"))
    {
        while (!executions.load())
            std::this_thread::yield();
        injected.store(true);
        return (true);
    }
    else if (!std::strcmp(name, "pop") || !std::strcmp(name, "deadline")
        || !std::strcmp(name, "timed_wait") || !std::strcmp(name, "empty_wait"))
    {
        injected.store(std::strcmp(name, "pop") || task._scheduled.size() == 1U);
        return (true);
    }
    else
    {
        timer_caller = !std::strcmp(name, "timer_clone");
        cma_test_denied_bytes = 0U;
        cma_test_request_ordinal = ordinal;
    }
    return (false);
}

void arm(ft_task_scheduler &task, const char *stage)
{
    target = &task;
    site = stage;
    thread_probe::scheduler_site.store(select_fault);
}

int32_t count_call()
{
    if (timer_caller && cma_test_denied_bytes)
        inline_call.store(true);
    ++executions;
    return (61);
}
}
