#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/iterator.hpp"
#include "test_parser_dom_fixture.hpp"

// ITR-G08U
FT_TEST(test_template_itr_g08u)
{
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    Iterator<int32_t> owner;
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// ITR-G09U
FT_TEST(test_template_itr_g09u)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// ITR-G08D
FT_TEST(test_template_itr_g08d)
{
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// ITR-G09D
FT_TEST(test_template_itr_g09d)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// ITR-L04
FT_TEST(test_template_itr_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ITR-L05
FT_TEST(test_template_itr_l05)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// ITR-L06
FT_TEST(test_template_itr_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ITR-L07
FT_TEST(test_template_itr_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    {
        Iterator<int32_t> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(7, values[0]);
    return (1);
}

// ITR-L08
FT_TEST(test_template_itr_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    {
        Iterator<int32_t> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(7, values[0]);
    return (1);
}

// ITR-L09
FT_TEST(test_template_itr_l09)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    {
        Iterator<int32_t> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// ITR-L11
FT_TEST(test_template_itr_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.operator->() == values);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// ITR-L12
FT_TEST(test_template_itr_l12)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-L13
FT_TEST(test_template_itr_l13)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// ITR-L14
FT_TEST(test_template_itr_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    Iterator<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// ITR-L15
FT_TEST(test_template_itr_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    Iterator<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.operator->() == values);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(!source.is_thread_safe());
    return (1);
}

// ITR-O01
FT_TEST(test_template_itr_o01)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(values));
    FT_ASSERT(!(owner != other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O02
FT_TEST(test_template_itr_o02)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(values + 1));
    FT_ASSERT(owner != other);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O03
FT_TEST(test_template_itr_o03)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    FT_ASSERT(!(owner != other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O04
FT_TEST(test_template_itr_o04)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values + 1));
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(values + 2));
    FT_ASSERT(owner != other);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O05
FT_TEST(test_template_itr_o05)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values + 1));
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(values + 2));
    ++owner;
    FT_ASSERT(!(owner != other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O06
FT_TEST(test_template_itr_o06)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT(owner.operator->() == values);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// ITR-O07
FT_TEST(test_template_itr_o07)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    auto proxy = *owner;
    FT_ASSERT(proxy.operator->() == values);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    return (1);
}

// ITR-O08
FT_TEST(test_template_itr_o08)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = *owner;
    FT_ASSERT(!proxy.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, proxy.get_error());
    return (1);
}

// ITR-O09
FT_TEST(test_template_itr_o09)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// ITR-O10
FT_TEST(test_template_itr_o10)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ++owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(!owner.operator->());
    return (1);
}

// ITR-O11
FT_TEST(test_template_itr_o11)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ++owner;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.operator->() == values);
    return (1);
}

// ITR-O12
FT_TEST(test_template_itr_o12)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        auto proxy = *owner;
        FT_ASSERT(!proxy.operator->());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, proxy.get_error());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.operator->() == values);
    return (1);
}

// ITR-O13
FT_TEST(test_template_itr_o13)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.operator->());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.operator->() == values);
    return (1);
}

// ITR-O14
FT_TEST(test_template_itr_o14)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    Iterator<int32_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(values + 1));
    {
        parser_lock_error fault;
        FT_ASSERT(!(owner != other));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.operator->() == values);
    return (1);
}

// ITR-O15
FT_TEST(test_template_itr_o15)
{
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.operator->() == values);
    return (1);
}

// ITR-O16
FT_TEST(test_template_itr_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t values[] = {7, 9};
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(values));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner.operator->() == values);
    return (1);
}
