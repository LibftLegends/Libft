#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/queue.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

// QUE-L01
FT_TEST(test_template_que_l01)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-L02
FT_TEST(test_template_que_l02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// QUE-L03
FT_TEST(test_template_que_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// QUE-L04
FT_TEST(test_template_que_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_queue<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.enqueue(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// QUE-L05
FT_TEST(test_template_que_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_queue<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.enqueue(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(23, owner.dequeue().value);
        FT_ASSERT_EQ(1U, heap.control.allocation_slots);
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// QUE-L06
FT_TEST(test_template_que_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_queue<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.enqueue(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// QUE-L08
FT_TEST(test_template_que_l08)
{
    ft_queue<node_sample> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_queue::move",
        "ft_queue::move", [&]() { (void)owner.move(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// QUE-L09
FT_TEST(test_template_que_l09)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-L10
FT_TEST(test_template_que_l10)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// QUE-L11
FT_TEST(test_template_que_l11)
{
    ft_queue<node_sample> owner;
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// QUE-L12
FT_TEST(test_template_que_l12)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// QUE-L13
FT_TEST(test_template_que_l13)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// QUE-L14
FT_TEST(test_template_que_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.enqueue(node_sample(67));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto ptr = &source.front();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(ptr == &owner.front());
    FT_ASSERT_EQ(67, owner.front().value);
    return (1);
}

// QUE-L15
FT_TEST(test_template_que_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.enqueue(node_sample(67));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto ptr = &source.front();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(ptr == &owner.front());
    FT_ASSERT_EQ(67, owner.front().value);
    return (1);
}

// QUE-L16
FT_TEST(test_template_que_l16)
{
    ft_queue<node_sample> owner;
    ft_queue<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O01
FT_TEST(test_template_que_o01)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.dequeue());
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// QUE-O02
FT_TEST(test_template_que_o02)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// QUE-O03
FT_TEST(test_template_que_o03)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    (void)view.front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// QUE-O04
FT_TEST(test_template_que_o04)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(&view.front() == &owner.front());
    return (1);
}

// QUE-O05
FT_TEST(test_template_que_o05)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto proxy = owner.front_proxy();
    FT_ASSERT(proxy.is_valid());
    FT_ASSERT(proxy.operator->() == &owner.front());
    return (1);
}

// QUE-O06
FT_TEST(test_template_que_o06)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto proxy = owner.front_proxy();
    FT_ASSERT(proxy.is_valid());
    FT_ASSERT(&*proxy == &owner.front());
    return (1);
}

// QUE-O07
FT_TEST(test_template_que_o07)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto proxy = owner.front_proxy();
    FT_ASSERT(proxy.is_valid());
    node_sample value = proxy;
    value.value = 16;
    FT_ASSERT_EQ(16, value.value);
    FT_ASSERT_EQ(23, owner.front().value);
    return (1);
}

// QUE-O08
FT_TEST(test_template_que_o08)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = owner.front_proxy();
    FT_ASSERT(!proxy.is_valid());
    FT_ASSERT_EQ(FT_ERR_EMPTY, proxy.get_error());
    return (1);
}

// QUE-O09
FT_TEST(test_template_que_o09)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = owner.front_proxy();
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(!proxy.operator->());
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// QUE-O10
FT_TEST(test_template_que_o10)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = owner.front_proxy();
    int32_t value = proxy;
    FT_ASSERT_EQ(0, value);
    return (1);
}

// QUE-O11
FT_TEST(test_template_que_o11)
{
    ft_queue<int32_t>::value_proxy proxy;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
    FT_ASSERT(!proxy.operator->());
    return (1);
}

// QUE-O12
FT_TEST(test_template_que_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O13
FT_TEST(test_template_que_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O14
FT_TEST(test_template_que_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.enqueue(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O15
FT_TEST(test_template_que_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.enqueue(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O16
FT_TEST(test_template_que_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.enqueue(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O17
FT_TEST(test_template_que_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.enqueue(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O18
FT_TEST(test_template_que_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.enqueue(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    owner.enqueue(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT_EQ(71, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O19
FT_TEST(test_template_que_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.enqueue(input);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O20
FT_TEST(test_template_que_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.enqueue(ft_move(input));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O21
FT_TEST(test_template_que_o21)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.dequeue().value);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O22
FT_TEST(test_template_que_o22)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(&owner.front() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O23
FT_TEST(test_template_que_o23)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(&view.front() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O24
FT_TEST(test_template_que_o24)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        auto result = owner.front_proxy();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.get_error());
        FT_ASSERT(!result.is_valid());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O25
FT_TEST(test_template_que_o25)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O26
FT_TEST(test_template_que_o26)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O27
FT_TEST(test_template_que_o27)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O28
FT_TEST(test_template_que_o28)
{
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enqueue(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.enqueue(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT_EQ(23, owner.dequeue().value);
    FT_ASSERT_EQ(44, owner.dequeue().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// QUE-O29
FT_TEST(test_template_que_o29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// QUE-O30
FT_TEST(test_template_que_o30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_queue<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
