#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/vector.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

#include "test_parser_vector_probe.hpp"
#include "../../Modules/Template/move.hpp"

namespace
{
struct vector_cell
{
    static inline thread_local int32_t calls{};
    static inline thread_local int32_t fail{};
    static inline thread_local int32_t live{};
    static inline thread_local vector_cell *slots[64]{};
    int32_t value{};
    vector_cell() { slots[live++] = this; }
    vector_cell(const vector_cell &) = delete;
    vector_cell(vector_cell &&) = delete;
    int32_t initialize(const vector_cell &item)
    {
        value = item.value;
        if (++calls == fail)
        {
            fail = 0;
            return (FT_ERR_INTERNAL);
        }
        return (FT_ERR_SUCCESS);
    }
    static ft_bool exists(const vector_cell *address)
    {
        int32_t index = 0;
        while (index < live)
        {
            if (slots[index++] == address)
                return (FT_TRUE);
        }
        return (FT_FALSE);
    }
    ~vector_cell()
    {
        int32_t index = 0;
        while (index < live)
        {
            if (slots[index] == this)
            {
                slots[index] = slots[--live];
                return ;
            }
            ++index;
        }
    }
};
}

// VEC-004
FT_TEST(test_template_vec_004)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// VEC-006
FT_TEST(test_template_vec_006)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VEC-007
FT_TEST(test_template_vec_007)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    return (1);
}

// VEC-008
FT_TEST(test_template_vec_008)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    owner[0] = 9;
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(1, source[0]);
    FT_ASSERT_EQ(2, source[1]);
    return (1);
}

// VEC-014
FT_TEST(test_template_vec_014)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    return (1);
}

// VEC-022
FT_TEST(test_template_vec_022)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_from(owner));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    return (1);
}

// VEC-026
FT_TEST(test_template_vec_026)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_from(owner));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    return (1);
}

// VEC-016
FT_TEST(test_template_vec_016)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    return (1);
}

// VEC-017
FT_TEST(test_template_vec_017)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    return (1);
}

// VEC-018
FT_TEST(test_template_vec_018)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    return (1);
}

// VEC-025
FT_TEST(test_template_vec_025)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(9));
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.replace_from(source));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(90, owner[0]);
    FT_ASSERT_EQ(9U, source.size());
    FT_ASSERT_EQ(1, source[0]);
    FT_ASSERT_EQ(2, source[1]);
    FT_ASSERT_EQ(3, source[2]);
    FT_ASSERT_EQ(4, source[3]);
    FT_ASSERT_EQ(5, source[4]);
    FT_ASSERT_EQ(6, source[5]);
    FT_ASSERT_EQ(7, source[6]);
    FT_ASSERT_EQ(8, source[7]);
    FT_ASSERT_EQ(9, source[8]);
    return (1);
}

// VEC-031
FT_TEST(test_template_vec_031)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *left = parser_vector_probe::mutex(owner);
    auto *right = parser_vector_probe::mutex(source);
    int32_t calls = 0;
    auto transfer = [&](int32_t &target, int32_t &item) noexcept {
        ++calls;
        target = item;
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_from(ft_move(source), transfer));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.is_initialised());
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT(left == parser_vector_probe::mutex(owner));
    FT_ASSERT(right == parser_vector_probe::mutex(source));
    return (1);
}

// VEC-032
FT_TEST(test_template_vec_032)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    int32_t calls = 0;
    auto transfer = [&](int32_t &target, int32_t &item) noexcept {
        ++calls;
        target = item;
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_from(ft_move(owner), transfer));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(90, owner[0]);
    return (1);
}

// VEC-038
FT_TEST(test_template_vec_038)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// VEC-039
FT_TEST(test_template_vec_039)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto status = owner.enable_thread_safety();
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VEC-040
FT_TEST(test_template_vec_040)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.enable_thread_safety();
    const auto consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VEC-043
