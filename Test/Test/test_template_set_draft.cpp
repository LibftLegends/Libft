#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/set.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

namespace
{
bool operator<(const node_sample &left, const node_sample &right)
{
    return (left.value < right.value);
}
}

// SET-L03
FT_TEST(test_template_set_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// SET-L05
FT_TEST(test_template_set_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// SET-L06
FT_TEST(test_template_set_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_set<node_sample> owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.insert(node_sample(1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// SET-L07
FT_TEST(test_template_set_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_set<node_sample> owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.insert(node_sample(1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// SET-L08
FT_TEST(test_template_set_l08)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.find(node_sample(4));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    {
        ft_set<node_sample> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// SET-L10
FT_TEST(test_template_set_l10)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    return (1);
}

// SET-L11
FT_TEST(test_template_set_l11)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-L12
FT_TEST(test_template_set_l12)
{
    ft_set<node_sample> owner(2U);
    ft_set<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-L13
FT_TEST(test_template_set_l13)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_set<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-L14
FT_TEST(test_template_set_l14)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_set<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-L15
FT_TEST(test_template_set_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_set<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto first = source.find(node_sample(1));
    FT_ASSERT(first);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    return (1);
}

// SET-L16
FT_TEST(test_template_set_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(2U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    (void)owner.get_error();
    return (1);
}

// SET-L17
FT_TEST(test_template_set_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(2U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    (void)owner.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-L18
FT_TEST(test_template_set_l18)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// SET-L19
FT_TEST(test_template_set_l19)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// SET-O01
FT_TEST(test_template_set_o01)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto &view = owner;
    FT_ASSERT(view.find(node_sample(1)) == first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SET-O02
FT_TEST(test_template_set_o02)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(!view.find(node_sample(9)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// SET-O03
FT_TEST(test_template_set_o03)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(!owner.find(node_sample(9)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// SET-O04
FT_TEST(test_template_set_o04)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SET-O05
FT_TEST(test_template_set_o05)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(!owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SET-O06
FT_TEST(test_template_set_o06)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-O07
FT_TEST(test_template_set_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    owner.clear();
    owner.insert(node_sample(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.find(node_sample(3)));
    return (1);
}

// SET-O08
FT_TEST(test_template_set_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-O09
FT_TEST(test_template_set_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(owner.empty());
    return (1);
}

// SET-O10
FT_TEST(test_template_set_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(4U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O11
FT_TEST(test_template_set_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(4U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O12
FT_TEST(test_template_set_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(4U * sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    owner.insert(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT(owner.find(node_sample(1)));
    FT_ASSERT(owner.find(node_sample(2)));
    FT_ASSERT(owner.find(node_sample(3)));
    return (1);
}

// SET-O13
FT_TEST(test_template_set_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(2);
    const auto attempts = heap.control.allocation_attempts;
    owner.insert(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O14
FT_TEST(test_template_set_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(2);
    const auto attempts = heap.control.allocation_attempts;
    owner.insert(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O15
FT_TEST(test_template_set_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.insert(input);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O16
FT_TEST(test_template_set_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    node_sample input(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.insert(ft_move(input));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(3, input.value);
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O17
FT_TEST(test_template_set_o17)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.find(node_sample(1)));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O18
FT_TEST(test_template_set_o18)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(!view.find(node_sample(1)));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O19
FT_TEST(test_template_set_o19)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.remove(node_sample(1));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O20
FT_TEST(test_template_set_o20)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O21
FT_TEST(test_template_set_o21)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O22
FT_TEST(test_template_set_o22)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O23
FT_TEST(test_template_set_o23)
{
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(node_sample(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto first = owner.find(node_sample(1));
    FT_ASSERT(first);
    const auto second = owner.find(node_sample(2));
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == owner.find(node_sample(1)));
    FT_ASSERT_EQ(1, first->value);
    FT_ASSERT(second == owner.find(node_sample(2)));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// SET-O24
FT_TEST(test_template_set_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// SET-O25
FT_TEST(test_template_set_o25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_set<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(node_sample(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
