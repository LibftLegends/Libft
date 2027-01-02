#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/PThread/pt_thread_workspace.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <thread>
#include <cerrno>

namespace
{
struct rw_probe
{
    int32_t stage{};
    int32_t cleanup{};
    int32_t hits{};
    t_pt_rwlock *target{};
};
thread_local rw_probe probe{};

int32_t checked_cond_destroy(pthread_cond_t *condition)
{
    int32_t stage = 1;
    if (condition == &probe.target->writer_condition)
        stage = 2;
    probe.cleanup = probe.cleanup * 10 + stage;
    const auto status = pthread_cond_destroy(condition);
    if (!status && stage == probe.stage)
        return (EIO);
    return (status);
}

int32_t checked_mutex_destroy(pthread_mutex_t *mutex)
{
    probe.cleanup = probe.cleanup * 10 + 3;
    const auto status = pthread_mutex_destroy(mutex);
    if (!status && probe.stage == 3)
        return (EIO);
    return (status);
}

int32_t checked_lock(pthread_mutex_t *mutex)
{
    if (probe.stage == 4 && mutex == &probe.target->mutex)
    {
        ++probe.hits;
        return (EIO);
    }
    return (pthread_mutex_lock(mutex));
}

int32_t checked_wait(pthread_cond_t *condition, pthread_mutex_t *)
{
    if (probe.stage == 5 && condition == &probe.target->reader_condition)
        ++probe.hits;
    return (EIO);
}

void *denied_growth(void *, std::size_t)
{
    ++probe.hits;
    return (ft_nullptr);
}

int32_t reject_legacy(pthread_rwlock_t *, const pthread_rwlockattr_t * = ft_nullptr)
{
    ++probe.hits;
    return (EAGAIN);
}
}
#define pthread_cond_destroy checked_cond_destroy
#define pthread_mutex_destroy checked_mutex_destroy
#define pthread_mutex_lock checked_lock
#define pthread_cond_wait checked_wait
#define pthread_rwlock_init reject_legacy
#define pthread_rwlock_rdlock reject_legacy
#define pthread_rwlock_wrlock reject_legacy
#define pthread_rwlock_unlock reject_legacy
#define pthread_rwlock_destroy reject_legacy
#define pt_rwlock_init checked_init
#define pt_rwlock_rdlock checked_rdlock
#define pt_rwlock_wrlock checked_wrlock
#define pt_rwlock_unlock checked_unlock
#define pt_rwlock_destroy checked_destroy
#define pt_rwlock_strategy_init checked_strategy_init
#define pt_rwlock_strategy_rdlock checked_strategy_rdlock
#define pt_rwlock_strategy_try_rdlock checked_strategy_try_rdlock
#define pt_rwlock_strategy_rdunlock checked_strategy_rdunlock
#define pt_rwlock_strategy_wrlock checked_strategy_wrlock
#define pt_rwlock_strategy_try_wrlock checked_strategy_try_wrlock
#define pt_rwlock_strategy_wrunlock checked_strategy_wrunlock
#define pt_rwlock_strategy_unlock checked_strategy_unlock
#define pt_rwlock_strategy_destroy checked_strategy_destroy
#define pt_rwlock_strategy_get_error checked_strategy_get_error
#define pt_rwlock_strategy_get_error_str checked_strategy_get_error_str
#define pt_rwlock_test_failure_stage checked_test_failure_stage
#define pt_rwlock_tls_read_lock checked_tls_read_lock
#define pt_rwlock_tls_state checked_tls_state
#define s_pt_rwlock_tls_read_lock checked_s_pt_rwlock_tls_read_lock
#define s_pt_rwlock_tls_state checked_s_pt_rwlock_tls_state
int32_t checked_strategy_rdunlock(t_pt_rwlock *rwlock);
int32_t checked_strategy_wrunlock(t_pt_rwlock *rwlock);
#include "../../Modules/Concurrency/PThread/concurrency_pthread_rwlock.cpp"
#undef pthread_cond_destroy
#undef pthread_mutex_destroy
#undef pthread_mutex_lock
#undef pthread_cond_wait
#undef pthread_rwlock_init
#undef pthread_rwlock_rdlock
#undef pthread_rwlock_wrlock
#undef pthread_rwlock_unlock
#undef pthread_rwlock_destroy
#undef pt_rwlock_init
#undef pt_rwlock_rdlock
#undef pt_rwlock_wrlock
#undef pt_rwlock_unlock
#undef pt_rwlock_destroy
#undef pt_rwlock_strategy_init
#undef pt_rwlock_strategy_rdlock
#undef pt_rwlock_strategy_try_rdlock
#undef pt_rwlock_strategy_rdunlock
#undef pt_rwlock_strategy_wrlock
#undef pt_rwlock_strategy_try_wrlock
#undef pt_rwlock_strategy_wrunlock
#undef pt_rwlock_strategy_unlock
#undef pt_rwlock_strategy_destroy
#undef pt_rwlock_strategy_get_error
#undef pt_rwlock_strategy_get_error_str
#undef pt_rwlock_test_failure_stage
#undef pt_rwlock_tls_read_lock
#undef pt_rwlock_tls_state
#undef s_pt_rwlock_tls_read_lock
#undef s_pt_rwlock_tls_state

