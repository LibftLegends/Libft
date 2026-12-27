#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Threading/concurrency.hpp"
#include "../../Modules/PThread/pthread_create_test_hooks.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_isolated_case.hpp"
#include <atomic>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <type_traits>
#include <cerrno>

namespace
{
struct submission_probe
{
    pt_start_observer start{};
    pt_start_observer *previous = pt_start_for_test;
    submission_probe() { pt_start_for_test = &start; }
    ~submission_probe() { pt_start_for_test = previous; }
};

std::atomic<bool> parked{false};
std::atomic<bool> released{false};
std::atomic<bool> finished{false};

void await_signal(const std::atomic<bool> &flag)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (!flag.load())
    {
        if (std::chrono::steady_clock::now() >= deadline)
            std::_Exit(67);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void park_submission()
{
    parked.store(true);
    await_signal(released);
}

template <typename Result>
int32_t async_delivery(int32_t id)
{
    ft_cancellation_source source;
    if (source.initialize() != FT_ERR_SUCCESS)
        return (2);
    ft_promise<Result> promise;
    ft_cancellation_token invalid;
    const auto active = source.get_token();
    const ft_cancellation_token *token = &active;
    if (id == 1 || id == 19)
        token = &invalid;
    submission_probe probe;
    if (id == 16 || id == 17)
        probe.start.before_entry = park_submission;
    probe.start.after_cleanup = []() { finished.store(true); };
    uint32_t calls = 0;
    uint32_t completed = 0;
    auto work = [&]() -> Result {
        ++calls;
        if (id == 10 || id == 11)
            park_submission();
        ++completed;
        if constexpr (!std::is_void_v<Result>)
            return (99);
    };
    if (id == 6)
    {
        parser_heap heap;
        if (!heap.begin() || heap.deny() != FT_ERR_SUCCESS)
            return (8);
        probe.start.reject = FT_TRUE;
        const auto failure = pt_async(promise, *token, work);
        if (failure != FT_ERR_NO_MEMORY || probe.start.attempts || calls || promise.is_ready()
            || heap.control.allocation_attempts != 1U || heap.control.denied_size < 2U * sizeof(void *)
            || heap.control.allocation_slots)
            return (9);
        probe.start.reject = FT_FALSE;
    }
    const auto status = pt_async(promise, *token, work);
    if (status != FT_ERR_SUCCESS)
        return (3);
    if (id == 16 || id == 17 || id == 10 || id == 11)
    {
        await_signal(parked);
        if (source.request_cancel() != FT_ERR_SUCCESS)
            std::_Exit(4);
        released.store(true);
    }
    await_signal(finished);
    if (probe.start.attempts != 1 || probe.start.releases != 1 || !promise.is_ready())
        return (5);
    uint32_t expected = 1U;
    if (id == 16 || id == 17)
        expected = 0;
    if (calls != expected || completed != expected)
        return (6);
    if constexpr (!std::is_void_v<Result>)
    {
        if (promise.get() != static_cast<int32_t>(99U * expected))
            return (7);
    }
    return (0);
}
}

int32_t submission_child(int32_t id)
{
    if (id == 1 || id == 11 || id == 14 || id == 17)
        return (async_delivery<void>(id));
    return (async_delivery<int32_t>(id));
}

// TH-AS-01
FT_TEST(test_threading_async_01)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_submission));
    return (1);
}

// TH-AS-10
FT_TEST(test_threading_async_10)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_submission));
    return (1);
}

// TH-AS-11
FT_TEST(test_threading_async_11)
{
    FT_ASSERT_EQ(0, run_isolated_case(11, isolated_submission));
    return (1);
}

// CAN-X14
FT_TEST(test_threading_async_14)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_submission));
    return (1);
}

// CAN-X16
FT_TEST(test_threading_async_16)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_submission));
    return (1);
}

// CAN-X17
FT_TEST(test_threading_async_17)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_submission));
    return (1);
}

// CAN-O19
FT_TEST(test_threading_async_19)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_submission));
    return (1);
}

// TH-AS-02
FT_TEST(test_threading_async_02)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<int32_t> promise;
    uint32_t calls = 0;
    submission_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.destroy());
    probe.start.reject = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_async", "ft_promise::is_initialised",
        [&]() { (void)pt_async(promise, source.get_token(), [&]() { ++calls; return (99); }); },
        [&]() { return (calls == 0 && probe.start.attempts == 0); }));
    return (1);
}

// TH-AS-03
FT_TEST(test_threading_async_03)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<int32_t> promise;
    uint32_t calls = 0;
    submission_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.destroy());
    probe.start.reject = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_async", "ft_promise::is_initialised",
        [&]() { (void)pt_async(promise, source.get_token(), [&]() { ++calls; return (99); }); },
        [&]() { return (calls == 0 && probe.start.attempts == 0); }));
    return (1);
}

// TH-AS-04
FT_TEST(test_threading_async_04)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<void> promise;
    uint32_t calls = 0;
    submission_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.destroy());
    probe.start.reject = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_async", "ft_promise<void>::is_initialised",
        [&]() { (void)pt_async(promise, source.get_token(), [&]() { ++calls; }); },
        [&]() { return (calls == 0 && probe.start.attempts == 0); }));
    return (1);
}

// TH-AS-05
FT_TEST(test_threading_async_05)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<void> promise;
    uint32_t calls = 0;
    submission_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.destroy());
    probe.start.reject = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_async", "ft_promise<void>::is_initialised",
        [&]() { (void)pt_async(promise, source.get_token(), [&]() { ++calls; }); },
        [&]() { return (calls == 0 && probe.start.attempts == 0); }));
    return (1);
}

// TH-AS-06
FT_TEST(test_threading_async_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_submission));
    return (1);
}

// TH-AS-07
FT_TEST(test_threading_async_07)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<void> promise;
    uint32_t calls = 0;
    submission_probe probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.start.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, pt_async(promise, source.get_token(), [&]() { ++calls; }));
    FT_ASSERT_EQ(0, probe.start.attempts);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= sizeof(void *) * 2U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!promise.is_ready());
    return (1);
}

// TH-AS-08
FT_TEST(test_threading_async_08)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<int32_t> promise;
    uint32_t calls = 0;
    submission_probe probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.start.reject = FT_TRUE;
    FT_ASSERT_EQ(ENOMEM, pt_async(promise, source.get_token(), [&]() { ++calls; return (99); }));
    FT_ASSERT_EQ(1, probe.start.attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!promise.is_ready());
    return (1);
}

// TH-AS-09
FT_TEST(test_threading_async_09)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<void> promise;
    uint32_t calls = 0;
    submission_probe probe;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    probe.start.reject = FT_TRUE;
    FT_ASSERT_EQ(ENOMEM, pt_async(promise, source.get_token(), [&]() { ++calls; }));
    FT_ASSERT_EQ(1, probe.start.attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!promise.is_ready());
    return (1);
}

// CAN-X15
FT_TEST(test_threading_async_15)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_promise<void> promise;
    uint32_t calls = 0;
    submission_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    probe.start.reject = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, pt_async(promise, source.get_token(), [&]() { ++calls; }));
    FT_ASSERT_EQ(0, probe.start.attempts);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT(promise.is_ready());
    return (1);
}
