#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/bitset.hpp"
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"

struct bitset_state_probe
{
    static uint8_t state(const ft_bitset &owner) { return (owner._initialised_state); }
    static const ft_size_t *data(const ft_bitset &owner) { return (owner._data); }
    static const pt_recursive_mutex *mutex(const ft_bitset &owner) { return (owner._mutex); }
};

// BITSET-01
FT_TEST(test_cpp_bitset_self_initialize)
{
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT(owner.test(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-02
FT_TEST(test_cpp_bitset_self_move)
{
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT(owner.test(4U));
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-03
FT_TEST(test_cpp_bitset_transfer_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    constexpr ft_size_t width = 2U * sizeof(ft_size_t) * CHAR_BIT + 1U;
    ft_bitset source(width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set(0U);
    source.set(width - 1U);
    const auto *original = bitset_state_probe::data(source);
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(width, owner.size());
    FT_ASSERT(owner.test(0U) && owner.test(width - 1U) && !owner.test(2U));
    FT_ASSERT(source.test(0U) && source.test(width - 1U));
    FT_ASSERT(original != bitset_state_probe::data(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-04
FT_TEST(test_cpp_bitset_transfer_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    constexpr ft_size_t width = 2U * sizeof(ft_size_t) * CHAR_BIT + 1U;
    ft_bitset source(width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set(0U);
    source.set(width - 1U);
    const auto *original = bitset_state_probe::data(source);
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(width, owner.size());
    FT_ASSERT(owner.test(0U) && owner.test(width - 1U) && !owner.test(2U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT(original == bitset_state_probe::data(owner));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R01
FT_TEST(test_cpp_bitset_transfer_101)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    constexpr ft_size_t width = 9U;
    ft_bitset source(width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set(0U);
    source.set(width - 1U);
    const auto *original = bitset_state_probe::data(source);
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(width, owner.size());
    FT_ASSERT(owner.test(0U) && owner.test(width - 1U) && !owner.test(2U));
    FT_ASSERT(source.test(0U) && source.test(width - 1U));
    FT_ASSERT(original != bitset_state_probe::data(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R02
FT_TEST(test_cpp_bitset_transfer_102)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    constexpr ft_size_t width = 9U;
    ft_bitset source(width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set(0U);
    source.set(width - 1U);
    const auto *original = bitset_state_probe::data(source);
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(width, owner.size());
    FT_ASSERT(owner.test(0U) && owner.test(width - 1U) && !owner.test(2U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT(original == bitset_state_probe::data(owner));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R16
FT_TEST(test_cpp_bitset_transfer_116)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    constexpr ft_size_t width = 9U;
    ft_bitset source(width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set(0U);
    source.set(width - 1U);
    const auto *original = bitset_state_probe::data(source);
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(width, owner.size());
    FT_ASSERT(owner.test(0U) && owner.test(width - 1U) && !owner.test(2U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT(original == bitset_state_probe::data(owner));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-05
FT_TEST(test_cpp_bitset_lock_disabled)
{
    ft_bitset owner(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-06
FT_TEST(test_cpp_bitset_enable_twice)
{
    ft_bitset owner(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R03
FT_TEST(test_cpp_bitset_disable_twice)
{
    ft_bitset owner(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-07
FT_TEST(test_cpp_bitset_destroyed_input_7)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(3U);
    FT_ASSERT(source.get_error() != FT_ERR_SUCCESS);
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-08
FT_TEST(test_cpp_bitset_destroyed_input_8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(3U);
    FT_ASSERT(source.get_error() != FT_ERR_SUCCESS);
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R04
FT_TEST(test_cpp_bitset_destroyed_input_104)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R05
FT_TEST(test_cpp_bitset_destroyed_input_105)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R06
FT_TEST(test_cpp_bitset_destroyed_input_106)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R07
FT_TEST(test_cpp_bitset_destroyed_input_107)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-R17
FT_TEST(test_cpp_bitset_destroyed_input_117)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset source(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_bitset owner(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(3U);
    FT_ASSERT(source.get_error() != FT_ERR_SUCCESS);
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BITSET-09
FT_TEST(test_cpp_bitset_mutex_denied_9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!owner.is_thread_safe() && owner.test(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-10
FT_TEST(test_cpp_bitset_mutex_denied_10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!owner.is_thread_safe() && owner.test(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R08
FT_TEST(test_cpp_bitset_fresh_operand_8)
{
    ft_bitset owner(9);
    ft_bitset source(3);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_bitset::initialize",
        "ft_bitset::initialize", [&]() { (void)owner.initialize(source); },
        [&]() { return (bitset_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// BITSET-R09
FT_TEST(test_cpp_bitset_fresh_operand_9)
{
    ft_bitset owner(9);
    ft_bitset source(3);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_bitset::move",
        "ft_bitset::move", [&]() { (void)owner.move(source); },
        [&]() { return (bitset_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// BITSET-R10
FT_TEST(test_cpp_bitset_fresh_operand_10)
{
    ft_bitset owner(9);
    ft_bitset source(3);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_bitset::initialize",
        "ft_bitset::move", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (bitset_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// BITSET-R12
FT_TEST(test_cpp_bitset_fresh_operand_12)
{
    ft_bitset owner(9);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_bitset::initialize",
        "ft_bitset::initialize", [&]() { (void)owner.initialize(owner); },
        [&]() { return (bitset_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// BITSET-R13
FT_TEST(test_cpp_bitset_fresh_operand_13)
{
    ft_bitset owner(9);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_bitset::move",
        "ft_bitset::move", [&]() { (void)owner.move(owner); },
        [&]() { return (bitset_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// BITSET-R11
FT_TEST(test_cpp_bitset_repeat_default_initialize)
{
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_bitset::initialize",
        "ft_bitset::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner.size() == 9U && owner.test(4U)); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R14
FT_TEST(test_cpp_bitset_destroyed_self_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R15
FT_TEST(test_cpp_bitset_destroyed_self_15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R18
FT_TEST(test_cpp_bitset_destroyed_self_18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(9U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R19
FT_TEST(test_cpp_bitset_release_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_bitset owner(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set(4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    static thread_local const pt_recursive_mutex *target;
    target = bitset_state_probe::mutex(owner);
    const auto previous = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(target == ft_nullptr && bitset_state_probe::mutex(owner) == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bitset_state_probe::state(owner));
    return (1);
}

// BITSET-R20
FT_TEST(test_cpp_bitset_lock_failure_20)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set(0U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_FALSE, owner.test(0U));
    owner.set(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    FT_ASSERT_EQ(FT_TRUE, owner.test(last));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R21
FT_TEST(test_cpp_bitset_lock_failure_21)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.reset(0U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    owner.reset(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_FALSE, owner.test(0U));
    FT_ASSERT_EQ(FT_TRUE, owner.test(last));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R22
FT_TEST(test_cpp_bitset_lock_failure_22)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.flip(0U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    owner.flip(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_FALSE, owner.test(0U));
    FT_ASSERT_EQ(FT_TRUE, owner.test(last));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R23
FT_TEST(test_cpp_bitset_lock_failure_23)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.test(0U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R24
FT_TEST(test_cpp_bitset_lock_failure_24)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.size();
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    FT_ASSERT_EQ(last + 1U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R25
FT_TEST(test_cpp_bitset_lock_failure_25)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.clear();
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    owner.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_FALSE, owner.test(0U));
    FT_ASSERT_EQ(FT_FALSE, owner.test(last));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R26
FT_TEST(test_cpp_bitset_lock_failure_26)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    ft_bool acquired = FT_TRUE;
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.lock(&acquired);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// BITSET-R27
FT_TEST(test_cpp_bitset_lock_failure_27)
{
    constexpr ft_size_t last = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset owner(last + 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set(last);
    owner.set(0U);
    const auto *mutex = bitset_state_probe::mutex(owner);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.lock(ft_nullptr);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, diagnostic);
    FT_ASSERT_EQ(0U, trace.used);
    FT_ASSERT_EQ(1U, trace.occurrence);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT(owner.test(last));
    FT_ASSERT_EQ(FT_TRUE, owner.test(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