// PRN-01
FT_TEST(test_pthread_rwlock_destroy_read_cond)
{
    probe = {};
    probe.stage = 1;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(rw.cancelled_writer_tickets, 4));
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), checked_strategy_destroy(&rw));
    FT_ASSERT_EQ(123, probe.cleanup);
    FT_ASSERT(!rw.cancelled_writer_tickets.data);
    FT_ASSERT_EQ(0U, rw.cancelled_writer_tickets.capacity);
    return (1);
}

// PRN-02
FT_TEST(test_pthread_rwlock_destroy_write_cond)
{
    probe = {};
    probe.stage = 2;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(rw.cancelled_writer_tickets, 4));
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), checked_strategy_destroy(&rw));
    FT_ASSERT_EQ(123, probe.cleanup);
    FT_ASSERT(!rw.cancelled_writer_tickets.data);
    FT_ASSERT_EQ(0U, rw.cancelled_writer_tickets.capacity);
    return (1);
}

// PRN-03
FT_TEST(test_pthread_rwlock_destroy_mutex)
{
    probe = {};
    probe.stage = 3;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(rw.cancelled_writer_tickets, 4));
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), checked_strategy_destroy(&rw));
    FT_ASSERT_EQ(123, probe.cleanup);
    FT_ASSERT(!rw.cancelled_writer_tickets.data);
    FT_ASSERT_EQ(0U, rw.cancelled_writer_tickets.capacity);
    return (1);
}

// PRN-04
FT_TEST(test_pthread_rwlock_destroy_lock)
{
    probe = {};
    probe.stage = 4;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), checked_strategy_destroy(&rw));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(0, probe.cleanup);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, rw.initialised_state.load());
    probe.stage = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-05
