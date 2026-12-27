#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"

// STR-CA05
FT_TEST(test_cpp_string_lifecycle_ca05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string &source = owner;
    const auto *mutex = owner._mutex;
    const auto capacity = owner._capacity;
    const auto *original = source._data;
    owner = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT(owner._mutex == mutex && owner._capacity == capacity && owner._data == original);
    return (1);
}

// STR-CA10
FT_TEST(test_cpp_string_lifecycle_ca10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._data;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner = source;
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    owner = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// STR-CA11
FT_TEST(test_cpp_string_lifecycle_ca11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner = source;
    FT_ASSERT_EQ(source._capacity + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    owner = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// STR-CI03
FT_TEST(test_cpp_string_lifecycle_ci03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), ""));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    return (1);
}

// STR-CI04
FT_TEST(test_cpp_string_lifecycle_ci04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(owner._data != original && source._data == original);
    return (1);
}

// STR-CI06
FT_TEST(test_cpp_string_lifecycle_ci06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string &source = owner;
    const auto *mutex = owner._mutex;
    const auto capacity = owner._capacity;
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT(owner._mutex == mutex && owner._capacity == capacity && owner._data == original);
    return (1);
}

// STR-CI07
FT_TEST(test_cpp_string_lifecycle_ci07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-CI08
FT_TEST(test_cpp_string_lifecycle_ci08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-CI09
FT_TEST(test_cpp_string_lifecycle_ci09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-CI11
FT_TEST(test_cpp_string_lifecycle_ci11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._data;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// STR-CI12
FT_TEST(test_cpp_string_lifecycle_ci12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto status = owner.initialize(source);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(source._capacity + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// STR-M01
FT_TEST(test_cpp_string_lifecycle_m01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string &source = owner;
    const auto *mutex = owner._mutex;
    const auto capacity = owner._capacity;
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT(owner._mutex == mutex && owner._capacity == capacity && owner._data == original);
    return (1);
}

// STR-M02
FT_TEST(test_cpp_string_lifecycle_m02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::move",
        "ft_string::move", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// STR-M04
FT_TEST(test_cpp_string_lifecycle_m04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-M05
FT_TEST(test_cpp_string_lifecycle_m05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    FT_ASSERT(owner._data == original);
    return (1);
}

// STR-M06
FT_TEST(test_cpp_string_lifecycle_m06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    FT_ASSERT(owner._data == original);
    return (1);
}

// STR-M07
FT_TEST(test_cpp_string_lifecycle_m07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    FT_ASSERT(owner._data == original);
    return (1);
}

// STR-MA06
FT_TEST(test_cpp_string_lifecycle_ma06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string &source = owner;
    const auto *mutex = owner._mutex;
    const auto capacity = owner._capacity;
    const auto *original = source._data;
    owner = static_cast<ft_string &&>(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT(owner._mutex == mutex && owner._capacity == capacity && owner._data == original);
    return (1);
}

// STR-MA11
FT_TEST(test_cpp_string_lifecycle_ma11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._data;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner = static_cast<ft_string &&>(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    owner = static_cast<ft_string &&>(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// STR-MI04
FT_TEST(test_cpp_string_lifecycle_mi04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    FT_ASSERT(owner._data == original);
    return (1);
}

// STR-MI05
FT_TEST(test_cpp_string_lifecycle_mi05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("older"));
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), ""));
    FT_ASSERT(owner._data == original);
    return (1);
}

// STR-MI06
FT_TEST(test_cpp_string_lifecycle_mi06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string &source = owner;
    const auto *mutex = owner._mutex;
    const auto capacity = owner._capacity;
    const auto *original = source._data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT(owner._mutex == mutex && owner._capacity == capacity && owner._data == original);
    return (1);
}

// STR-MI07
FT_TEST(test_cpp_string_lifecycle_mi07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-MI08
FT_TEST(test_cpp_string_lifecycle_mi08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    (void)source.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._data);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// STR-MI11
FT_TEST(test_cpp_string_lifecycle_mi11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    ft_string source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._data;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(static_cast<ft_string &&>(source));
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(source.c_str(), "abc"));
    FT_ASSERT(original == source._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_string &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}
