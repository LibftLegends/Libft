#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Template/move.hpp"
#include <cstring>
#include <cstdio>
#include <unistd.h>

// Isolate the instance implementation and its global registration from
// the runner. Only the boundary after a successful lock is substituted.
class probe_recursive_mutex : public pt_recursive_mutex
{
    public:
        ft_bool fail_destroy = FT_FALSE;
        int32_t destroy()
        {
            const auto result = pt_recursive_mutex::destroy();
            if (result == FT_ERR_SUCCESS && fail_destroy)
                return (FT_ERR_IO);
            return (result);
        }
};

#define ft_logger probe_logger
#define logger_report_sink_error probe_report_error
#define logger_set_global_logging probe_set_global
#define logger_get_global_logging probe_get_global
#define pt_recursive_mutex probe_recursive_mutex
#include "../../Modules/Logger/logger.hpp"
#undef pt_recursive_mutex
#include "../../Modules/Logger/logger_internal.hpp"

namespace
{
struct instance_trace
{
    int32_t callbacks{};
    int32_t records{};
    int32_t adapters{};
    ft_size_t limit = 11U;
    ft_size_t pending = 3U;
    ft_size_t peak = 8U;
    ft_size_t dropped = 2U;
    ft_bool health{};
    uint32_t interval = 13U;
    ft_bool reject_lock{};
    ft_bool reject_close{};
};
thread_local instance_trace trace;

int32_t observe(const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}

int32_t registration_lock(pthread_mutex_t *mutex)
{
    if (trace.reject_lock)
    {
        trace.reject_lock = FT_FALSE;
        return (1);
    }
    return (pthread_mutex_lock(mutex));
}

int32_t begin_close(uint64_t &last)
{
    if (trace.reject_close)
    {
        trace.reject_close = FT_FALSE;
        return (FT_ERR_IO);
    }
    return (logger_begin_runtime_close(last));
}

int32_t count_record(t_log_level level, const char *format, va_list args)
{
    ++trace.records;
    return (ft_log_vwrite(level, format, args));
}

int32_t count_structured(t_log_level level, const char *message,
    const s_log_field *fields, ft_size_t count)
{
    ++trace.records;
    return (logger_emit_structured(level, message, fields, count));
}

int32_t reject_adapter()
{
    ++trace.adapters;
    return (FT_ERR_IO);
}

void change_limit(ft_size_t limit)
{
    trace.limit = limit;
    if (trace.pending > limit)
        trace.pending = limit;
}

void reset_metrics()
{
    trace.peak = trace.pending;
    trace.dropped = 0;
}
}
#define pt_recursive_mutex probe_recursive_mutex
#define pthread_mutex_lock registration_lock
#define logger_begin_runtime_close begin_close
#define ft_log_vwrite count_record
#define logger_emit_structured count_structured
#define ft_log_set_async_queue_limit change_limit
#define ft_log_get_async_queue_limit() (trace.limit)
#define ft_log_reset_async_metrics reset_metrics
#define ft_log_enable_remote_health(value) (trace.health = (value))
#define ft_log_set_remote_health_interval(value) (trace.interval = (value))
#define logger_configure_syslog(identifier) ((void)(identifier), reject_adapter())
#define logger_configure_remote(host, port, use_tcp) ((void)(host), (void)(port), (void)(use_tcp), reject_adapter())
#define logger_configure_file(path, max_size) ((void)(path), (void)(max_size), reject_adapter())
#define logger_probe_remote_health() (reject_adapter())
#include "../../Modules/Diagnostics/Logger/diagnostics_logger.cpp"
#undef pt_recursive_mutex
#undef pthread_mutex_lock
#undef logger_begin_runtime_close
#undef ft_log_vwrite
#undef logger_emit_structured
#undef ft_log_set_async_queue_limit
#undef ft_log_get_async_queue_limit
#undef ft_log_reset_async_metrics
#undef ft_log_enable_remote_health
#undef ft_log_set_remote_health_interval
#undef logger_configure_syslog
#undef logger_configure_remote
#undef logger_configure_file
#undef logger_probe_remote_health
#undef ft_logger
#undef logger_report_sink_error
#undef logger_set_global_logging
#undef logger_get_global_logging

namespace
{
struct instance_fixture
{
    probe_logger owner;
    char path[256]{};
    ft_bool created = FT_FALSE;
    t_log_level old_level = g_level.load();
    ft_bool old_color = g_use_color.load();

