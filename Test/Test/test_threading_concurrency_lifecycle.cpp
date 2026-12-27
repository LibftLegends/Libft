#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_concurrency_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include <thread>
#include <atomic>
#include <chrono>

namespace
{
struct transfer_probe
{
    uint32_t *transfers;

    explicit transfer_probe(uint32_t *value) : transfers(value) {}
    transfer_probe(const transfer_probe &other) : transfers(other.transfers) { ++*transfers; }
    transfer_probe(transfer_probe &&other) noexcept : transfers(other.transfers) { ++*transfers; }
};
}

// ON-L01
FT_TEST(test_threading_on_l01)
{
    ft_once owner;
    uint32_t calls = 0;
    ft_function<int32_t()> callback([&calls]() -> int32_t { ++calls; return (FT_ERR_SUCCESS); });
    FT_ASSERT(callback);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_once::call",
        "ft_once::call", [&]() { (void)owner.call(callback); },
        [&]() { return (calls == 0); }));
    return (1);
}

// ON-L03
FT_TEST(test_threading_on_l03)
{
    ft_once owner;
    uint32_t calls = 0;
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_once::call_void",
        "ft_once::call_void", [&]() { (void)owner.call_void(callback); },
        [&]() { return (calls == 0); }));
    return (1);
}

// CL-L01
FT_TEST(test_threading_cl_l01)
{
    ft_countdown_latch owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_countdown_latch::count_down",
        "ft_countdown_latch::count_down", [&]() { (void)owner.count_down(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L03
FT_TEST(test_threading_cl_l03)
{
    ft_countdown_latch owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_countdown_latch::wait",
        "ft_countdown_latch::wait", [&]() { (void)owner.wait(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L05
FT_TEST(test_threading_cl_l05)
{
    ft_countdown_latch owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_countdown_latch::wait_for",
        "ft_countdown_latch::wait_for", [&]() { (void)owner.wait_for(20U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L07
FT_TEST(test_threading_cl_l07)
{
    ft_countdown_latch owner;
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_countdown_latch::wait",
        "ft_countdown_latch::wait", [&]() { (void)owner.wait(token); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TQ-L01
FT_TEST(test_threading_tq_l01)
{
    ft_thread_safe_queue<transfer_probe> owner;
    uint32_t transfers = 0;
    const transfer_probe item(&transfers);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::push",
        "ft_thread_safe_queue::push", [&]() { (void)owner.push(item); },
        [&]() { return (transfers == 0); }));
    return (1);
}

// TQ-L03
FT_TEST(test_threading_tq_l03)
{
    ft_thread_safe_queue<transfer_probe> owner;
    uint32_t transfers = 0;
    transfer_probe item(&transfers);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::push",
        "ft_thread_safe_queue::push", [&]() { (void)owner.push(ft_move(item)); },
        [&]() { return (transfers == 0); }));
    return (1);
}

// TQ-L05
FT_TEST(test_threading_tq_l05)
{
    ft_thread_safe_queue<int32_t> owner;
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::try_pop",
        "ft_thread_safe_queue::try_pop", [&]() { (void)owner.try_pop(&output); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L07
FT_TEST(test_threading_tq_l07)
{
    ft_thread_safe_queue<int32_t> owner;
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::blocking_pop",
        "ft_thread_safe_queue::blocking_pop", [&]() { (void)owner.blocking_pop(&output); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L09
FT_TEST(test_threading_tq_l09)
{
    ft_thread_safe_queue<int32_t> owner;
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::blocking_pop_for",
        "ft_thread_safe_queue::blocking_pop_for", [&]() { (void)owner.blocking_pop_for(&output, 20U); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L11
FT_TEST(test_threading_tq_l11)
{
    ft_thread_safe_queue<int32_t> owner;
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::blocking_pop",
        "ft_thread_safe_queue::blocking_pop", [&]() { (void)owner.blocking_pop(&output, token); },
        [&]() { return (output == -9); }));
    return (1);
}

// TH-CU-21
FT_TEST(test_threading_concurrency_21)
{
    ft_countdown_latch owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_countdown_latch::get_count",
        "ft_countdown_latch::get_count", [&]() { (void)owner.get_count(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-CU-23
FT_TEST(test_threading_concurrency_23)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::empty",
        "ft_thread_safe_queue::empty", [&]() { (void)owner.empty(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-CU-25
FT_TEST(test_threading_concurrency_25)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_safe_queue::size",
        "ft_thread_safe_queue::size", [&]() { (void)owner.size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ON-L02
FT_TEST(test_threading_on_l02)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t calls = 0;
    ft_function<int32_t()> callback([&calls]() -> int32_t { ++calls; return (FT_ERR_SUCCESS); });
    FT_ASSERT(callback);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_once::call",
        "ft_once::call", [&]() { (void)owner.call(callback); },
        [&]() { return (calls == 0); }));
    return (1);
}

// ON-L04
FT_TEST(test_threading_on_l04)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t calls = 0;
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_once::call_void",
        "ft_once::call_void", [&]() { (void)owner.call_void(callback); },
        [&]() { return (calls == 0); }));
    return (1);
}

// CL-L02
FT_TEST(test_threading_cl_l02)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_countdown_latch::count_down",
        "ft_countdown_latch::count_down", [&]() { (void)owner.count_down(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L04
FT_TEST(test_threading_cl_l04)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_countdown_latch::wait",
        "ft_countdown_latch::wait", [&]() { (void)owner.wait(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L06
FT_TEST(test_threading_cl_l06)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_countdown_latch::wait_for",
        "ft_countdown_latch::wait_for", [&]() { (void)owner.wait_for(20U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CL-L08
FT_TEST(test_threading_cl_l08)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_countdown_latch::wait",
        "ft_countdown_latch::wait", [&]() { (void)owner.wait(token); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TQ-L02
FT_TEST(test_threading_tq_l02)
{
    ft_thread_safe_queue<transfer_probe> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t transfers = 0;
    const transfer_probe item(&transfers);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::push",
        "ft_thread_safe_queue::push", [&]() { (void)owner.push(item); },
        [&]() { return (transfers == 0); }));
    return (1);
}

// TQ-L04
FT_TEST(test_threading_tq_l04)
{
    ft_thread_safe_queue<transfer_probe> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t transfers = 0;
    transfer_probe item(&transfers);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::push",
        "ft_thread_safe_queue::push", [&]() { (void)owner.push(ft_move(item)); },
        [&]() { return (transfers == 0); }));
    return (1);
}

// TQ-L06
FT_TEST(test_threading_tq_l06)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::try_pop",
        "ft_thread_safe_queue::try_pop", [&]() { (void)owner.try_pop(&output); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L08
FT_TEST(test_threading_tq_l08)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::blocking_pop",
        "ft_thread_safe_queue::blocking_pop", [&]() { (void)owner.blocking_pop(&output); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L10
FT_TEST(test_threading_tq_l10)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::blocking_pop_for",
        "ft_thread_safe_queue::blocking_pop_for", [&]() { (void)owner.blocking_pop_for(&output, 20U); },
        [&]() { return (output == -9); }));
    return (1);
}

// TQ-L12
FT_TEST(test_threading_tq_l12)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::blocking_pop",
        "ft_thread_safe_queue::blocking_pop", [&]() { (void)owner.blocking_pop(&output, token); },
        [&]() { return (output == -9); }));
    return (1);
}

// TH-CU-22
FT_TEST(test_threading_concurrency_22)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_countdown_latch::get_count",
        "ft_countdown_latch::get_count", [&]() { (void)owner.get_count(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-CU-24
FT_TEST(test_threading_concurrency_24)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::empty",
        "ft_thread_safe_queue::empty", [&]() { (void)owner.empty(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-CU-26
FT_TEST(test_threading_concurrency_26)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_safe_queue::size",
        "ft_thread_safe_queue::size", [&]() { (void)owner.size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ON-L05
FT_TEST(test_threading_on_l05)
{
    ft_once owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_once::has_run",
        "ft_once::has_run", [&]() { (void)owner.has_run(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ON-L06
FT_TEST(test_threading_on_l06)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_once::initialize",
        "ft_once::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (!concurrency_probe::called(owner)); }));
    return (1);
}

// ON-L07
FT_TEST(test_threading_on_l07)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t calls = 0;
    ft_function<int32_t()> callback([&calls]() -> int32_t { ++calls; return (FT_ERR_SUCCESS); });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call(callback));
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT(owner.has_run());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_once::initialize",
        "ft_once::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (concurrency_probe::called(owner) && calls == 1); }));
    return (1);
}

// ON-L10
FT_TEST(test_threading_on_l10)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t calls = 0;
    ft_function<int32_t()> callback([&calls]() -> int32_t { ++calls; return (FT_ERR_SUCCESS); });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call(callback));
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT(owner.has_run());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, concurrency_probe::state(owner));
    FT_ASSERT(!concurrency_probe::called(owner));
    return (1);
}

// CL-L09
FT_TEST(test_threading_cl_l09)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.count_down());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_countdown_latch::initialize",
        "ft_countdown_latch::initialize", [&]() { (void)owner.initialize(5U); },
        [&]() { return (concurrency_probe::count(owner) == 2U); }));
    return (1);
}

// CL-L10
FT_TEST(test_threading_cl_l10)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(0U, concurrency_probe::count(owner));
    return (1);
}

// CL-L11
FT_TEST(test_threading_cl_l11)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(0U, concurrency_probe::count(owner));
    return (1);
}

// CL-L12
FT_TEST(test_threading_cl_l12)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(0U, concurrency_probe::count(owner));
    return (1);
}

// TQ-L13
FT_TEST(test_threading_tq_l13)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_thread_safe_queue::initialize",
        "ft_thread_safe_queue::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (concurrency_probe::retained(owner)); }));
    return (1);
}

// TH-CU-01
FT_TEST(test_threading_concurrency_01)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_barrier::arrive_and_wait",
        "ft_barrier::arrive_and_wait", [&]() { (void)owner.arrive_and_wait(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-CU-02
FT_TEST(test_threading_concurrency_02)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    const auto initial = concurrency_probe::generation(owner);
    FT_ASSERT_EQ(FT_ERR_TERMINATED, owner.arrive_and_wait(token));
    FT_ASSERT_EQ(initial, concurrency_probe::generation(owner));
    FT_ASSERT_EQ(0U, concurrency_probe::waiting(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.arrive_and_wait());
    FT_ASSERT_EQ(initial + 1U, concurrency_probe::generation(owner));
    return (1);
}

// TH-CU-20
FT_TEST(test_threading_concurrency_20)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_once::has_run",
        "ft_once::has_run", [&]() { (void)owner.has_run(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}
