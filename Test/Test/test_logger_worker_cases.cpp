#include "test_logger_allocation_fixture.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/Sink/sink.hpp"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <cstdlib>
#include <mutex>
#include <thread>

namespace
{
struct delivery_counts
{
    std::atomic<int32_t> first{};
    std::atomic<int32_t> second{};
    ft_bool fail_first{};
};

int32_t worker_delivery(const char *text, void *data)
{
    auto *counts = static_cast<delivery_counts *>(data);
    if (std::strcmp(text, "first") == 0)
    {
        ++counts->first;
        if (counts->fail_first)
            return (FT_ERR_IO);
    }
    else if (std::strcmp(text, "second") == 0)
        ++counts->second;
    return (FT_ERR_SUCCESS);
}

void queue_log(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    ft_log_enqueue(LOG_LEVEL_INFO, format, arguments);
    va_end(arguments);
}

int32_t submit(const char *text)
{
    ft_string message;
    if (message.initialize(text) != FT_ERR_SUCCESS)
        return (FT_ERR_NO_MEMORY);
    return (logger_enqueue_prepared(LOG_LEVEL_INFO, message, FT_FALSE, FT_FALSE));
}

struct queue_case
{
    delivery_counts earlier;
    delivery_counts later;
    const ft_size_t saved = ft_log_get_async_queue_limit();
    const t_log_level old_level = g_level.load();

    int32_t start()
    {
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        ft_log_set_level(LOG_LEVEL_INFO);
        ft_log_set_async_queue_limit(0U);
        ft_log_reset_async_metrics();
        sink_clear();
        return (ft_log_add_sink(worker_delivery, &earlier) == FT_ERR_SUCCESS);
    }

    void drain()
    {
        ft_log_enable_async(FT_TRUE);
        ft_log_enable_async(FT_FALSE);
    }

    ~queue_case()
    {
        s_log_async_metrics metrics;
        if (ft_log_get_async_metrics(&metrics) == FT_ERR_SUCCESS && metrics.pending_messages)
            drain();
        ft_log_close();
        ft_log_set_async_queue_limit(saved);
        ft_log_reset_async_metrics();
        ft_log_set_level(old_level);
        sink_clear();
    }
};

struct scheduled_probe
{
    s_network_sink sink;
    std::mutex mutex;
    std::condition_variable changed;
    int32_t calls{};
    ft_bool allow_exit{};
    ft_bool stopping{};
    ft_bool returned{};
    ft_bool self_stop{};
    ft_bool timed_out{};

    int32_t start();
    ~scheduled_probe();
};
scheduled_probe *active_probe;

ssize_t observe_health(int32_t, const void *, ft_size_t length, int32_t)
{
    auto &probe = *active_probe;
    std::unique_lock<std::mutex> lock(probe.mutex);
    ++probe.calls;
    if (probe.self_stop && probe.calls == 1)
    {
        lock.unlock();
        ft_log_enable_remote_health(FT_FALSE);
        lock.lock();
    }
    probe.changed.notify_all();
    if (!probe.self_stop && !probe.changed.wait_for(lock, std::chrono::seconds(5),
            [&probe]() { return (probe.allow_exit); }))
        probe.timed_out = FT_TRUE;
    return (static_cast<ssize_t>(length));
}

int32_t scheduled_probe::start()
{
    ft_log_enable_remote_health(FT_FALSE);
    ft_log_close();
    active_probe = this;
    sink.socket_fd = 1001;
    sink.send_function = observe_health;
    if (sink.host.initialize("local-health-test") != FT_ERR_SUCCESS
        || ft_log_add_sink(ft_network_sink, &sink) != FT_ERR_SUCCESS)
        return (0);
    ft_log_set_remote_health_interval(3600U);
    ft_log_enable_remote_health(FT_TRUE);
    std::unique_lock<std::mutex> lock(mutex);
    return (changed.wait_for(lock, std::chrono::seconds(3),
        [this]() { return (calls >= 1); }));
}

scheduled_probe::~scheduled_probe()
{
    {
        std::lock_guard<std::mutex> lock(mutex);
        allow_exit = FT_TRUE;
        changed.notify_all();
    }
    ft_log_enable_remote_health(FT_FALSE);
    ft_log_remove_sink(ft_network_sink, &sink);
    ft_log_set_remote_health_interval(30U);
    active_probe = ft_nullptr;
}
}

