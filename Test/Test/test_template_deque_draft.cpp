#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/deque.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <cstring>

// DEQ-L03
FT_TEST(test_template_deq_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L05
FT_TEST(test_template_deq_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L06
FT_TEST(test_template_deq_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L07
FT_TEST(test_template_deq_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_deque<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push_back(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push_back(node_sample(44));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L08
FT_TEST(test_template_deq_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_deque<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push_back(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(23, owner.pop_front().value);
        FT_ASSERT_EQ(1U, heap.control.allocation_slots);
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L09
FT_TEST(test_template_deq_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_deque<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push_back(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DEQ-L10
FT_TEST(test_template_deq_l10)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop_front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    {
        ft_deque<node_sample> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-L12
FT_TEST(test_template_deq_l12)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-L13
FT_TEST(test_template_deq_l13)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// DEQ-L14
FT_TEST(test_template_deq_l14)
{
    ft_deque<node_sample> owner;
    ft_deque<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// DEQ-L15
FT_TEST(test_template_deq_l15)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_deque<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// DEQ-L16
FT_TEST(test_template_deq_l16)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    ft_deque<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// DEQ-L17
FT_TEST(test_template_deq_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_deque<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push_back(node_sample(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto ptr = &source.front();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(ptr == &owner.front());
    FT_ASSERT_EQ(73, owner.pop_front().value);
    return (1);
}

// DEQ-L18
FT_TEST(test_template_deq_l18)
{
    ft_deque<node_sample> owner;
    ft_deque<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O01
FT_TEST(test_template_deq_o01)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(&view.front() == &owner.front());
    FT_ASSERT_EQ(23, view.front().value);
    return (1);
}

// DEQ-O03
FT_TEST(test_template_deq_o03)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O04
FT_TEST(test_template_deq_o04)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    (void)view.front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O07
FT_TEST(test_template_deq_o07)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    (void)owner.back();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O09
FT_TEST(test_template_deq_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O02
FT_TEST(test_template_deq_o02)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(&view.back() == &owner.back());
    FT_ASSERT_EQ(44, view.back().value);
    return (1);
}

// DEQ-O05
FT_TEST(test_template_deq_o05)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.back();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O06
FT_TEST(test_template_deq_o06)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    (void)view.back();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O08
FT_TEST(test_template_deq_o08)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_back().value);
    FT_ASSERT(owner.empty());
    (void)owner.front();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// DEQ-O10
FT_TEST(test_template_deq_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(44, owner.pop_back().value);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(23, owner.pop_back().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O12
FT_TEST(test_template_deq_o12)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.clear();
    FT_ASSERT(owner.is_thread_safe());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired);
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    return (1);
}

// DEQ-O11
FT_TEST(test_template_deq_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(66));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O13
FT_TEST(test_template_deq_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_front(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O14
FT_TEST(test_template_deq_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_front(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O15
FT_TEST(test_template_deq_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_back(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O16
FT_TEST(test_template_deq_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_front(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O17
FT_TEST(test_template_deq_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_front(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O18
FT_TEST(test_template_deq_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_back(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O19
FT_TEST(test_template_deq_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_back(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O20
FT_TEST(test_template_deq_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push_back(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    owner.push_back(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT_EQ(71, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O21
FT_TEST(test_template_deq_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push_front(input);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O22
FT_TEST(test_template_deq_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push_front(ft_move(input));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O23
FT_TEST(test_template_deq_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push_back(input);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O24
FT_TEST(test_template_deq_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push_back(ft_move(input));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O25
FT_TEST(test_template_deq_o25)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.pop_front().value);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O26
FT_TEST(test_template_deq_o26)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.pop_back().value);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O27
FT_TEST(test_template_deq_o27)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(&owner.front() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O28
FT_TEST(test_template_deq_o28)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(&view.front() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O29
FT_TEST(test_template_deq_o29)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(&owner.back() != last);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O30
FT_TEST(test_template_deq_o30)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(&view.back() != last);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O31
FT_TEST(test_template_deq_o31)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O32
FT_TEST(test_template_deq_o32)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O33
FT_TEST(test_template_deq_o33)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O34
FT_TEST(test_template_deq_o34)
{
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push_back(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.front();
    const auto last = &owner.back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.front());
    FT_ASSERT(last == &owner.back());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    FT_ASSERT_EQ(44, owner.pop_front().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// DEQ-O35
FT_TEST(test_template_deq_o35)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    owner.push_back(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop_front().value);
    return (1);
}

// DEQ-O36
FT_TEST(test_template_deq_o36)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_deque<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
