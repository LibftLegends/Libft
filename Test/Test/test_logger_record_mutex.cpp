#include "test_logger_allocation_fixture.hpp"

namespace
{
template <typename Record, int32_t (*Prepare)(Record *), void (*Teardown)(Record *),
    auto Lock, auto Unlock>
struct record_probe
{
    logger_allocations tracker;
    Record record{};

    ~record_probe()
    {
        if (record.mutex)
        {
            if (record.mutex->is_owned_by_thread(pt_thread_self()))
                Unlock(&record, FT_TRUE);
            Teardown(&record);
        }
    }

    int32_t null_prepare(int32_t expected)
    {
        FT_ASSERT_EQ(1, tracker.begin());
        const auto attempts = tracker.control.allocation_attempts;
        FT_ASSERT_EQ(expected, Prepare(ft_nullptr));
        FT_ASSERT_EQ(attempts, tracker.control.allocation_attempts);
        return (1);
    }

    int32_t wrapper_failure(int32_t expected)
    {
        FT_ASSERT_EQ(1, tracker.begin());
        const auto live = tracker.control.allocation_slots;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
        FT_ASSERT_EQ(expected, Prepare(&record));
        FT_ASSERT_EQ(sizeof(pt_mutex), tracker.control.denied_size);
        FT_ASSERT(!record.thread_safe_enabled && !record.mutex);
        FT_ASSERT_EQ(live, tracker.control.allocation_slots);
        return (1);
    }

    int32_t native_failure(int32_t expected)
    {
        FT_ASSERT_EQ(1, tracker.begin());
        const auto live = tracker.control.allocation_slots;
        const auto attempts = tracker.control.allocation_attempts;
        const auto prior = pt_mutex_fail_native_allocation_for_test;
        pt_mutex_fail_native_allocation_for_test = FT_TRUE;
        const auto result = Prepare(&record);
        const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
        pt_mutex_fail_native_allocation_for_test = prior;
        FT_ASSERT(consumed);
        FT_ASSERT(tracker.control.allocation_attempts > attempts);
        FT_ASSERT_EQ(expected, result);
        FT_ASSERT_EQ(live, tracker.control.allocation_slots);
        FT_ASSERT(!record.thread_safe_enabled && !record.mutex);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Prepare(&record));
        FT_ASSERT(record.thread_safe_enabled && record.mutex);
        return (1);
    }

    int32_t null_lock(int32_t expected)
    {
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(expected, Lock(ft_nullptr, &acquired));
        FT_ASSERT(!acquired);
        return (1);
    }

    int32_t disabled_lock()
    {
        ft_bool acquired = FT_TRUE;
        FT_ASSERT(!record.mutex && !record.thread_safe_enabled);
        const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto result = Lock(&record, &acquired);
        pt_mutex_lock_override_error_code.store(prior);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
        FT_ASSERT(!acquired && !record.mutex);
        return (1);
    }

    int32_t lock_failure(int32_t expected)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Prepare(&record));
        FT_ASSERT(record.mutex);
        ft_bool acquired = FT_TRUE;
        const auto prior = pt_mutex_fail_lock_for_test;
        pt_mutex_fail_lock_for_test = record.mutex;
        const auto result = Lock(&record, &acquired);
        const ft_bool consumed = !pt_mutex_fail_lock_for_test;
        pt_mutex_fail_lock_for_test = prior;
        FT_ASSERT(consumed);
        FT_ASSERT_EQ(expected, result);
        FT_ASSERT(!acquired);
        FT_ASSERT(!record.mutex->is_owned_by_thread(pt_thread_self()));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Lock(&record, &acquired));
        FT_ASSERT(acquired);
        Unlock(&record, acquired);
        FT_ASSERT(!record.mutex->is_owned_by_thread(pt_thread_self()));
        return (1);
    }

    int32_t false_unlock()
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Prepare(&record));
        ft_bool acquired = FT_FALSE;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Lock(&record, &acquired));
        FT_ASSERT(acquired && record.mutex);
        Unlock(&record, FT_FALSE);
        FT_ASSERT(record.mutex->is_owned_by_thread(pt_thread_self()));
        Unlock(&record, acquired);
        FT_ASSERT(!record.mutex->is_owned_by_thread(pt_thread_self()));
        return (1);
    }

    int32_t release()
    {
        FT_ASSERT_EQ(1, tracker.begin());
        const auto live = tracker.control.allocation_slots;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, Prepare(&record));
        FT_ASSERT(record.thread_safe_enabled && record.mutex);
        FT_ASSERT(record.mutex->_native_mutex);
        FT_ASSERT(tracker.control.allocation_slots >= live + 2U);
        Teardown(&record);
        FT_ASSERT(!record.mutex && !record.thread_safe_enabled);
        FT_ASSERT_EQ(live, tracker.control.allocation_slots);
        return (1);
    }
};

