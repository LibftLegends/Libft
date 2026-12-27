#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

// BN-L03
FT_TEST(test_cpp_big_owner_l03)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "0"));
    FT_ASSERT(!value._digits && !value.is_negative());
    return (1);
}

// BN-L04
FT_TEST(test_cpp_big_owner_l04)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_big_number::initialize",
        "ft_big_number::initialize", [&]() { (void)value.initialize(); },
        [&]() { return (value._size == 1U && value._digits[0] == 55); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-L07
FT_TEST(test_cpp_big_owner_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L10
FT_TEST(test_cpp_big_owner_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_big_number value;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
        value.assign("7");
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L14
FT_TEST(test_cpp_big_owner_l14)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(0, std::strcmp(value.get_error_str(), ft_strerror(value.get_error())));
    return (1);
}

// BN-L15
FT_TEST(test_cpp_big_owner_l15)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const auto *previous = value._digits;
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT(previous == value._digits && mutex == value._mutex);
    return (1);
}

// BN-L23
FT_TEST(test_cpp_big_owner_l23)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const auto *previous = value._digits;
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(static_cast<ft_big_number &&>(value)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT(previous == value._digits && mutex == value._mutex);
    return (1);
}

// BN-L25
FT_TEST(test_cpp_big_owner_l25)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const auto *previous = value._digits;
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.move(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT(previous == value._digits && mutex == value._mutex);
    return (1);
}

// BN-L33
FT_TEST(test_cpp_big_owner_l33)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const auto *previous = value._digits;
    const auto *mutex = value._mutex;
    ft_big_number &alias = value;
    value = alias;
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT(previous == value._digits && mutex == value._mutex);
    return (1);
}

// BN-L16
FT_TEST(test_cpp_big_owner_l16)
{
    ft_big_number value;
    ft_big_number source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_big_number::initialize",
        "ft_big_number::initialize", [&]() { (void)value.initialize(source); },
        [&]() { return (value._digits == ft_nullptr); }));
    return (1);
}

// BN-L26
FT_TEST(test_cpp_big_owner_l26)
{
    ft_big_number value;
    ft_big_number source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_big_number::move",
        "ft_big_number::move", [&]() { (void)value.move(source); },
        [&]() { return (value._digits == ft_nullptr); }));
    return (1);
}

// BN-L35
FT_TEST(test_cpp_big_owner_l35)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_big_number::operator=",
        "ft_big_number::operator=", [&]() { (void)(value = source); },
        [&]() { return (value._size == 1U && value._digits[0] == 55); }));
    return (1);
}

// BN-L49
FT_TEST(test_cpp_big_owner_l49)
{
    ft_big_number value;
    ft_big_number source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_big_number::move",
        "ft_big_number::move", [&]() { (void)value.initialize(static_cast<ft_big_number &&>(source)); },
        [&]() { return (value._digits == ft_nullptr); }));
    return (1);
}

// BN-L50
FT_TEST(test_cpp_big_owner_l50)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_big_number::move",
        "ft_big_number::move", [&]() { (void)(value = static_cast<ft_big_number &&>(source)); },
        [&]() { return (value._size == 1U && value._digits[0] == 55); }));
    return (1);
}

// BN-L17
FT_TEST(test_cpp_big_owner_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L18
FT_TEST(test_cpp_big_owner_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L24
FT_TEST(test_cpp_big_owner_l24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(static_cast<ft_big_number &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L27
FT_TEST(test_cpp_big_owner_l27)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L36
FT_TEST(test_cpp_big_owner_l36)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    value = source;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L51
FT_TEST(test_cpp_big_owner_l51)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    value = static_cast<ft_big_number &&>(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-L20
FT_TEST(test_cpp_big_owner_l20)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "13"));
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "13"));
    FT_ASSERT(source._digits != value._digits);
    return (1);
}

// BN-L32a
FT_TEST(test_cpp_big_owner_l32a)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value._mutex->lock());
    const auto status = value.move(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value._mutex->unlock());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "13"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.move(source));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "13"));
    return (1);
}

// BN-L38a
FT_TEST(test_cpp_big_owner_l38a)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_big_number output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    auto proxy = value + source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    output = proxy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.get_error());
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "20"));
    return (1);
}

// BN-L40
FT_TEST(test_cpp_big_owner_l40)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!value._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value.is_thread_safe());
    return (1);
}

// BN-L41
FT_TEST(test_cpp_big_owner_l41)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!value._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value.is_thread_safe());
    return (1);
}

// BN-OF01
FT_TEST(test_cpp_big_owner_of01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    ft_big_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.assign("13");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    const auto *data = source._digits;
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, value._mutex, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = value.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(source._digits == data && source._mutex == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._digits == ft_nullptr && value._mutex == ft_nullptr);
    FT_ASSERT(!value._size && !value._capacity);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "13"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._digits == ft_nullptr && source._mutex == ft_nullptr);
    FT_ASSERT(!source._size && !source._capacity);
    FT_ASSERT(value._digits == data && value._mutex == mutex);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "13"));
    return (1);
}

// BN-O02
FT_TEST(test_cpp_big_owner_o02)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.assign(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.get_error());
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O04a
FT_TEST(test_cpp_big_owner_o04a)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.assign_base("10", 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.get_error());
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O04b
FT_TEST(test_cpp_big_owner_o04b)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.assign_base("10", 17));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.get_error());
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O07
FT_TEST(test_cpp_big_owner_o07)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.append(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.get_error());
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O13a
FT_TEST(test_cpp_big_owner_o13a)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::size",
        "size", [&]() { (void)value.size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O13b
FT_TEST(test_cpp_big_owner_o13b)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::empty",
        "empty", [&]() { (void)value.empty(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O13c
FT_TEST(test_cpp_big_owner_o13c)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::is_negative",
        "is negative", [&]() { (void)value.is_negative(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O13d
FT_TEST(test_cpp_big_owner_o13d)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::is_positive",
        "is positive", [&]() { (void)value.is_positive(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O30
FT_TEST(test_cpp_big_owner_o30)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::enable_thread_safety",
        "enable thread safety", [&]() { (void)value.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O31
FT_TEST(test_cpp_big_owner_o31)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::disable_thread_safety",
        "disable thread safety", [&]() { (void)value.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O32
FT_TEST(test_cpp_big_owner_o32)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_big_number::is_thread_safe",
        "is thread safe", [&]() { (void)value.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// BN-O14a
FT_TEST(test_cpp_big_owner_o14a)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, value._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.c_str();
    const auto diagnostic = value.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(std::strcmp(result, "0") == 0);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O14b
FT_TEST(test_cpp_big_owner_o14b)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, value._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.size();
    const auto diagnostic = value.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(result == 0U);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O14c
FT_TEST(test_cpp_big_owner_o14c)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, value._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.empty();
    const auto diagnostic = value.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(result == FT_TRUE);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O14d
FT_TEST(test_cpp_big_owner_o14d)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("-7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, value._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.is_negative();
    const auto diagnostic = value.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(result == FT_FALSE);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O14e
FT_TEST(test_cpp_big_owner_o14e)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, value._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.is_positive();
    const auto diagnostic = value.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(result == FT_FALSE);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BN-O25
FT_TEST(test_cpp_big_owner_o25)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
    FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
