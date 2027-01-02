#include "../test_internal.hpp"
#include "../../Modules/Logger/logger.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/pthread_lock_tracking.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <chrono>
#include <thread>

namespace
{
struct contention_capture
{
    s_log_lock_contention_sample sample;
    s_log_lock_contention_statistics statistics;
    s_log_lock_contention_statistics cleared;
    ft_size_t count = 0;
    pt_mutex mutex;

    int32_t collect(int32_t threshold)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_lock_tracking::notify_thread_enter(THREAD_ID));
        const auto lock_status = mutex.lock();
        if (lock_status != FT_ERR_SUCCESS)
            (void)pt_lock_tracking::notify_thread_exit(THREAD_ID);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, lock_status);
        ft_log_enable_lock_contention_sampling(FT_TRUE);
        ft_log_lock_contention_reset_statistics();
        ft_log_set_lock_contention_priority_threshold(threshold);
        ft_log_set_lock_contention_sampling_interval(0U);
        int32_t worker_status = FT_ERR_INTERNAL;
        std::thread worker([this, &worker_status]()
        {
            worker_status = mutex.lock();
            if (worker_status == FT_ERR_SUCCESS)
                worker_status = mutex.unlock();
            return ;
        });
        pt_lock_wait_snapshot_vector waiters{};
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        ft_bool visible = FT_FALSE;
        while (std::chrono::steady_clock::now() < deadline)
        {
            if (pt_lock_tracking::snapshot_waiters(waiters) != FT_ERR_SUCCESS)
                break ;
            if (waiters.size == 1U && waiters.data[0].mutex_pointer == &mutex
                && waiters.data[0].owner_thread == THREAD_ID && waiters.data[0].waiting_thread != 0)
            {
                visible = FT_TRUE;
                break ;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        pt_buffer_destroy(waiters);
        const auto status = ft_log_sample_lock_contention(&sample, 1U, &count);
        const auto released = mutex.unlock();
        worker.join();
        const auto exited = pt_lock_tracking::notify_thread_exit(THREAD_ID);
        const auto before = ft_log_lock_contention_get_statistics(&statistics);
        ft_log_lock_contention_reset_statistics();
        const auto after = ft_log_lock_contention_get_statistics(&cleared);
        ft_log_enable_lock_contention_sampling(FT_FALSE);
        ft_log_enable_lock_contention_sampling(FT_TRUE);
        ft_log_set_lock_contention_sampling_interval(250U);
        ft_log_set_lock_contention_priority_threshold(500);
        FT_ASSERT(visible);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, worker_status);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, exited);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, before);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, after);
        FT_ASSERT_EQ(1U, count);
        FT_ASSERT(sample.mutex_pointer == &mutex);
        FT_ASSERT_EQ(THREAD_ID, sample.owner_thread);
        FT_ASSERT(sample.waiting_thread != 0 && sample.waiting_thread != sample.owner_thread);
        return (1);
    }
};
}

// LOGC-I01
FT_TEST(test_logger_contention_null_output)
{
    ft_size_t count = 9U;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, ft_log_sample_lock_contention(ft_nullptr, 1U, &count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// LOGC-I02
FT_TEST(test_logger_contention_null_statistics)
{
    FT_ASSERT_EQ(FT_ERR_INTERNAL, ft_log_lock_contention_get_statistics(ft_nullptr));
    return (1);
}

// LOGC-I03
FT_TEST(test_logger_contention_disabled_sample)
{
    s_log_lock_contention_sample sample;
    ft_size_t count = 9U;
    ft_log_enable_lock_contention_sampling(FT_FALSE);
    const auto status = ft_log_sample_lock_contention(&sample, 1U, &count);
    ft_log_enable_lock_contention_sampling(FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// LOGC-I04
FT_TEST(test_logger_contention_reset_observed_waiter)
{
    contention_capture capture;
    FT_ASSERT_EQ(1, capture.collect(0));
    FT_ASSERT_EQ(1U, capture.statistics.total_samples);
    FT_ASSERT_EQ(1U, capture.statistics.priority_inversions);
    FT_ASSERT_EQ(0U, capture.cleared.total_samples);
    FT_ASSERT_EQ(0U, capture.cleared.priority_inversions);
    FT_ASSERT_EQ(0U, capture.cleared.skipped_samples);
    FT_ASSERT_EQ(0, capture.cleared.longest_wait_ms);
    FT_ASSERT_EQ(0.0, capture.cleared.average_wait_ms);
    return (1);
}

// LOGC-I05
FT_TEST(test_logger_contention_negative_threshold)
{
    contention_capture capture;
    FT_ASSERT_EQ(1, capture.collect(-1));
    FT_ASSERT(capture.sample.priority_inversion);
    FT_ASSERT_EQ(1U, capture.statistics.priority_inversions);
    return (1);
}

// LOGC-I06
FT_TEST(test_logger_contention_no_capacity)
{
    s_log_lock_contention_sample sample;
    ft_size_t count = 9U;
    sample.mutex_pointer = &count;
    const pt_thread_id_type owner = pt_thread_self();
    const pt_thread_id_type waiter{};
    sample.owner_thread = owner;
    sample.waiting_thread = waiter;
    sample.wait_duration_ms = 87;
    sample.priority_inversion = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, ft_log_sample_lock_contention(&sample, 0U, &count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT(sample.mutex_pointer == &count);
    FT_ASSERT(sample.owner_thread == owner);
    FT_ASSERT(sample.waiting_thread == waiter);
    FT_ASSERT_EQ(87, sample.wait_duration_ms);
    FT_ASSERT(sample.priority_inversion);
    return (1);
}
