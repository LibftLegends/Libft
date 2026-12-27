#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cerrno>

struct blocking_storage_probe
{
    static uint8_t state(const ft_queue<int32_t> &storage)
    {
        return (storage._initialised_state);
    }

    static ft_size_t node_size()
    {
        return (sizeof(ft_queue<int32_t>::QueueNode));
    }
};

namespace
{
struct queue_stages
{
    static inline thread_local queue_stages *active = ft_nullptr;
    ft_blocking_queue<int32_t> &owner;
    const void *first = ft_nullptr;
    const void *second = ft_nullptr;
    const void *optional;
    uint32_t attempts = 0;
    uint32_t fail_at = 0;
    uint32_t sequence = 0;
    bool ready = false;
    bool fail_optional = false;
    bool fail_condition = false;
    decltype(pt_before_mutex_native_for_test) prior_native = pt_before_mutex_native_for_test;
    decltype(pt_after_mutex_destroy_for_test) prior_destroy = pt_after_mutex_destroy_for_test;
    decltype(pt_after_condition_disable_for_test) prior_disable = pt_after_condition_disable_for_test;

    explicit queue_stages(ft_blocking_queue<int32_t> &queue)
        : owner(queue), optional(queue._state_mutex)
    {
        active = this;
        pt_before_mutex_native_for_test = [](const void *mutex) {
            auto &probe = *active;
            ++probe.attempts;
            if (probe.attempts == 1)
                probe.first = mutex;
            if (probe.attempts == 2)
            {
                probe.second = mutex;
                probe.ready = mutex == probe.owner._condition._state_mutex
                    && probe.owner._mutex._native_mutex
                    && blocking_storage_probe::state(probe.owner._storage) == FT_CLASS_STATE_INITIALISED
                    && (!probe.owner._state_mutex || probe.owner._state_mutex->_native_mutex);
            }
            if (probe.attempts == probe.fail_at)
                pt_mutex_fail_native_allocation_for_test = true;
        };
        pt_after_mutex_destroy_for_test = [](const void *mutex) -> int32_t {
            auto &probe = *active;
            if (probe.fail_optional && mutex == probe.optional)
            {
                probe.sequence = probe.sequence * 10U + 1U;
                return (FT_ERR_INTERNAL);
            }
            if (probe.fail_condition && mutex == &probe.owner._mutex)
            {
                probe.sequence = probe.sequence * 10U + 3U;
                return (FT_ERR_SYS_MUTEX_UNLOCK_FAILED);
            }
            return (FT_ERR_SUCCESS);
        };
        pt_after_condition_disable_for_test = [](const void *condition) -> int32_t {
            auto &probe = *active;
            if (probe.fail_condition && condition == &probe.owner._condition)
            {
                probe.sequence = probe.sequence * 10U + 2U;
                return (FT_ERR_INTERNAL);
            }
            return (FT_ERR_SUCCESS);
        };
    }

    ~queue_stages()
    {
        pt_before_mutex_native_for_test = prior_native;
        pt_after_mutex_destroy_for_test = prior_destroy;
        pt_after_condition_disable_for_test = prior_disable;
        active = ft_nullptr;
    }
};
}

// BQ-27
FT_TEST(test_threading_bq_27)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.push(73));
    FT_ASSERT_EQ(blocking_storage_probe::node_size(), heap.control.denied_size);
    FT_ASSERT(owner._storage.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// BQ-28
FT_TEST(test_threading_bq_28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe() && owner._condition.is_thread_safe());
    return (1);
}

// BQ-29
FT_TEST(test_threading_bq_29)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    queue_stages stages(owner);
    stages.fail_at = 1U;
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(1U, stages.attempts);
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!owner._state_mutex && stages.first != &owner._mutex);
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe() && owner._condition.is_thread_safe());
    return (1);
}

