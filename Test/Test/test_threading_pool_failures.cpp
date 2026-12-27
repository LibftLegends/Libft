#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_pool_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_math_lock_trace.hpp"
#include <thread>
#include <chrono>

#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Threading/thread_test_probe.hpp"

namespace
{
struct pool_observer
{
    static inline thread_local pool_observer *active = ft_nullptr;
    const ft_thread_pool &owner;
    thread_probe::events events{};
    thread_probe::events *prior = thread_probe::current;
    bool prepared = false;
    bool released = false;
    bool before_stop = false;
    bool deny_release = false;
    const pt_recursive_mutex *optional;
    decltype(pt_recursive_mutex_after_destroy_for_test) original = pt_recursive_mutex_after_destroy_for_test;

    explicit pool_observer(const ft_thread_pool &pool)
        : owner(pool), optional(pool_probe::safety(pool))
    {
        active = this;
        thread_probe::current = &events;
        events.all_joins = FT_TRUE;
        events.on_create = []() { active->prepared = pool_probe::prepared(active->owner); };
        pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
            if (mutex == active->optional && !active->released)
            {
                active->released = true;
                active->before_stop = !pool_probe::stopped(active->owner);
                if (active->deny_release)
                    return (FT_ERR_INTERNAL);
            }
            return (FT_ERR_SUCCESS);
        };
    }

    ~pool_observer()
    {
        pt_recursive_mutex_after_destroy_for_test = original;
        thread_probe::current = prior;
        active = ft_nullptr;
    }
};
}

// TP-G26
FT_TEST(test_threading_tp_g26)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pool_observer observer(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(observer.released && observer.before_stop);
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G27
FT_TEST(test_threading_tp_g27)
{
    ft_thread_pool source(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pool_observer observer(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(observer.released);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT(!pool_probe::safety(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G28
FT_TEST(test_threading_tp_g28)
{
    ft_thread_pool source(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pool_observer observer(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(observer.released);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(!pool_probe::safety(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-L02
FT_TEST(test_threading_tpo_l02)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pool_observer observer(owner);
    observer.deny_release = true;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(observer.released);
    FT_ASSERT_EQ(1, observer.events.joined);
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    return (1);
}

// TPO-O01
FT_TEST(test_threading_tpo_o01)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto *target = pool_probe::work(owner);
    math_lock_trace trace(target, ft_nullptr, target, FT_ERR_IO);
    owner.submit([&]() { ++ran; });
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(0U, pool_probe::pending(owner));
    FT_ASSERT_EQ(0U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-O02
FT_TEST(test_threading_tpo_o02)
{
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto *target = pool_probe::work(owner);
    math_lock_trace trace(target, ft_nullptr, target, FT_ERR_IO);
    owner.wait();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-O03
FT_TEST(test_threading_tpo_o03)
{
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto *target = pool_probe::work(owner);
    math_lock_trace trace(target, ft_nullptr, target, FT_ERR_IO);
    const auto status = owner.destroy();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(pool_probe::stopped(owner));
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-W01
FT_TEST(test_threading_tpo_w01)
{
    ft_thread_pool owner(0U, 0U);
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.initialize();
    const auto unused = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT(!unused && !pool_probe::work(owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-W02
FT_TEST(test_threading_tpo_w02)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(32U, 0U);
    pool_observer observer(owner);
    g_cma_malloc_failure_for_test = {};
    (void)cma_set_alloc_limit(sizeof(pt_recursive_mutex));
    const auto status = owner.initialize();
    const auto failure = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_STR_EQ("allocation limit", failure.phase);
    FT_ASSERT_EQ(32U * sizeof(ft_thread), failure.size);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0, observer.events.creates);
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 0U));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-Q01
FT_TEST(test_threading_tpo_q01)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    static std::atomic<uint32_t> calls{0};
    calls.store(0);
    auto task = []() { ++calls; };
    static_assert(sizeof(task) == 1U);
    g_cma_malloc_failure_for_test = {};
    (void)cma_set_alloc_limit(1U);
    owner.submit(task);
    const auto failure = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_STR_EQ("allocation limit", failure.phase);
    FT_ASSERT_EQ(sizeof(ft_function<void()>) + sizeof(void *), failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0U, calls.load());
    owner.submit(task);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, calls.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TPO-W03
FT_TEST(test_threading_tpo_w03)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(1U, 0U);
    pool_observer observer(owner);
    observer.events.fail_create_at = 1;
    FT_ASSERT_EQ(FT_ERR_SYSTEM, owner.initialize());
    FT_ASSERT(observer.prepared);
    FT_ASSERT_EQ(1, observer.events.creates);
    FT_ASSERT_EQ(0, observer.events.joins);
    FT_ASSERT_EQ(0, observer.events.joined);
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    observer.events.fail_create_at = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 0U));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TH-G03
FT_TEST(test_threading_th_g03)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(2U, 0U);
    pool_observer observer(owner);
    observer.events.fail_create_at = 2;
    FT_ASSERT_EQ(FT_ERR_SYSTEM, owner.initialize());
    FT_ASSERT(observer.prepared);
    FT_ASSERT_EQ(2, observer.events.creates);
    FT_ASSERT_EQ(1, observer.events.joins);
    FT_ASSERT_EQ(1, observer.events.joined);
    FT_ASSERT(pool_probe::released(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    observer.events.fail_create_at = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 0U));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