    int32_t start()
    {
        trace = {};
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        if (owner.initialize() != FT_ERR_SUCCESS
            || owner.enable_thread_safety() != FT_ERR_SUCCESS)
            return (0);
        owner.set_level(LOG_LEVEL_DEBUG);
        return (owner.add_sink(observe, &trace.callbacks) == FT_ERR_SUCCESS);
    }

    ~instance_fixture()
    {
        (void)owner.destroy();
        ft_log_close();
        if (created)
            (void)std::remove(path);
        logger_context_clear();
        ft_log_set_level(old_level);
        ft_log_set_color(old_color);
    }
};
}

// LOG-IL-01
FT_TEST(test_logger_instance_lock_set_level)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_level(LOG_LEVEL_NONE);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(LOG_LEVEL_DEBUG, g_level.load());
    return (1);
}

// LOG-IL-02
FT_TEST(test_logger_instance_lock_set_file)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_file("logger_probe.log", 512U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, trace.adapters);
    return (1);
}

// LOG-IL-10
FT_TEST(test_logger_instance_lock_set_syslog)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_syslog("probe");
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, trace.adapters);
    return (1);
}

// LOG-IL-11
FT_TEST(test_logger_instance_lock_set_remote_sink)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_remote_sink("127.0.0.1", 9000, FT_TRUE);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, trace.adapters);
    return (1);
}

// LOG-IL-18
FT_TEST(test_logger_instance_lock_probe_remote_health)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.probe_remote_health();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, trace.adapters);
    return (1);
}

// LOG-IL-03
FT_TEST(test_logger_instance_lock_set_rotation)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    ft_size_t size = 123U;
    ft_size_t retention = 4U;
    uint32_t age = 56U;
    const int32_t descriptor = test_create_temp_file_from_template(f.path, sizeof(f.path), ft_nullptr);
    FT_ASSERT(descriptor >= 0);
    f.created = FT_TRUE;
    FT_ASSERT_EQ(0, close(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_configure_file(f.path, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rotation(size, retention, age));
    size = 0;
    retention = 0;
    age = 0;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_rotation(99U, 2U, 10U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_rotation(&size, &retention, &age));
    FT_ASSERT_EQ(123U, size);
    FT_ASSERT_EQ(4U, retention);
    FT_ASSERT_EQ(56U, age);
    return (1);
}

// LOG-IL-04
FT_TEST(test_logger_instance_lock_get_rotation)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    ft_size_t size = 123U;
    ft_size_t retention = 4U;
    uint32_t age = 56U;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_rotation(&size, &retention, &age);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(123U, size);
    FT_ASSERT_EQ(4U, retention);
    FT_ASSERT_EQ(56U, age);
    return (1);
}

// LOG-IL-05
FT_TEST(test_logger_instance_lock_add_sink)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    int32_t other = 0;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.add_sink(observe, &other);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    owner.info("retained");
    FT_ASSERT_EQ(1, trace.callbacks);
    FT_ASSERT_EQ(0, other);
    return (1);
}

// LOG-IL-06
FT_TEST(test_logger_instance_lock_remove_sink)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.remove_sink(observe, &trace.callbacks);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    owner.info("retained");
    FT_ASSERT_EQ(1, trace.callbacks);
    return (1);
}

// LOG-IL-07
FT_TEST(test_logger_instance_lock_set_color)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    owner.set_color(FT_TRUE);
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_color(FT_FALSE);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT(ft_log_get_color());
    return (1);
}

// LOG-IL-08
FT_TEST(test_logger_instance_lock_get_color)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    owner.set_color(FT_TRUE);
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_color();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(ft_log_get_color());
    return (1);
}

// LOG-IL-09
FT_TEST(test_logger_instance_lock_close)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.close();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    owner.info("retained");
    FT_ASSERT_EQ(1, trace.callbacks);
    return (1);
}

// LOG-IL-12
FT_TEST(test_logger_instance_lock_set_async_queue_limit)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_async_queue_limit(1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(11U, trace.limit);
    FT_ASSERT_EQ(3U, trace.pending);
    return (1);
}

// LOG-IL-13
FT_TEST(test_logger_instance_lock_get_async_queue_limit)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_async_queue_limit();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT_EQ(11U, owner.get_async_queue_limit());
    return (1);
}

// LOG-IL-14
FT_TEST(test_logger_instance_lock_get_async_metrics)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_async_metrics metrics;
    metrics.pending_messages = 2U;
    metrics.peak_pending_messages = 17U;
    metrics.dropped_messages = 5U;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_async_metrics(&metrics);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(2U, metrics.pending_messages);
    FT_ASSERT_EQ(17U, metrics.peak_pending_messages);
    FT_ASSERT_EQ(5U, metrics.dropped_messages);
    return (1);
}

