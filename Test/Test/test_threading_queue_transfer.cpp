#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_concurrency_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include <thread>
#include <atomic>
#include <chrono>

#include "test_isolated_case.hpp"

namespace
{
struct checked_item
{
    static inline thread_local uint32_t fault = 0;
    static inline thread_local uint32_t throws = 0;
    int32_t value;

    static void attempt(uint32_t operation)
    {
        if (fault == operation)
        {
            fault = 0;
            ++throws;
            throw std::bad_alloc();
        }
    }

    explicit checked_item(int32_t id) : value(id) {}
    checked_item(const checked_item &other) : value(other.value) { attempt(1); }
    checked_item(checked_item &&other) : value(other.value)
    {
        attempt(2);
        other.value = -1;
    }
    checked_item &operator=(checked_item &&other)
    {
        attempt(3);
        value = other.value;
        other.value = -1;
        return (*this);
    }
};

struct item_reset
{
    item_reset() { checked_item::throws = 0; }
    ~item_reset() { checked_item::fault = 0; }
};

struct queued_capture
{
    uint32_t *released;
    explicit queued_capture(uint32_t *result) : released(result) {}
    ~queued_capture() { ++*released; }
};
}

// A throwing assignment in a noexcept pop must not terminate the main runner.
int32_t queuepop_child(int32_t id)
{
    ft_cancellation_source source;
    if (source.initialize() != FT_ERR_SUCCESS)
        return (1);
    const auto token = source.get_token();
    ft_thread_safe_queue<checked_item> owner;
    if (owner.initialize() != FT_ERR_SUCCESS || owner.push(checked_item(73)) != FT_ERR_SUCCESS)
        return (2);
    auto pop = [&](checked_item *output) {
        if (id == 13)
            return (owner.try_pop(output));
        if (id == 14)
            return (owner.blocking_pop(output));
        if (id == 15)
            return (owner.blocking_pop_for(output, 1000U));
        return (owner.blocking_pop(output, token));
    };
    checked_item output(-9);
    checked_item::fault = 3;
    if (pop(&output) != FT_ERR_NO_MEMORY || checked_item::throws != 1
        || output.value != -9 || owner.size() != 1U)
        return (3);
    if (pop(&output) != FT_ERR_SUCCESS || output.value != 73 || !owner.empty())
        return (4);
    return (0);
}

// TH-CU-11
FT_TEST(test_threading_concurrency_11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-CU-12
FT_TEST(test_threading_concurrency_12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(73));
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// TH-CU-13
FT_TEST(test_threading_concurrency_13)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_queuepop));
    return (1);
}

// TH-CU-14
FT_TEST(test_threading_concurrency_14)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_queuepop));
    return (1);
}

// TH-CU-15
FT_TEST(test_threading_concurrency_15)
{
    FT_ASSERT_EQ(0, run_isolated_case(15, isolated_queuepop));
    return (1);
}

// TH-CU-16
FT_TEST(test_threading_concurrency_16)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_queuepop));
    return (1);
}

// TH-CU-17
FT_TEST(test_threading_concurrency_17)
{
    item_reset reset;
    ft_thread_safe_queue<checked_item> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(checked_item(17)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(checked_item(73)));
    checked_item output(-9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(17, output.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(73, output.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// TQ-O11
FT_TEST(test_threading_tq_o11)
{
    item_reset reset;
    ft_thread_safe_queue<checked_item> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(checked_item(17)));
    const checked_item item(73);
    checked_item::fault = 1;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.push(item));
    FT_ASSERT_EQ(1U, checked_item::throws);
    FT_ASSERT_EQ(73, item.value);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(item));
    checked_item output(-9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(17, output.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(73, output.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// TQ-O12
FT_TEST(test_threading_tq_o12)
{
    item_reset reset;
    ft_thread_safe_queue<checked_item> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(checked_item(17)));
    checked_item item(73);
    checked_item::fault = 2;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.push(ft_move(item)));
    FT_ASSERT_EQ(1U, checked_item::throws);
    FT_ASSERT_EQ(73, item.value);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(ft_move(item)));
    checked_item output(-9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(17, output.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
    FT_ASSERT_EQ(73, output.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// TQ-O13
FT_TEST(test_threading_tq_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(0));
    int32_t next = 1;
    int32_t status = FT_ERR_SUCCESS;
    const auto prior = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    while (next < 4096)
    {
        const int32_t item = next;
        status = owner.push(item);
        if (status != FT_ERR_SUCCESS)
            break ;
        ++next;
    }
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(prior + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= sizeof(int32_t));
    FT_ASSERT_EQ(static_cast<ft_size_t>(next), owner.size());
    const int32_t item = next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(item));
    int32_t index = 0;
    while (index <= next)
    {
        int32_t output = -1;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
        FT_ASSERT_EQ(index, output);
        ++index;
    }
    FT_ASSERT(owner.empty());
    return (1);
}

// TQ-O14
FT_TEST(test_threading_tq_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(0));
    int32_t next = 1;
    int32_t status = FT_ERR_SUCCESS;
    const auto prior = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    while (next < 4096)
    {
        int32_t item = next;
        status = owner.push(ft_move(item));
        if (status != FT_ERR_SUCCESS)
            break ;
        ++next;
    }
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(prior + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= sizeof(int32_t));
    FT_ASSERT_EQ(static_cast<ft_size_t>(next), owner.size());
    int32_t item = next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(ft_move(item)));
    int32_t index = 0;
    while (index <= next)
    {
        int32_t output = -1;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&output));
        FT_ASSERT_EQ(index, output);
        ++index;
    }
    FT_ASSERT(owner.empty());
    return (1);
}

// TQ-L16
FT_TEST(test_threading_tq_l16)
{
    uint32_t released = 0;
    {
        ft_thread_safe_queue<std::shared_ptr<queued_capture>> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(std::make_shared<queued_capture>(&released)));
        FT_ASSERT_EQ(0U, released);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(1U, released);
    return (1);
}

// TQ-L21
FT_TEST(test_threading_tq_l21)
{
    uint32_t released = 0;
    {
        ft_thread_safe_queue<std::shared_ptr<queued_capture>> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(std::make_shared<queued_capture>(&released)));
        FT_ASSERT_EQ(0U, released);
    }
    FT_ASSERT_EQ(1U, released);
    return (1);
}
