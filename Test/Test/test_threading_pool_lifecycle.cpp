#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_pool_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_math_lock_trace.hpp"
#include <thread>
#include <chrono>

// TP-G01
FT_TEST(test_threading_tp_g01)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_thread_pool::initialize",
        "ft_thread_pool::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (pool_probe::config(owner, 0U, 0U)); }));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, pool_probe::pending(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 0U));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    return (1);
}

// TP-G02a
FT_TEST(test_threading_tp_g02a)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G02b
FT_TEST(test_threading_tp_g02b)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TP-G02c
FT_TEST(test_threading_tp_g02c)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(2U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G05
FT_TEST(test_threading_tp_g05)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(1U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto *original = pool_probe::work(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(pool_probe::work(owner) == original && pool_probe::config(owner, 1U, 3U));
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G06
FT_TEST(test_threading_tp_g06)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool source(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G09
FT_TEST(test_threading_tp_g09)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool source(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, pool_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(2U, ran.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

// TP-G11
FT_TEST(test_threading_tp_g11)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.submit([&]() { ++ran; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, ran.load());
    return (1);
}

// TP-G12a
FT_TEST(test_threading_tp_g12a)
{
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *original = pool_probe::safety(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe() && original == pool_probe::safety(owner));
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired && !original->lockState());
    return (1);
}

// TP-G12b
FT_TEST(test_threading_tp_g12b)
{
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe() && !pool_probe::safety(owner));
    return (1);
}

// TP-G13b
FT_TEST(test_threading_tp_g13b)
{
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// TP-G14a
FT_TEST(test_threading_tp_g14a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.submit([]() {});
    FT_ASSERT(heap.control.denied_size > 0U);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NO_MEMORY), owner.get_error_str());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    return (1);
}

// TP-G14b
FT_TEST(test_threading_tp_g14b)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TP-G18a
FT_TEST(test_threading_tp_g18a)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_pool::submit",
        "ft_thread_pool::submit", [&]() { owner.submit([&]() { ++ran; }, token); },
        [&]() { return (ran.load() == 0U); }));
    return (1);
}

// TP-G18b
FT_TEST(test_threading_tp_g18b)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_pool::submit",
        "ft_thread_pool::submit", [&]() { owner.submit([&]() { ++ran; }, token); },
        [&]() { return (ran.load() == 0U); }));
    return (1);
}

// TP-G19a
FT_TEST(test_threading_tp_g19a)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_pool::submit",
        "ft_thread_pool::submit", [&]() { owner.submit([&]() { ++ran; }, token); },
        [&]() { return (ran.load() == 0U); }));
    return (1);
}

// TP-G19b
FT_TEST(test_threading_tp_g19b)
{
    std::atomic<uint32_t> ran{0};
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread_pool::submit",
        "ft_thread_pool::submit", [&]() { owner.submit([&]() { ++ran; }, token); },
        [&]() { return (ran.load() == 0U); }));
    return (1);
}

// TP-G29
FT_TEST(test_threading_tp_g29)
{
    ft_thread_pool owner(0U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_thread_pool::initialize",
        "ft_thread_pool::initialize", [&]() { (void)owner.initialize(2U, 7U); },
        [&]() { return (pool_probe::config(owner, 0U, 3U)); }));
    return (1);
}

// TPO-L01
FT_TEST(test_threading_tpo_l01)
{
    ft_thread_pool owner(1U, 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread_pool::move",
        "ft_thread_pool::move", [&]() { (void)owner.move(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TP-G30
FT_TEST(test_threading_tp_g30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// TP-G31
FT_TEST(test_threading_tp_g31)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_pool owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