// LOG-W01
FT_TEST(test_logger_queue_trim_pending)
{
    queue_case f;
    FT_ASSERT_EQ(1, f.start());
    queue_log("one");
    queue_log("two");
    queue_log("three");
    queue_log("four");
    ft_log_set_async_queue_limit(2U);
    s_log_async_metrics metrics;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_get_async_metrics(&metrics));
    FT_ASSERT_EQ(2U, metrics.pending_messages);
    FT_ASSERT_EQ(2U, metrics.dropped_messages);
    FT_ASSERT_EQ(4U, metrics.peak_pending_messages);
    return (1);
}

// LOG-W02
FT_TEST(test_logger_queue_reset_pending)
{
    queue_case f;
    FT_ASSERT_EQ(1, f.start());
    queue_log("one");
    queue_log("two");
    queue_log("three");
    ft_log_reset_async_metrics();
    s_log_async_metrics metrics;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_get_async_metrics(&metrics));
    FT_ASSERT_EQ(3U, metrics.pending_messages);
    FT_ASSERT_EQ(0U, metrics.dropped_messages);
    FT_ASSERT_EQ(3U, metrics.peak_pending_messages);
    return (1);
}

// LOG-W03
FT_TEST(test_logger_health_external_stop_drains)
{
    scheduled_probe probe;
    FT_ASSERT_EQ(1, probe.start());
    std::thread stop([&probe]()
    {
        {
            std::lock_guard<std::mutex> lock(probe.mutex);
            probe.stopping = FT_TRUE;
            probe.changed.notify_all();
        }
        ft_log_enable_remote_health(FT_FALSE);
        std::lock_guard<std::mutex> lock(probe.mutex);
        probe.returned = FT_TRUE;
        probe.changed.notify_all();
        return ;
    });
    std::unique_lock<std::mutex> lock(probe.mutex);
    const auto started = probe.changed.wait_for(lock, std::chrono::seconds(2),
        [&probe]() { return (probe.stopping); });
    const auto early = probe.changed.wait_for(lock, std::chrono::milliseconds(60),
        [&probe]() { return (probe.returned); });
    probe.allow_exit = FT_TRUE;
    probe.changed.notify_all();
    lock.unlock();
    stop.join();
    FT_ASSERT(started && !early && probe.returned && !probe.timed_out);
    FT_ASSERT_EQ(1, probe.calls);
    ft_log_remove_sink(ft_network_sink, &probe.sink);
    FT_ASSERT_EQ(0, ft_log_probe_remote_health());
    FT_ASSERT_EQ(1, probe.calls);
    return (1);
}

// LOG-W04
FT_TEST(test_logger_health_callback_stop_restart)
{
    scheduled_probe probe;
    probe.self_stop = FT_TRUE;
    FT_ASSERT_EQ(1, probe.start());
    ft_log_enable_remote_health(FT_FALSE);
    FT_ASSERT_EQ(1, probe.calls);
    ft_log_enable_remote_health(FT_TRUE);
    std::unique_lock<std::mutex> lock(probe.mutex);
    const auto seen = probe.changed.wait_for(lock, std::chrono::seconds(3),
        [&probe]() { return (probe.calls >= 2); });
    lock.unlock();
    ft_log_enable_remote_health(FT_FALSE);
    FT_ASSERT(seen);
    FT_ASSERT_EQ(2, probe.calls);
    return (1);
}