FT_TEST(test_pthread_rwlock_reader_wait_failure)
{
    probe = {};
    probe.stage = 5;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_wrlock(&rw));
    int32_t status = 0;
    int32_t hits = 0;
    std::thread reader([&]()
    {
        probe = {5, 0, 0, &rw};
        status = checked_strategy_rdlock(&rw);
        hits = probe.hits;
        return ;
    });
    reader.join();
    FT_ASSERT_EQ(1, hits);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(0U, rw.waiting_readers);
    FT_ASSERT_EQ(0U, rw.active_readers);
    FT_ASSERT_EQ(0U, rw.fast_active_readers.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_wrunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-06
FT_TEST(test_pthread_rwlock_ticket_reserve)
{
    probe = {};
    probe.stage = 6;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    const auto next = rw.next_writer_ticket;
    const auto serving = rw.serving_writer_ticket;
    const auto prior = pt_buffer_test_hooks<uint64_t>::resize;
    pt_buffer_test_hooks<uint64_t>::resize = denied_growth;
    const auto status = checked_strategy_wrlock(&rw);
    pt_buffer_test_hooks<uint64_t>::resize = prior;
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(next, rw.next_writer_ticket);
    FT_ASSERT_EQ(serving, rw.serving_writer_ticket);
    FT_ASSERT_EQ(0U, rw.waiting_writers);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-07
FT_TEST(test_pthread_rwlock_spill_failure)
{
    probe = {};
    probe.stage = 7;
    int32_t outcome = 0;
    std::thread reader([&]()
    {
        t_pt_rwlock locks[65];
        uint32_t initialized = 0;
        uint32_t acquired = 0;
        while (initialized < 65 && checked_strategy_init(&locks[initialized],
            PT_RWLOCK_STRATEGY_READER_PRIORITY) == FT_ERR_SUCCESS)
            ++initialized;
        while (acquired < 64 && acquired < initialized &&
            checked_strategy_rdlock(&locks[acquired]) == FT_ERR_SUCCESS)
            ++acquired;
        if (initialized == 65 && acquired == 64)
        {
            using hooks = pt_buffer_test_hooks<checked_s_pt_rwlock_tls_read_lock>;
            hooks::resize = denied_growth;
            const auto status = checked_strategy_rdlock(&locks[64]);
            hooks::resize = ft_nullptr;
            if (probe.hits == 1 && status == FT_ERR_NO_MEMORY && !locks[64].active_readers
                && !locks[64].fast_active_readers.load())
                outcome = 1;
            if (!status)
                ++acquired;
        }
        while (acquired)
        {
            if (checked_strategy_rdunlock(&locks[--acquired]) != FT_ERR_SUCCESS)
                outcome = 0;
        }
        while (initialized)
        {
            probe.target = &locks[--initialized];
            probe.cleanup = 0;
            if (checked_strategy_destroy(probe.target) != FT_ERR_SUCCESS || probe.cleanup != 123)
                outcome = 0;
        }
        return ;
    });
    reader.join();
    FT_ASSERT_EQ(1, outcome);
    return (1);
}

// PRN-08
FT_TEST(test_pthread_rwlock_reader_limit)
{
    probe = {};
    probe.stage = 8;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_mutex_lock(&rw.mutex));
    rw.next_reader_ticket = UINT64_MAX;
    rw.reader_phase_open = FT_TRUE;
    rw.reader_fast_path_open.store(FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_mutex_unlock(&rw.mutex));
    int32_t status = 0;
    std::thread contender([&]()
    {
        status = checked_strategy_rdlock(&rw);
        if (!status)
            (void)checked_strategy_unlock(&rw);
        return ;
    });
    contender.join();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(UINT64_MAX, rw.next_reader_ticket);
    FT_ASSERT_EQ(0U, rw.waiting_readers);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-09
FT_TEST(test_pthread_rwlock_writer_limit)
{
    probe = {};
    probe.stage = 9;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_mutex_lock(&rw.mutex));
    rw.next_writer_ticket = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_mutex_unlock(&rw.mutex));
    int32_t status = 0;
    std::thread contender([&]()
    {
        status = checked_strategy_wrlock(&rw);
        if (!status)
            (void)checked_strategy_unlock(&rw);
        return ;
    });
    contender.join();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(UINT64_MAX, rw.next_writer_ticket);
    FT_ASSERT_EQ(0U, rw.waiting_writers);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-10
FT_TEST(test_pthread_rwlock_generic_try_writer)
{
    probe = {};
    probe.stage = 10;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    const auto next = rw.next_writer_ticket;
    const auto serving = rw.serving_writer_ticket;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_try_wrlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_unlock(&rw));
    FT_ASSERT(!rw.writer_active);
    FT_ASSERT_EQ(next, rw.next_writer_ticket);
    FT_ASSERT_EQ(serving, rw.serving_writer_ticket);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-11
FT_TEST(test_pthread_rwlock_rd_foreign_release)
{
    probe = {};
    probe.stage = 11;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdlock(&rw));
    int32_t status = 0;
    std::thread other([&]()
    {
        status = checked_strategy_rdunlock(&rw);
        return ;
    });
    other.join();
    FT_ASSERT_EQ(FT_ERR_MUTEX_NOT_OWNER, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_rdunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-12
FT_TEST(test_pthread_rwlock_wr_foreign_release)
{
    probe = {};
    probe.stage = 12;
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    probe.target = &rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_wrlock(&rw));
    int32_t status = 0;
    std::thread other([&]()
    {
        status = checked_strategy_wrunlock(&rw);
        return ;
    });
    other.join();
    FT_ASSERT_EQ(FT_ERR_MUTEX_NOT_OWNER, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_wrunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_strategy_destroy(&rw));
    return (1);
}

// PRN-13
FT_TEST(test_pthread_rwlock_legacy_init_error)
{
    probe = {};
    probe.stage = 13;
    pthread_rwlock_t native{};
    pthread_rwlockattr_t attributes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlockattr_init(&attributes));
    FT_ASSERT_EQ(EAGAIN, checked_init(&native, &attributes));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlockattr_destroy(&attributes));
    return (1);
}

// PRN-14
FT_TEST(test_pthread_rwlock_legacy_rdlock_error)
{
    probe = {};
    probe.stage = 14;
    pthread_rwlock_t native{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_init(&native, ft_nullptr));
    FT_ASSERT_EQ(EAGAIN, checked_rdlock(&native));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_destroy(&native));
    return (1);
}

// PRN-15
FT_TEST(test_pthread_rwlock_legacy_wrlock_error)
{
    probe = {};
    probe.stage = 15;
    pthread_rwlock_t native{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_init(&native, ft_nullptr));
    FT_ASSERT_EQ(EAGAIN, checked_wrlock(&native));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_destroy(&native));
    return (1);
}

// PRN-16
FT_TEST(test_pthread_rwlock_legacy_unlock_error)
{
    probe = {};
    probe.stage = 16;
    pthread_rwlock_t native{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_init(&native, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_wrlock(&native));
    FT_ASSERT_EQ(EAGAIN, checked_unlock(&native));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_unlock(&native));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_destroy(&native));
    return (1);
}

// PRN-17
FT_TEST(test_pthread_rwlock_legacy_destroy_error)
{
    probe = {};
    probe.stage = 17;
    pthread_rwlock_t native{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_init(&native, ft_nullptr));
    FT_ASSERT_EQ(EAGAIN, checked_destroy(&native));
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_rwlock_destroy(&native));
    return (1);
}