// LOG-IL-15
FT_TEST(test_logger_instance_lock_reset_async_metrics)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.reset_async_metrics();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(3U, trace.pending);
    FT_ASSERT_EQ(8U, trace.peak);
    FT_ASSERT_EQ(2U, trace.dropped);
    return (1);
}

// LOG-IL-16
FT_TEST(test_logger_instance_lock_enable_remote_health)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.enable_remote_health(FT_TRUE);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT(!trace.health);
    return (1);
}

// LOG-IL-17
FT_TEST(test_logger_instance_lock_set_remote_health_interval)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_remote_health_interval(4U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(13U, trace.interval);
    return (1);
}

// LOG-IL-19
FT_TEST(test_logger_instance_lock_get_remote_health)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const char host[] = "probe";
    s_log_remote_health entry{host, 9070, FT_TRUE, FT_TRUE, 123, FT_ERR_IO};
    ft_size_t count = 88U;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_remote_health(&entry, 1U, &count);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(88U, count);
    FT_ASSERT(entry.host == host);
    FT_ASSERT_EQ(9070, entry.port);
    FT_ASSERT(entry.use_tcp && entry.reachable);
    FT_ASSERT_EQ(123, entry.last_check);
    FT_ASSERT_EQ(FT_ERR_IO, entry.last_error);
    return (1);
}

// LOG-IL-20
FT_TEST(test_logger_instance_lock_push_context)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    logger_context_clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push_field("old_key", "active"));
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.push_context(&field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    ft_string context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(context));
    FT_ASSERT(std::strstr(context.c_str(), "old_key"));
    FT_ASSERT(!std::strstr(context.c_str(), "new_key"));
    return (1);
}

// LOG-IL-21
FT_TEST(test_logger_instance_lock_pop_context)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    logger_context_clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push_field("old_key", "active"));
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.pop_context(1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    ft_string context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(context));
    FT_ASSERT(std::strstr(context.c_str(), "old_key"));
    FT_ASSERT(!std::strstr(context.c_str(), "new_key"));
    return (1);
}

// LOG-IL-22
FT_TEST(test_logger_instance_lock_debug)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.debug("probe");
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-23
FT_TEST(test_logger_instance_lock_info)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.info("probe");
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-24
FT_TEST(test_logger_instance_lock_warn)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.warn("probe");
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-25
FT_TEST(test_logger_instance_lock_error)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.error("probe");
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-26
FT_TEST(test_logger_instance_lock_structured)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.structured(LOG_LEVEL_INFO, "probe", &field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-27
FT_TEST(test_logger_instance_lock_structured_debug)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.structured_debug("probe", &field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-28
FT_TEST(test_logger_instance_lock_structured_info)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.structured_info("probe", &field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-29
FT_TEST(test_logger_instance_lock_structured_warn)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.structured_warn("probe", &field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-IL-30
FT_TEST(test_logger_instance_lock_structured_error)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    s_log_field field;
    field.key = "new_key";
    field.value = "new_value";
    const auto previous = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.structured_error("probe", &field, 1U);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, trace.records);
    FT_ASSERT_EQ(0, trace.callbacks);
    return (1);
}

// LOG-OR-01
FT_TEST(test_logger_instance_reject_registration)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    owner.set_global();
    auto *mutex = owner._mutex;
    probe_logger destination;
    trace.reject_lock = FT_TRUE;
    const auto result = destination.initialize(static_cast<probe_logger &&>(owner));
    const ft_bool consumed = !trace.reject_lock;
    trace.reject_lock = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination._mutex && !destination._thread_safe_enabled);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == mutex && owner.is_thread_safe());
    FT_ASSERT(g_logger.load() == &owner);
    owner.info("retained");
    FT_ASSERT_EQ(1, trace.callbacks);
    return (1);
}

// LOG-OR-02
FT_TEST(test_logger_instance_teardown_error)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    owner._mutex->fail_destroy = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    return (1);
}

// LOG-OR-03
FT_TEST(test_logger_instance_reject_close)
{
    instance_fixture f;
    FT_ASSERT_EQ(1, f.start());
    auto &owner = f.owner;
    owner.set_global();
    FT_ASSERT(g_logger.load() == &owner);
    trace.reject_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    FT_ASSERT(!trace.reject_close);
    FT_ASSERT(!g_logger.load());
    ft_log_info("runtime retained");
    FT_ASSERT_EQ(1, trace.callbacks);
    ft_log_close();
    return (1);
}