using log_field_probe = record_probe<s_log_field, log_field_prepare_thread_safety,
    log_field_teardown_thread_safety, log_field_lock, log_field_unlock>;
using log_sink_probe = record_probe<s_log_sink, log_sink_prepare_thread_safety,
    log_sink_teardown_thread_safety, log_sink_lock, log_sink_unlock>;
using file_sink_probe = record_probe<s_file_sink, file_sink_prepare_thread_safety,
    file_sink_teardown_thread_safety, file_sink_lock, file_sink_unlock>;
using network_sink_probe = record_probe<s_network_sink, network_sink_prepare_thread_safety,
    network_sink_teardown_thread_safety, network_sink_lock, network_sink_unlock>;
using log_async_metrics_probe = record_probe<s_log_async_metrics, log_async_metrics_prepare_thread_safety,
    log_async_metrics_teardown_thread_safety, log_async_metrics_lock, log_async_metrics_unlock>;
}

// LOG-HLP-FLD-01
FT_TEST(test_logger_log_field_null_prepare)
{
    log_field_probe probe;
    return (probe.null_prepare(FT_ERR_INTERNAL));
}

// LOG-HLP-FLD-02
FT_TEST(test_logger_log_field_wrapper_failure)
{
    log_field_probe probe;
    return (probe.wrapper_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-FLD-03
FT_TEST(test_logger_log_field_native_failure)
{
    log_field_probe probe;
    return (probe.native_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-FLD-04
FT_TEST(test_logger_log_field_null_lock)
{
    log_field_probe probe;
    return (probe.null_lock(FT_ERR_INTERNAL));
}

// LOG-HLP-FLD-05
FT_TEST(test_logger_log_field_disabled_lock)
{
    log_field_probe probe;
    return (probe.disabled_lock());
}

// LOG-HLP-FLD-06
FT_TEST(test_logger_log_field_lock_failure)
{
    log_field_probe probe;
    return (probe.lock_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-FLD-07
FT_TEST(test_logger_log_field_false_unlock)
{
    log_field_probe probe;
    return (probe.false_unlock());
}

// LOG-HLP-FLD-08
FT_TEST(test_logger_log_field_release)
{
    log_field_probe probe;
    return (probe.release());
}

// LOG-HLP-LOG-01
FT_TEST(test_logger_log_sink_null_prepare)
{
    log_sink_probe probe;
    return (probe.null_prepare(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-LOG-02
FT_TEST(test_logger_log_sink_wrapper_failure)
{
    log_sink_probe probe;
    return (probe.wrapper_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-LOG-03
FT_TEST(test_logger_log_sink_native_failure)
{
    log_sink_probe probe;
    return (probe.native_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-LOG-04
FT_TEST(test_logger_log_sink_null_lock)
{
    log_sink_probe probe;
    return (probe.null_lock(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-LOG-05
FT_TEST(test_logger_log_sink_disabled_lock)
{
    log_sink_probe probe;
    return (probe.disabled_lock());
}

// LOG-HLP-LOG-06
FT_TEST(test_logger_log_sink_lock_failure)
{
    log_sink_probe probe;
    return (probe.lock_failure(FT_ERR_SYS_MUTEX_LOCK_FAILED));
}

// LOG-HLP-LOG-07
FT_TEST(test_logger_log_sink_false_unlock)
{
    log_sink_probe probe;
    return (probe.false_unlock());
}

// LOG-HLP-LOG-08
FT_TEST(test_logger_log_sink_release)
{
    log_sink_probe probe;
    return (probe.release());
}

// LOG-HLP-FILE-01
FT_TEST(test_logger_file_sink_null_prepare)
{
    file_sink_probe probe;
    return (probe.null_prepare(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-FILE-02
FT_TEST(test_logger_file_sink_wrapper_failure)
{
    file_sink_probe probe;
    return (probe.wrapper_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-FILE-03
FT_TEST(test_logger_file_sink_native_failure)
{
    file_sink_probe probe;
    return (probe.native_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-FILE-04
FT_TEST(test_logger_file_sink_null_lock)
{
    file_sink_probe probe;
    return (probe.null_lock(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-FILE-05
FT_TEST(test_logger_file_sink_disabled_lock)
{
    file_sink_probe probe;
    return (probe.disabled_lock());
}

// LOG-HLP-FILE-06
FT_TEST(test_logger_file_sink_lock_failure)
{
    file_sink_probe probe;
    return (probe.lock_failure(FT_ERR_SYS_MUTEX_LOCK_FAILED));
}

// LOG-HLP-FILE-07
FT_TEST(test_logger_file_sink_false_unlock)
{
    file_sink_probe probe;
    return (probe.false_unlock());
}

// LOG-HLP-FILE-08
FT_TEST(test_logger_file_sink_release)
{
    file_sink_probe probe;
    return (probe.release());
}

// LOG-HLP-NET-01
FT_TEST(test_logger_network_sink_null_prepare)
{
    network_sink_probe probe;
    return (probe.null_prepare(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-NET-02
FT_TEST(test_logger_network_sink_wrapper_failure)
{
    network_sink_probe probe;
    return (probe.wrapper_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-NET-03
FT_TEST(test_logger_network_sink_native_failure)
{
    network_sink_probe probe;
    return (probe.native_failure(FT_ERR_NO_MEMORY));
}

// LOG-HLP-NET-04
FT_TEST(test_logger_network_sink_null_lock)
{
    network_sink_probe probe;
    return (probe.null_lock(FT_ERR_INVALID_ARGUMENT));
}

// LOG-HLP-NET-05
FT_TEST(test_logger_network_sink_disabled_lock)
{
    network_sink_probe probe;
    return (probe.disabled_lock());
}

// LOG-HLP-NET-06
FT_TEST(test_logger_network_sink_lock_failure)
{
    network_sink_probe probe;
    return (probe.lock_failure(FT_ERR_SYS_MUTEX_LOCK_FAILED));
}

// LOG-HLP-NET-07
FT_TEST(test_logger_network_sink_false_unlock)
{
    network_sink_probe probe;
    return (probe.false_unlock());
}

// LOG-HLP-NET-08
FT_TEST(test_logger_network_sink_release)
{
    network_sink_probe probe;
    return (probe.release());
}

// LOG-HLP-MET-01
FT_TEST(test_logger_log_async_metrics_null_prepare)
{
    log_async_metrics_probe probe;
    return (probe.null_prepare(FT_ERR_INTERNAL));
}

// LOG-HLP-MET-02
FT_TEST(test_logger_log_async_metrics_wrapper_failure)
{
    log_async_metrics_probe probe;
    return (probe.wrapper_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-MET-03
FT_TEST(test_logger_log_async_metrics_native_failure)
{
    log_async_metrics_probe probe;
    return (probe.native_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-MET-04
FT_TEST(test_logger_log_async_metrics_null_lock)
{
    log_async_metrics_probe probe;
    return (probe.null_lock(FT_ERR_INTERNAL));
}

// LOG-HLP-MET-05
FT_TEST(test_logger_log_async_metrics_disabled_lock)
{
    log_async_metrics_probe probe;
    return (probe.disabled_lock());
}

// LOG-HLP-MET-06
FT_TEST(test_logger_log_async_metrics_lock_failure)
{
    log_async_metrics_probe probe;
    return (probe.lock_failure(FT_ERR_INTERNAL));
}

// LOG-HLP-MET-07
FT_TEST(test_logger_log_async_metrics_false_unlock)
{
    log_async_metrics_probe probe;
    return (probe.false_unlock());
}

// LOG-HLP-MET-08
FT_TEST(test_logger_log_async_metrics_release)
{
    log_async_metrics_probe probe;
    return (probe.release());
}
