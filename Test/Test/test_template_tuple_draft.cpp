#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/tuple.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

// Compile with FT_TUPLE_CHECK=0 as the control, then 1..4 separately expecting rejection.
#ifdef FT_TUPLE_CHECK
void tuple_compile_check()
{
#if FT_TUPLE_CHECK == 4
    ft_tuple<int32_t, uint32_t> pair(1); // TUP-C04
    (void)pair;
#elif FT_TUPLE_CHECK == 3
    ft_tuple<int32_t, int32_t> pair(1, 2);
    (void)pair.get<int32_t>(); // TUP-C03
#else
    ft_tuple<int32_t, uint32_t> pair(1, 2U);
#if FT_TUPLE_CHECK == 1
    (void)pair.get<2>(); // TUP-C01
#elif FT_TUPLE_CHECK == 2
    (void)pair.get<double>(); // TUP-C02
#else
    (void)pair.get<1>();
    (void)pair.get<int32_t>();
#endif
#endif
}
#endif

namespace
{
using fields = ft_tuple<int32_t, uint32_t, int64_t>;
using tracked_fields = ft_tuple<node_sample, node_sample>;
using storage = std::tuple<node_sample, node_sample>;
}

// TUP-L03
FT_TEST(test_template_tup_l03)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get<0>());
    FT_ASSERT_EQ(0U, owner.get<1>());
    FT_ASSERT_EQ(0, owner.get<2>());
    return (1);
}

// TUP-L04
FT_TEST(test_template_tup_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TUP-L05
FT_TEST(test_template_tup_l05)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get<0>());
    FT_ASSERT_EQ(0U, owner.get<1>());
    FT_ASSERT_EQ(0, owner.get<2>());
    return (1);
}

// TUP-L06
FT_TEST(test_template_tup_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(sizeof(storage), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    return (1);
}

// TUP-L07
FT_TEST(test_template_tup_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(sizeof(storage), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, owner.get<0>().value);
    FT_ASSERT_EQ(0, owner.get<1>().value);
    return (1);
}

// TUP-L08
FT_TEST(test_template_tup_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.destroy());
    node_sample a(3);
    node_sample b(4);
    const auto copies = node_sample::copies;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    tracked_fields owner(a, b);
    FT_ASSERT_EQ(sizeof(storage), heap.control.denied_size);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// TUP-L09
FT_TEST(test_template_tup_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TUP-L10
FT_TEST(test_template_tup_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = node_sample::drops;
    {
        tracked_fields owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TUP-L11
FT_TEST(test_template_tup_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = node_sample::drops;
    {
        tracked_fields owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TUP-L12
FT_TEST(test_template_tup_l12)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.reset();
    (void)owner.get<0>();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    {
        fields fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// TUP-L14
FT_TEST(test_template_tup_l14)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-L15
FT_TEST(test_template_tup_l15)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-L16
FT_TEST(test_template_tup_l16)
{
    fields owner;
    fields source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// TUP-L17
FT_TEST(test_template_tup_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    tracked_fields source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TUP-L18
FT_TEST(test_template_tup_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    tracked_fields source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto a = &source.get<0>();
    const auto b = &source.get<1>();
    const auto moves = node_sample::moves;
    const auto copies = node_sample::copies;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(a == &owner.get<0>() && b == &owner.get<1>());
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    return (1);
}

// TUP-L19
FT_TEST(test_template_tup_l19)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// TUP-L20
FT_TEST(test_template_tup_l20)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TUP-L21
FT_TEST(test_template_tup_l21)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get<0>());
    FT_ASSERT_EQ(0U, owner.get<1>());
    FT_ASSERT_EQ(0, owner.get<2>());
    owner.get<1>() = 4U;
    FT_ASSERT_EQ(4U, owner.get<1>());
    return (1);
}

// TUP-O01
FT_TEST(test_template_tup_o01)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto &view = owner;
    FT_ASSERT(&view.get<0>() == &owner.get<0>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O02
FT_TEST(test_template_tup_o02)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto &view = owner;
    FT_ASSERT(&view.get<1>() == &owner.get<1>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O03
FT_TEST(test_template_tup_o03)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto &view = owner;
    FT_ASSERT(&view.get<2>() == &owner.get<2>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O04
FT_TEST(test_template_tup_o04)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto &view = owner;
    FT_ASSERT(&view.get<int64_t>() == &owner.get<2>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O05
FT_TEST(test_template_tup_o05)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT(&owner.get<int32_t>() == &owner.get<0>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O06
FT_TEST(test_template_tup_o06)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT(&owner.get<uint32_t>() == &owner.get<1>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TUP-O07
FT_TEST(test_template_tup_o07)
{
    ft_tuple<int32_t, int32_t> owner(5, 6);
    const auto &view = owner;
    FT_ASSERT_EQ(5, view.get<0>());
    FT_ASSERT_EQ(6, view.get<1>());
    return (1);
}

// TUP-O08
FT_TEST(test_template_tup_o08)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.reset();
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired);
    return (1);
}

// TUP-O09
FT_TEST(test_template_tup_o09)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    owner.reset();
    const auto &view = owner;
    FT_ASSERT_EQ(0, view.get<0>());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// TUP-O10
FT_TEST(test_template_tup_o10)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    owner.reset();
    FT_ASSERT_EQ(0, owner.get<int32_t>());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// TUP-O11
FT_TEST(test_template_tup_o11)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    owner.reset();
    const auto &view = owner;
    FT_ASSERT_EQ(0, view.get<int32_t>());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// TUP-O12
FT_TEST(test_template_tup_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tracked_fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    (void)owner.get<0>();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// TUP-O13
FT_TEST(test_template_tup_o13)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(first != &owner.get<0>());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O14
FT_TEST(test_template_tup_o14)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(first != &view.get<0>());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O15
FT_TEST(test_template_tup_o15)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(first != &owner.get<int32_t>());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O16
FT_TEST(test_template_tup_o16)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        FT_ASSERT(first != &view.get<int32_t>());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O17
FT_TEST(test_template_tup_o17)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    const auto first = &owner.get<0>();
    const auto last = &owner.get<2>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.reset();

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(first == &owner.get<0>() && last == &owner.get<2>());
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O18
FT_TEST(test_template_tup_o18)
{
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!acquired);
    return (1);
}

// TUP-O19
FT_TEST(test_template_tup_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(25, owner.get<0>());
    FT_ASSERT_EQ(91U, owner.get<1>());
    FT_ASSERT_EQ(-44, owner.get<2>());
    return (1);
}

// TUP-O20
FT_TEST(test_template_tup_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fields owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get<0>() = 25;
    owner.get<1>() = 91U;
    owner.get<2>() = -44;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
