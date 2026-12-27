#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_thread_owner_fixture.hpp"
#include "test_parser_dom_fixture.hpp"

#include "../../Modules/CMA/cma_internal.hpp"

namespace
{
struct release_watch
{
    static inline thread_local release_watch *active = ft_nullptr;
    uintptr_t native;
    uint32_t hits = 0;
    decltype(pt_mutex_released_for_test) prior = pt_mutex_released_for_test;
    explicit release_watch(const pt_mutex *mutex)
        : native(reinterpret_cast<uintptr_t>(mutex->_native_mutex))
    {
        active = this;
        pt_mutex_released_for_test = [](uintptr_t address) {
            if (address == active->native)
                ++active->hits;
        };
    }
    ~release_watch()
    {
        pt_mutex_released_for_test = prior;
        active = ft_nullptr;
    }
};
}

// TCO-L02
FT_TEST(test_threading_tco_l02)
{
    native_thread_log events;
    ft_thread owner;
    std::atomic<int32_t> value{-1};
    std::atomic<uint32_t> calls{0};
    int32_t input = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize([&](int32_t copied) {
        value.store(copied);
        ++calls;
    }, input));
    input = 19;
    owner.join();
    FT_ASSERT_EQ(73, value.load());
    FT_ASSERT_EQ(1U, calls.load());
    FT_ASSERT_EQ(1, events.joined);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    return (1);
}

// TCO-L03
FT_TEST(test_threading_tco_l03)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    return (1);
}

// TCO-L04
FT_TEST(test_threading_tco_l04)
{
    native_thread_log events;
    ft_thread source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-L05
FT_TEST(test_threading_tco_l05)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    FT_ASSERT_EQ(1, events.detached);
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TCO-L06
FT_TEST(test_threading_tco_l06)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(2, events.joined);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-L07
FT_TEST(test_threading_tco_l07)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-L08
FT_TEST(test_threading_tco_l08)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.join();
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-L09
FT_TEST(test_threading_tco_l09)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    owner.join();
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(1, events.joins);
    FT_ASSERT_EQ(1U, job.data->done.load());
    return (1);
}

// TCO-L11
FT_TEST(test_threading_tco_l11)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    owner.detach();
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(1, events.detaches);
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TCO-L12
FT_TEST(test_threading_tco_l12)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.detach();
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-L13
FT_TEST(test_threading_tco_l13)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    owner.detach();
    FT_ASSERT(!owner.joinable());
    owner.detach();
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(1, events.detaches);
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TCO-L14
FT_TEST(test_threading_tco_l14)
{
    native_thread_log events;
    thread_job job;
    {
        ft_thread owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
        FT_ASSERT(job.started());
    }
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TCO-L15
FT_TEST(test_threading_tco_l15)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._state_mutex;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = source._state_mutex;
    const auto result = owner.move(source);
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(pt_thread_equal(source._thread, source_handle));
    FT_ASSERT(source._start_payload.get() == source_payload && source._joinable);
    FT_ASSERT(source._state_mutex == original && !original->lockState());
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    other.release();
    source.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!source.joinable() && !source._start_payload);
    return (1);
}

// TCO-L16
FT_TEST(test_threading_tco_l16)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *original = owner._state_mutex;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto result = owner.move(source);
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(pt_thread_equal(source._thread, source_handle));
    FT_ASSERT(source._start_payload.get() == source_payload && source._joinable);
    FT_ASSERT(owner._state_mutex == original && !original->lockState());
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    other.release();
    source.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!source.joinable() && !source._start_payload);
    return (1);
}

// TCO-L17
FT_TEST(test_threading_tco_l17)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._state_mutex;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = source._state_mutex;
    const auto result = owner.move(source);
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(pt_thread_equal(source._thread, source_handle));
    FT_ASSERT(source._start_payload.get() == source_payload && source._joinable);
    FT_ASSERT(source._state_mutex == original && !original->lockState());
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    other.release();
    source.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!source.joinable() && !source._start_payload);
    return (1);
}

// TCO-L18
FT_TEST(test_threading_tco_l18)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    owner.join();
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    return (1);
}

// TCO-L19
FT_TEST(test_threading_tco_l19)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    owner.detach();
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    return (1);
}

// TCO-L20
FT_TEST(test_threading_tco_l20)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    g_cma_malloc_failure_for_test = {};
    (void)cma_set_alloc_limit(sizeof(pt_mutex) - 1U);
    const auto status = owner.enable_thread_safety();
    const auto failure = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(sizeof(pt_mutex), failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TCO-L21
FT_TEST(test_threading_tco_l21)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    const auto unused = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!unused && !owner._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TCO-L22
FT_TEST(test_threading_tco_l22)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *original = owner._state_mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(original && owner._state_mutex == original && owner.is_thread_safe());
    return (1);
}

// TCO-L23
FT_TEST(test_threading_tco_l23)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe() && !owner._state_mutex);
    return (1);
}

// TCO-L24
FT_TEST(test_threading_tco_l24)
{
    native_thread_log events;
    ft_thread owner;
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    g_cma_malloc_failure_for_test = {};
    (void)cma_set_alloc_limit(1U);
    const auto status = owner.initialize([]() { ++calls; });
    const auto failure = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(sizeof(ft_thread::start_payload), failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TCO-O01
FT_TEST(test_threading_tco_o01)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    bool acquired = true;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// TCO-O02
FT_TEST(test_threading_tco_o02)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(ft_nullptr));
    return (1);
}

