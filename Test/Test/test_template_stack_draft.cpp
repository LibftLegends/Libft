#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/stack.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <cstring>

// STK-L03
FT_TEST(test_template_stk_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STK-L05
FT_TEST(test_template_stk_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STK-L06
FT_TEST(test_template_stk_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_stack<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(node_sample(44));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STK-L07
FT_TEST(test_template_stk_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_stack<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(23, owner.pop().value);
        FT_ASSERT_EQ(1U, heap.control.allocation_slots);
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STK-L08
FT_TEST(test_template_stk_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_stack<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(node_sample(23));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STK-L09
FT_TEST(test_template_stk_l09)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    {
        ft_stack<node_sample> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// STK-L12
FT_TEST(test_template_stk_l12)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-L13
FT_TEST(test_template_stk_l13)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// STK-L14
FT_TEST(test_template_stk_l14)
{
    ft_stack<node_sample> owner;
    ft_stack<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// STK-L15
FT_TEST(test_template_stk_l15)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_stack<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// STK-L16
FT_TEST(test_template_stk_l16)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    ft_stack<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// STK-L17
FT_TEST(test_template_stk_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_stack<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push(node_sample(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto ptr = &source.top();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(ptr == &owner.top());
    FT_ASSERT_EQ(73, owner.pop().value);
    return (1);
}

// STK-L18
FT_TEST(test_template_stk_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_stack<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push(node_sample(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto ptr = &source.top();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(ptr == &owner.top());
    FT_ASSERT_EQ(73, owner.pop().value);
    return (1);
}

// STK-L19
FT_TEST(test_template_stk_l19)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// STK-L20
FT_TEST(test_template_stk_l20)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// STK-O01
FT_TEST(test_template_stk_o01)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.pop());
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// STK-O02
FT_TEST(test_template_stk_o02)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.top();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// STK-O03
FT_TEST(test_template_stk_o03)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    (void)view.top();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// STK-O04
FT_TEST(test_template_stk_o04)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(&view.top() == &owner.top());
    FT_ASSERT_EQ(44, view.top().value);
    return (1);
}

// STK-O05
FT_TEST(test_template_stk_o05)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(66));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(66, owner.pop().value);
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O07
FT_TEST(test_template_stk_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O24
FT_TEST(test_template_stk_o24)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop();
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_EMPTY), owner.get_error_str()));
    return (1);
}

// STK-O06
FT_TEST(test_template_stk_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(66));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(66, owner.pop().value);
    FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O08
FT_TEST(test_template_stk_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O09
FT_TEST(test_template_stk_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O10
FT_TEST(test_template_stk_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O11
FT_TEST(test_template_stk_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O12
FT_TEST(test_template_stk_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    node_sample input(71);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.top());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(71, owner.pop().value);
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O13
FT_TEST(test_template_stk_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push(input);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O14
FT_TEST(test_template_stk_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    node_sample input(71);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push(ft_move(input));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(71, input.value);
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O15
FT_TEST(test_template_stk_o15)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.pop().value);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O16
FT_TEST(test_template_stk_o16)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(&owner.top() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O17
FT_TEST(test_template_stk_o17)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(&view.top() != first);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O18
FT_TEST(test_template_stk_o18)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O19
FT_TEST(test_template_stk_o19)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O20
FT_TEST(test_template_stk_o20)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O21
FT_TEST(test_template_stk_o21)
{
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(node_sample(44));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.top());
    FT_ASSERT_EQ(44, owner.pop().value);
    FT_ASSERT_EQ(23, owner.pop().value);
    FT_ASSERT(owner.empty());
    return (1);
}

// STK-O22
FT_TEST(test_template_stk_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    owner.push(node_sample(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(23, owner.pop().value);
    return (1);
}

// STK-O23
FT_TEST(test_template_stk_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_stack<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