FT_TEST(test_template_vec_043)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// VEC-044
FT_TEST(test_template_vec_044)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// VEC-045
FT_TEST(test_template_vec_045)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// VEC-046
FT_TEST(test_template_vec_046)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// VEC-052
FT_TEST(test_template_vec_052)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// VEC-076
FT_TEST(test_template_vec_076)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(8));
    const auto capacity = owner.capacity();
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    int32_t item = 11;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.append(&item, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(capacity, owner.capacity());
    FT_ASSERT_EQ(8U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    FT_ASSERT_EQ(3, owner[2]);
    FT_ASSERT_EQ(4, owner[3]);
    FT_ASSERT_EQ(5, owner[4]);
    FT_ASSERT_EQ(6, owner[5]);
    FT_ASSERT_EQ(7, owner[6]);
    FT_ASSERT_EQ(8, owner[7]);
    return (1);
}

// VEC-077
FT_TEST(test_template_vec_077)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(8));
    const auto capacity = owner.capacity();
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.reserve(40U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(capacity, owner.capacity());
    FT_ASSERT_EQ(8U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    FT_ASSERT_EQ(3, owner[2]);
    FT_ASSERT_EQ(4, owner[3]);
    FT_ASSERT_EQ(5, owner[4]);
    FT_ASSERT_EQ(6, owner[5]);
    FT_ASSERT_EQ(7, owner[6]);
    FT_ASSERT_EQ(8, owner[7]);
    return (1);
}

// VEC-079
FT_TEST(test_template_vec_079)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(8));
    const auto capacity = owner.capacity();
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.resize(40U, 88);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(capacity, owner.capacity());
    FT_ASSERT_EQ(8U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    FT_ASSERT_EQ(3, owner[2]);
    FT_ASSERT_EQ(4, owner[3]);
    FT_ASSERT_EQ(5, owner[4]);
    FT_ASSERT_EQ(6, owner[5]);
    FT_ASSERT_EQ(7, owner[6]);
    FT_ASSERT_EQ(8, owner[7]);
    return (1);
}

// VEC-084
FT_TEST(test_template_vec_084)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.replace_from(source));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!owner.has_active_lock());
    FT_ASSERT(!source.has_active_lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.is_initialised());
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(90, owner[0]);
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(1, source[0]);
    FT_ASSERT_EQ(2, source[1]);
    return (1);
}

// VEC-086
FT_TEST(test_template_vec_086)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    int32_t calls = 0;
    auto transfer = [&](int32_t &target, int32_t &item) noexcept {
        ++calls;
        target = item;
    };
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.replace_from(ft_move(source), transfer));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!owner.has_active_lock());
    FT_ASSERT(!source.has_active_lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.is_initialised());
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(90, owner[0]);
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(1, source[0]);
    FT_ASSERT_EQ(2, source[1]);
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// VEC-078
FT_TEST(test_template_vec_078)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<vector_cell> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    vector_cell item;
    item.value = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    const auto before = vector_cell::live;
    const auto capacity = owner.capacity();
    const auto calls = vector_cell::calls;
    vector_cell::fail = calls + 2;
    owner.reserve(20U);
    const auto result = owner.get_error();
    vector_cell::fail = 0;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(calls + 2, vector_cell::calls);
    FT_ASSERT_EQ(before, vector_cell::live);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(capacity, owner.capacity());
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(1, owner[0].value);
    FT_ASSERT_EQ(2, owner[1].value);
    FT_ASSERT_EQ(3, owner[2].value);
    return (1);
}

// VEC-080
FT_TEST(test_template_vec_080)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<vector_cell> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    vector_cell item;
    item.value = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    const auto before = vector_cell::live;
    const auto calls = vector_cell::calls;
    vector_cell::fail = calls + 5;
    item.value = 89;
    owner.resize(13U, item);
    const auto result = owner.get_error();
    vector_cell::fail = 0;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(calls + 5, vector_cell::calls);
    FT_ASSERT_EQ(before, vector_cell::live);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(1, owner[0].value);
    FT_ASSERT_EQ(2, owner[1].value);
    FT_ASSERT_EQ(3, owner[2].value);
    return (1);
}

// VEC-082
FT_TEST(test_template_vec_082)
{
    ft_vector<vector_cell> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    vector_cell item;
    item.value = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    const auto before = vector_cell::live;
    auto *slots = &owner[0];
    const auto calls = vector_cell::calls;
    vector_cell::fail = calls + 2;
    owner.insert(owner.begin(), item);
    const auto result = owner.get_error();
    vector_cell::fail = 0;
    // Record the footprint before repairing any holes for safe teardown.
    ft_bool intact = FT_TRUE;
    ft_size_t index = 0;
    while (index < 4U)
    {
        if (!vector_cell::exists(slots + index))
        {
            intact = FT_FALSE;
            ::new (slots + index) vector_cell();
        }
        ++index;
    }
    if (vector_cell::exists(slots + 4U))
    {
        intact = FT_FALSE;
        slots[4].~vector_cell();
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(calls + 2, vector_cell::calls);
    FT_ASSERT(intact);
    FT_ASSERT_EQ(before, vector_cell::live);
    FT_ASSERT_EQ(4U, owner.size());
    return (1);
}

// VF-L01
FT_TEST(test_template_vf_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(21));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(22));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(23));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(24));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(25));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(26));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(27));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(28));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(29));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(30));
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *left = parser_vector_probe::mutex(owner);
    auto *right = parser_vector_probe::mutex(source);
    int32_t calls = 0;
    auto transfer = [&](int32_t &target, int32_t &item) noexcept {
        ++calls;
        target = item;
    };
    auto *original = &source[0];
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_from(ft_move(source), transfer));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(baseline - 1U, heap.control.allocation_slots);
    FT_ASSERT(left == parser_vector_probe::mutex(owner));
    FT_ASSERT(right == parser_vector_probe::mutex(source));
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT_EQ(1, owner[0]);
    FT_ASSERT_EQ(2, owner[1]);
    FT_ASSERT_EQ(3, owner[2]);
    FT_ASSERT_EQ(4, owner[3]);
    FT_ASSERT_EQ(5, owner[4]);
    FT_ASSERT_EQ(6, owner[5]);
    FT_ASSERT_EQ(7, owner[6]);
    FT_ASSERT_EQ(8, owner[7]);
    FT_ASSERT_EQ(9, owner[8]);
    FT_ASSERT(original == &owner[0]);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(8U, source.capacity());
    return (1);
}