// TCO-O03
FT_TEST(test_threading_tco_o03)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    bool acquired = true;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto status = owner.lock(&acquired);
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired);
    return (1);
}

// TCO-O04
FT_TEST(test_threading_tco_o04)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    bool acquired = true;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    bool second = true;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&second));
    const auto held = owner._state_mutex->is_owned_by_thread(pt_thread_self());
    owner.unlock(acquired);
    FT_ASSERT(acquired && held && !owner._state_mutex->lockState());
    FT_ASSERT(!second);
    return (1);
}

// TCO-O05
FT_TEST(test_threading_tco_o05)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    bool acquired = true;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(false);
    const auto held = owner._state_mutex->is_owned_by_thread(pt_thread_self());
    owner.unlock(acquired);
    FT_ASSERT(acquired && held && !owner._state_mutex->lockState());
    return (1);
}

// TCO-O06
FT_TEST(test_threading_tco_o06)
{
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto visible = owner.joinable();
    const auto consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(!visible && owner.joinable());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    return (1);
}

// TH-OW-01
FT_TEST(test_threading_th_ow_01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    native_thread_log events;
    ft_thread owner;
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    const auto status = owner.initialize([]() { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(heap.control.request_bytes[1], heap.control.denied_size);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(1, events.payloads_freed);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TH-OW-02
FT_TEST(test_threading_th_ow_02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    native_thread_log events;
    ft_thread owner;
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const auto status = owner.initialize([]() { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(heap.control.request_bytes[2], heap.control.denied_size);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(1, events.payloads_freed);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TH-OW-03
FT_TEST(test_threading_th_ow_03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    native_thread_log events;
    ft_thread owner;
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const auto status = owner.initialize([]() { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(heap.control.request_bytes[3], heap.control.denied_size);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(1, events.payloads_freed);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TH-OW-04
FT_TEST(test_threading_th_ow_04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    native_thread_log events;
    ft_thread owner;
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    events.fail_create = FT_TRUE;
    const auto status = owner.initialize([]() { ++calls; });
    FT_ASSERT(status != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1, events.creates);
    FT_ASSERT_EQ(1, events.capsules_freed);
    FT_ASSERT_EQ(1, events.payloads_freed);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TH-OW-05
FT_TEST(test_threading_th_ow_05)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    events.target = &owner;
    events.fail_join = FT_TRUE;
    owner.join();
    FT_ASSERT(!events.fail_join);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    FT_ASSERT(owner.joinable());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    FT_ASSERT_EQ(2, events.joins);
    FT_ASSERT_EQ(0, events.detached);
    return (1);
}

// TH-OW-06
FT_TEST(test_threading_th_ow_06)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    events.target = &owner;
    events.fail_detach = FT_TRUE;
    owner.detach();
    FT_ASSERT(!events.fail_detach);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    FT_ASSERT(owner.joinable());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    FT_ASSERT_EQ(1, events.joins);
    FT_ASSERT_EQ(0, events.detached);
    return (1);
}

// TH-OW-07
FT_TEST(test_threading_th_ow_07)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *incoming = source._state_mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    FT_ASSERT(owner._state_mutex == incoming && !incoming->lockState());
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    return (1);
}

// TH-OW-08
FT_TEST(test_threading_th_ow_08)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *incoming = source._state_mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    FT_ASSERT(owner._state_mutex == incoming && !incoming->lockState());
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    return (1);
}

// TH-OW-09
FT_TEST(test_threading_th_ow_09)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    release_watch released(owner._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    FT_ASSERT(!owner._state_mutex && !owner._thread_safe_enabled);
    FT_ASSERT_EQ(1U, released.hits);
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    return (1);
}

// TH-OW-10
FT_TEST(test_threading_th_ow_10)
{
    native_thread_log events;
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *incoming = source._state_mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    release_watch released(owner._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT(pt_thread_equal(owner._thread, source_handle));
    FT_ASSERT(owner._start_payload.get() == source_payload && owner._joinable);
    FT_ASSERT(owner._state_mutex == incoming && !incoming->lockState());
    FT_ASSERT_EQ(1U, released.hits);
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    other.release();
    owner.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    return (1);
}

// TH-OW-11
FT_TEST(test_threading_th_ow_11)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto owner_handle = owner._thread;
    const auto *owner_payload = owner._start_payload.get();
    ft_thread source;
    thread_job other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.start(source));
    FT_ASSERT(other.started());
    const auto source_handle = source._thread;
    const auto *source_payload = source._start_payload.get();
    events.target = &owner;
    events.fail_detach = FT_TRUE;
    const auto result = owner.move(source);
    FT_ASSERT(result != FT_ERR_SUCCESS && !events.fail_detach);
    FT_ASSERT_EQ(1, events.detaches);
    FT_ASSERT_EQ(0, events.detached);
    FT_ASSERT(pt_thread_equal(owner._thread, owner_handle));
    FT_ASSERT(owner._start_payload.get() == owner_payload && owner._joinable);
    FT_ASSERT(pt_thread_equal(source._thread, source_handle));
    FT_ASSERT(source._start_payload.get() == source_payload && source._joinable);
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    other.release();
    source.join();
    FT_ASSERT(other.retired());
    FT_ASSERT_EQ(1U, other.data->done.load());
    FT_ASSERT(!source.joinable() && !source._start_payload);
    FT_ASSERT_EQ(2, events.joined);
    return (1);
}