// A fresh child has no cached spare node. Keep the global Sink record and
// the queue ownership checks separate on both allocation failures.
int32_t logger_queue_child(int32_t id)
{
    struct message_layout
    {
        ft_string text;
        ft_bool structured;
    };
    queue_case f;
    if (!f.start())
        return (2);
    logger_allocations tracker;
    if (!tracker.begin())
        return (3);
    ft_string text;
    if (text.initialize("first") != FT_ERR_SUCCESS)
        return (4);
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    const ft_bool wrapper = id == 51;
    ft_size_t ordinal = 2U;
    ft_size_t expected_size = 2U * sizeof(void *);
    ft_size_t expected_live = 0U;
    if (wrapper)
    {
        ordinal = 1U;
        expected_size = sizeof(message_layout);
        expected_live = live;
    }
    if (tracker.deny(ordinal) != FT_ERR_SUCCESS)
        return (5);
    const auto status = logger_enqueue_prepared(LOG_LEVEL_INFO, text, FT_FALSE, FT_FALSE);
    const auto denied = tracker.control.denied_size;
    const auto calls = tracker.control.allocation_attempts;
    ft_size_t count = 0;
    sink_record record{};
    if (sink_get_record_count(&count) != FT_ERR_SUCCESS || count != 1U
        || sink_get_record(0U, &record) != FT_ERR_SUCCESS
        || std::strcmp(record.message, "first") != 0)
        std::_Exit(6);
    sink_clear();
    if (status != FT_ERR_NO_MEMORY || denied != expected_size || calls != attempts + ordinal
        || tracker.control.allocation_slots != expected_live)
        std::_Exit(7);
    if (wrapper && std::strcmp(text.c_str(), "first") != 0)
        return (8);
    if (text.destroy() != FT_ERR_SUCCESS || tracker.control.allocation_slots != 0U
        || test_cma_failure_controller_end(tracker.control) != FT_ERR_SUCCESS)
        return (9);
    s_log_async_metrics metrics;
    if (ft_log_get_async_metrics(&metrics) != FT_ERR_SUCCESS || metrics.pending_messages
        || metrics.peak_pending_messages || metrics.dropped_messages)
        return (10);
    if (submit("second") != FT_ERR_SUCCESS)
        return (11);
    f.drain();
    if (f.earlier.first.load() || f.earlier.second.load() != 1)
        return (12);
    return (0);
}

// LOG-W05
FT_TEST(test_logger_queue_wrapper_failure)
{
    FT_ASSERT_EQ(0, run_isolated_case(51, isolated_logger));
    return (1);
}

// LOG-W06
FT_TEST(test_logger_queue_first_node_failure)
{
    FT_ASSERT_EQ(0, run_isolated_case(52, isolated_logger));
    return (1);
}

// LOG-W07
FT_TEST(test_logger_queue_create_retry)
{
    queue_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, submit("first"));
    const auto prior = logger_deny_worker_create;
    logger_deny_worker_create = FT_TRUE;
    ft_log_enable_async(FT_TRUE);
    const ft_bool attempted = !logger_deny_worker_create;
    logger_deny_worker_create = prior;
    FT_ASSERT(attempted && !g_async_running.load());
    FT_ASSERT_EQ(0, f.earlier.first.load());
    s_log_async_metrics metrics;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_get_async_metrics(&metrics));
    FT_ASSERT_EQ(1U, metrics.pending_messages);
    f.drain();
    FT_ASSERT_EQ(1, f.earlier.first.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_get_async_metrics(&metrics));
    FT_ASSERT_EQ(0U, metrics.pending_messages);
    return (1);
}

// LOG-W08
FT_TEST(test_logger_queue_metrics_read_lock_failure)
{
    queue_case f;
    FT_ASSERT_EQ(1, f.start());
    s_log_async_metrics metrics;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, log_async_metrics_prepare_thread_safety(&metrics));
    metrics.pending_messages = 2U;
    metrics.peak_pending_messages = 3U;
    metrics.dropped_messages = 4U;
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = metrics.mutex;
    const auto status = ft_log_get_async_metrics(&metrics);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    const ft_bool untouched = metrics.pending_messages == 2U
        && metrics.peak_pending_messages == 3U && metrics.dropped_messages == 4U;
    const auto retry = ft_log_get_async_metrics(&metrics);
    log_async_metrics_teardown_thread_safety(&metrics);
    FT_ASSERT(consumed && untouched);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(0U, metrics.pending_messages + metrics.peak_pending_messages + metrics.dropped_messages);
    return (1);
}

// LOG-W09
FT_TEST(test_logger_queue_error_stops_one_message)
{
    queue_case f;
    FT_ASSERT_EQ(1, f.start());
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_global();
    f.earlier.fail_first = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_sink(worker_delivery, &f.later));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, submit("first"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, submit("second"));
    f.drain();
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(1, f.earlier.first.load());
    FT_ASSERT_EQ(0, f.later.first.load());
    FT_ASSERT_EQ(1, f.earlier.second.load());
    FT_ASSERT_EQ(1, f.later.second.load());
    return (1);
}
