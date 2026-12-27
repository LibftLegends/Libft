#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cerrno>

// BQ-02
FT_TEST(test_threading_bq_02)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_blocking_queue::initialize",
        "ft_blocking_queue::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._storage.size() == 1U && !owner._shutdown); }));
    return (1);
}

// BQ-03
FT_TEST(test_threading_bq_03)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner._shutdown);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// BQ-04
FT_TEST(test_threading_bq_04)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// BQ-05
FT_TEST(test_threading_bq_05)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// BQ-08
FT_TEST(test_threading_bq_08)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    const auto *first = owner._state_mutex;
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(first && owner.is_thread_safe() && first == owner._state_mutex);
    return (1);
}

// BQ-10
FT_TEST(test_threading_bq_10)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe() && !owner._condition.is_thread_safe());
    return (1);
}

// BQ-12
FT_TEST(test_threading_bq_12)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    bool acquired = false;
    FT_ASSERT_EQ(0, owner.lock(&acquired));
    owner.unlock(false);
    const auto preserved = owner._state_mutex->is_owned_by_thread(pt_thread_self());
    owner.unlock(acquired);
    FT_ASSERT(acquired && preserved);
    FT_ASSERT(!owner._state_mutex->is_owned_by_thread(pt_thread_self()));
    return (1);
}

// BQ-13
FT_TEST(test_threading_bq_13)
{
    ft_blocking_queue<int32_t> owner;
    int32_t input = 73;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::push",
        "ft_blocking_queue::push", [&]() { (void)owner.push(ft_move(input)); },
        [&]() { return (input == 73); }));
    return (1);
}

// BQ-16
FT_TEST(test_threading_bq_16)
{
    ft_blocking_queue<int32_t> owner;
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::pop",
        "ft_blocking_queue::pop", [&]() { (void)owner.pop(output); },
        [&]() { return (output == -9); }));
    return (1);
}

// BQ-35
FT_TEST(test_threading_bq_35)
{
    ft_blocking_queue<int32_t> owner;
    std::atomic<bool> running{true};
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::wait_pop",
        "ft_blocking_queue::wait_pop", [&]() { (void)owner.wait_pop(output, running); },
        [&]() { return (output == -9); }));
    return (1);
}

// BQ-24
FT_TEST(test_threading_bq_24)
{
    ft_blocking_queue<int32_t> owner;
    const auto before = owner._shutdown;
    owner.shutdown();
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(before, owner._shutdown);
    FT_ASSERT_EQ(false, owner._shutdown);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-03
FT_TEST(test_threading_th_bq_03)
{
    ft_blocking_queue<int32_t> owner;
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::lock",
        "ft_blocking_queue::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!acquired && !owner._state_mutex); }));
    return (1);
}

// TH-BQ-05
FT_TEST(test_threading_th_bq_05)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::unlock",
        "ft_blocking_queue::unlock", [&]() { owner.unlock(false); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-BQ-07
FT_TEST(test_threading_th_bq_07)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::enable_thread_safety",
        "ft_blocking_queue::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !owner._condition.is_thread_safe()); }));
    return (1);
}

// TH-BQ-09
FT_TEST(test_threading_th_bq_09)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex && !owner._condition.is_thread_safe());
    return (1);
}

// TH-BQ-23
FT_TEST(test_threading_th_bq_23)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_blocking_queue::is_thread_safe",
        "ft_blocking_queue::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BQ-14
FT_TEST(test_threading_bq_14)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t input = 73;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::push",
        "ft_blocking_queue::push", [&]() { (void)owner.push(ft_move(input)); },
        [&]() { return (input == 73); }));
    return (1);
}

// BQ-17
FT_TEST(test_threading_bq_17)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::pop",
        "ft_blocking_queue::pop", [&]() { (void)owner.pop(output); },
        [&]() { return (output == -9); }));
    return (1);
}

// BQ-36
FT_TEST(test_threading_bq_36)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    std::atomic<bool> running{true};
    int32_t output = -9;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::wait_pop",
        "ft_blocking_queue::wait_pop", [&]() { (void)owner.wait_pop(output, running); },
        [&]() { return (output == -9); }));
    return (1);
}

// BQ-25
FT_TEST(test_threading_bq_25)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto before = owner._shutdown;
    owner.shutdown();
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(before, owner._shutdown);
    FT_ASSERT_EQ(true, owner._shutdown);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-04
FT_TEST(test_threading_th_bq_04)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::lock",
        "ft_blocking_queue::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!acquired && !owner._state_mutex); }));
    return (1);
}

// TH-BQ-06
FT_TEST(test_threading_th_bq_06)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::unlock",
        "ft_blocking_queue::unlock", [&]() { owner.unlock(false); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-BQ-08
FT_TEST(test_threading_th_bq_08)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::enable_thread_safety",
        "ft_blocking_queue::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !owner._condition.is_thread_safe()); }));
    return (1);
}

// TH-BQ-10
FT_TEST(test_threading_th_bq_10)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex && !owner._condition.is_thread_safe());
    return (1);
}

// TH-BQ-24
FT_TEST(test_threading_th_bq_24)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_blocking_queue::is_thread_safe",
        "ft_blocking_queue::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BQ-15
FT_TEST(test_threading_bq_15)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(19));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(42));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(19, output);
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(42, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// BQ-18
FT_TEST(test_threading_bq_18)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t output = -9;
    FT_ASSERT(!owner.pop(output));
    FT_ASSERT_EQ(-9, output);
    return (1);
}

// BQ-20
FT_TEST(test_threading_bq_20)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    std::atomic<bool> running{true};
    int32_t output = -9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    const auto prior = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = EAGAIN;
    const auto popped = owner.wait_pop(output, running);
    const auto pending = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = prior;
    FT_ASSERT_EQ(EAGAIN, pending);
    FT_ASSERT_EQ(0U, owner._waiting_workers.load());
    FT_ASSERT(popped);
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// BQ-21
FT_TEST(test_threading_bq_21)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    std::atomic<bool> running{false};
    int32_t output = -9;
    const auto prior = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = EAGAIN;
    const auto popped = owner.wait_pop(output, running);
    const auto pending = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = prior;
    FT_ASSERT_EQ(EAGAIN, pending);
    FT_ASSERT_EQ(0U, owner._waiting_workers.load());
    FT_ASSERT(!popped);
    FT_ASSERT_EQ(-9, output);
    return (1);
}

// BQ-26
FT_TEST(test_threading_bq_26)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    std::atomic<bool> running{true};
    int32_t output = -9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    owner.shutdown();
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// BQ-31
FT_TEST(test_threading_bq_31)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    std::atomic<bool> running{true};
    int32_t output = -9;
    const auto prior = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = EAGAIN;
    const auto popped = owner.wait_pop(output, running);
    const auto pending = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = prior;
    FT_ASSERT_EQ(0, pending);
    FT_ASSERT_EQ(0U, owner._waiting_workers.load());
    FT_ASSERT(!popped && !owner._mutex.lockState());
    FT_ASSERT_EQ(-9, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-20
FT_TEST(test_threading_th_bq_20)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    std::atomic<bool> running{true};
    int32_t output = -9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(19));
    owner.shutdown();
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(19, output);
    const auto prior = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = EAGAIN;
    const auto popped = owner.wait_pop(output, running);
    const auto pending = pt_cond_init_override_error_for_test;
    pt_cond_init_override_error_for_test = prior;
    FT_ASSERT_EQ(EAGAIN, pending);
    FT_ASSERT_EQ(0U, owner._waiting_workers.load());
    FT_ASSERT(!popped);
    FT_ASSERT_EQ(19, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}