// BQ-30
FT_TEST(test_threading_bq_30)
{
    ft_blocking_queue<int32_t> owner;
    queue_stages stages(owner);
    stages.fail_at = 1U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(1U, stages.attempts);
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT(stages.first == &owner._mutex && !owner._mutex._native_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// BQ-32
FT_TEST(test_threading_bq_32)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    queue_stages stages(owner);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, stages.attempts);
    FT_ASSERT(stages.first == &owner._mutex);
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex._native_mutex && !owner._state_mutex);
    FT_ASSERT(!owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, blocking_storage_probe::state(owner._storage));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-01
FT_TEST(test_threading_th_bq_01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    queue_stages stages(owner);
    const auto baseline = heap.control.allocation_slots;
    stages.fail_at = 2U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, stages.attempts);
    FT_ASSERT(stages.first == &owner._mutex);
    FT_ASSERT(stages.ready && stages.second && !pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex._native_mutex && !owner._state_mutex);
    FT_ASSERT(!owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, blocking_storage_probe::state(owner._storage));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// BQ-33
FT_TEST(test_threading_bq_33)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    queue_stages stages(owner);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, stages.attempts);
    FT_ASSERT(stages.first && stages.first != &owner._mutex);
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT(!owner._state_mutex && !owner._condition.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe() && owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-02
FT_TEST(test_threading_th_bq_02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    queue_stages stages(owner);
    const auto baseline = heap.control.allocation_slots;
    stages.fail_at = 2U;
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, stages.attempts);
    FT_ASSERT(stages.first && stages.first != &owner._mutex);
    FT_ASSERT(stages.ready && stages.second && !pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!owner._state_mutex && !owner._condition.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe() && owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-21
FT_TEST(test_threading_th_bq_21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    queue_stages stages(owner);
    stages.fail_optional = true;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.destroy());
    FT_ASSERT_EQ(1U, stages.sequence);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex._native_mutex && !owner._state_mutex);
    FT_ASSERT(!owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, blocking_storage_probe::state(owner._storage));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-BQ-22
FT_TEST(test_threading_th_bq_22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    queue_stages stages(owner);
    stages.fail_condition = true;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.destroy());
    FT_ASSERT_EQ(23U, stages.sequence);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex._native_mutex && !owner._state_mutex);
    FT_ASSERT(!owner._condition.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, blocking_storage_probe::state(owner._storage));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-BQ-11
FT_TEST(test_threading_th_bq_11)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    int32_t input = 73;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto status = owner.push(ft_move(input));
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(73, input);
    FT_ASSERT(owner._storage.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-12
FT_TEST(test_threading_th_bq_12)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    int32_t input = 73;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = &owner._mutex;
    const auto status = owner.push(ft_move(input));
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(73, input);
    FT_ASSERT(owner._storage.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    return (1);
}

// TH-BQ-13
FT_TEST(test_threading_th_bq_13)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto status = owner.pop(output);
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(!status);
    FT_ASSERT_EQ(-9, output);
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// TH-BQ-14
FT_TEST(test_threading_th_bq_14)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = &owner._mutex;
    const auto status = owner.pop(output);
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(!status);
    FT_ASSERT_EQ(-9, output);
    FT_ASSERT(owner.pop(output));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// TH-BQ-15
FT_TEST(test_threading_th_bq_15)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    std::atomic<bool> running{true};
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = owner._state_mutex;
    const auto status = owner.wait_pop(output, running);
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(!status);
    FT_ASSERT_EQ(-9, output);
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}

// TH-BQ-16
FT_TEST(test_threading_th_bq_16)
{
    ft_blocking_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    int32_t output = -9;
    std::atomic<bool> running{true};
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = &owner._mutex;
    const auto status = owner.wait_pop(output, running);
    const auto consumed = pt_mutex_fail_lock_for_test == ft_nullptr;
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT(!status);
    FT_ASSERT_EQ(-9, output);
    FT_ASSERT(owner.wait_pop(output, running));
    FT_ASSERT_EQ(73, output);
    FT_ASSERT(owner._storage.empty());
    return (1);
}