// VF-L02
FT_TEST(test_template_vf_l02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = vector_cell::live;
    {
        ft_vector<vector_cell> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        vector_cell item;
        item.value = 1;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 2;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 3;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 4;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 5;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 6;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 7;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 8;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        item.value = 9;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
        FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(before, vector_cell::live);
    return (1);
}

// VF-O01
FT_TEST(test_template_vf_o01)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(9));
    owner.resize(25U, owner[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(25U, owner.size());
    ft_size_t index = 0;
    while (index < 25U)
    {
        int32_t expected = 4;
        if (index < 9U)
            expected = static_cast<int32_t>(index) + 1;
        FT_ASSERT_EQ(expected, owner[index]);
        ++index;
    }
    return (1);
}

// VF-O02
FT_TEST(test_template_vf_o02)
{
    ft_vector<vector_cell> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    vector_cell item;
    item.value = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 6;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 7;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    owner.resize(25U, owner[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(25U, owner.size());
    ft_size_t index = 0;
    while (index < 25U)
    {
        int32_t expected = 4;
        if (index < 9U)
            expected = static_cast<int32_t>(index) + 1;
        FT_ASSERT_EQ(expected, owner[index].value);
        ++index;
    }
    return (1);
}

// VF-O03
FT_TEST(test_template_vf_o03)
{
    ft_vector<vector_cell> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    vector_cell item;
    item.value = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    item.value = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(item));
    const auto before = vector_cell::live;
    owner.resize(2U, item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before - 3, vector_cell::live);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1, owner[0].value);
    FT_ASSERT_EQ(2, owner[1].value);
    return (1);
}

// VF-O04
FT_TEST(test_template_vf_o04)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto capacity = owner.capacity();
    owner.pop_back();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(capacity, owner.capacity());
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// VF-O05
FT_TEST(test_template_vf_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(9));
    const auto capacity = source.capacity();
    ft_vector<int32_t> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(capacity, source.capacity());
    FT_ASSERT_EQ(9U, source.size());
    FT_ASSERT_EQ(1, source[0]);
    FT_ASSERT_EQ(2, source[1]);
    FT_ASSERT_EQ(3, source[2]);
    FT_ASSERT_EQ(4, source[3]);
    FT_ASSERT_EQ(5, source[4]);
    FT_ASSERT_EQ(6, source[5]);
    FT_ASSERT_EQ(7, source[6]);
    FT_ASSERT_EQ(8, source[7]);
    FT_ASSERT_EQ(9, source[8]);
    return (1);
}

// VC-L01
FT_TEST(test_template_vc_l01)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.is_initialised());
    return (1);
}

// VC-L02
FT_TEST(test_template_vc_l02)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    return (1);
}

// VC-L03
FT_TEST(test_template_vc_l03)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    return (1);
}

// VC-O01
FT_TEST(test_template_vc_o01)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    (void)owner[owner.size()];
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// VC-O02
FT_TEST(test_template_vc_o02)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(90));
    const auto &view = owner;
    (void)view[view.size()];
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// VC-O03
FT_TEST(test_template_vc_o03)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    const auto &view = owner;
    FT_ASSERT_EQ(2, view[view.size() - 1U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VC-O04
FT_TEST(test_template_vc_o04)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT(view.begin() == view.end());
    return (1);
}

// VC-O05
FT_TEST(test_template_vc_o05)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(3));
    const auto &view = owner;
    auto cursor = view.begin();
    int32_t expected = 1;
    while (cursor != view.end())
    {
        FT_ASSERT_EQ(expected, *cursor);
        ++expected;
        ++cursor;
    }
    FT_ASSERT_EQ(4, expected);
    return (1);
}
