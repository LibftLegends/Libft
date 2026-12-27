#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_istream.hpp"
#include <limits>

namespace
{
struct input_probe final : ft_istream
{
    uint32_t calls = 0;
    ft_bool fail = FT_FALSE;
    ft_size_t position = 0;

    ssize_t do_read(char *bytes, ft_size_t count) override
    {
        ++calls;
        if (fail)
            return (-1);
        ssize_t copied = 0;
        while (position < 2U && count > 0U)
        {
            bytes[copied++] = "ab"[position++];
            --count;
        }
        return (copied);
    }
};
}

// CIS-01
FT_TEST(test_cpp_istream_cis_1)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount);
    return (1);
}

// CIS-02
FT_TEST(test_cpp_istream_cis_2)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    return (1);
}

// CIS-03
FT_TEST(test_cpp_istream_cis_3)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    return (1);
}

// CIS-04
FT_TEST(test_cpp_istream_cis_4)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_istream::initialize",
        "ft_istream::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._gcount == 1U && owner._is_valid); }));
    return (1);
}

// CIS-05
FT_TEST(test_cpp_istream_cis_5)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    const auto *original = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == original && owner.gcount() == 1U);
    return (1);
}

// CIS-06
FT_TEST(test_cpp_istream_cis_6)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    return (1);
}

// CIS-07
FT_TEST(test_cpp_istream_cis_7)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    input_probe source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._gcount && source._is_valid);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CIS-08
FT_TEST(test_cpp_istream_cis_8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    input_probe source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._gcount && source._is_valid);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CIS-09
FT_TEST(test_cpp_istream_cis_9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    input_probe source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    char source_bytes[2];
    FT_ASSERT_EQ(2, source.read(source_bytes, 2U));
    const auto *previous = source._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._gcount && source._is_valid);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == previous && owner.is_valid() && owner.gcount() == 2U);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CIS-14
FT_TEST(test_cpp_istream_cis_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    input_probe source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    char source_bytes[2];
    FT_ASSERT_EQ(2, source.read(source_bytes, 2U));
    const auto *previous = source._mutex;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._gcount && owner._is_valid);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(previous == source._mutex && source.gcount() == 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._gcount && source._is_valid);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == previous && owner.is_valid() && owner.gcount() == 2U);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CIS-10
FT_TEST(test_cpp_istream_cis_10)
{
    input_probe owner;
    input_probe source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istream::move",
        "ft_istream::move", [&]() { (void)owner.move(source); },
        [&]() { return (!owner._mutex); }));
    return (1);
}

// CIS-11
FT_TEST(test_cpp_istream_cis_11)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    const auto *original = owner._mutex;
    input_probe source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istream::move",
        "ft_istream::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._mutex == original && owner._gcount == 1U); }));
    return (1);
}

// CIS-12
FT_TEST(test_cpp_istream_cis_12)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    input_probe source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istream::move",
        "ft_istream::move", [&]() { (void)owner.move(source); },
        [&]() { return (!owner._mutex); }));
    return (1);
}

// CIS-13
FT_TEST(test_cpp_istream_cis_13)
{
    input_probe owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istream::move",
        "ft_istream::move", [&]() { (void)owner.move(owner); },
        [&]() { return (!owner._mutex); }));
    return (1);
}

// CIM-01
FT_TEST(test_cpp_istream_cim_1)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char bytes[3] = {};
    FT_ASSERT_EQ(-1, owner.read(bytes, static_cast<ft_size_t>((std::numeric_limits<ssize_t>::max)()) + 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT_EQ(FT_FALSE, owner.is_valid());
    FT_ASSERT_EQ(0U, owner.calls);
    return (1);
}

// CIM-02
FT_TEST(test_cpp_istream_cim_2)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.read(ft_nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT_EQ(FT_TRUE, owner.is_valid());
    return (1);
}

// CIM-03
FT_TEST(test_cpp_istream_cim_3)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char bytes[3] = {};
    FT_ASSERT_EQ(2, owner.read(bytes, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(2U, owner.gcount());
    FT_ASSERT_EQ(FT_TRUE, owner.is_valid());
    FT_ASSERT_EQ(1U, owner.calls);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "ab", 2U));
    return (1);
}

// CIM-04
FT_TEST(test_cpp_istream_cim_4)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char bytes[3] = {};
    owner.fail = FT_TRUE;
    FT_ASSERT_EQ(-1, owner.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT_EQ(FT_FALSE, owner.is_valid());
    FT_ASSERT_EQ(1U, owner.calls);
    return (1);
}

// CIM-05
FT_TEST(test_cpp_istream_cim_5)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.gcount();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    return (1);
}

// CIM-06
FT_TEST(test_cpp_istream_cim_6)
{
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char owner_bytes[2];
    FT_ASSERT_EQ(1, owner.read(owner_bytes, 1U));
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.is_valid();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    return (1);
}

// CIM-L01
FT_TEST(test_cpp_stream_mutex_cim_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// CIM-L02
FT_TEST(test_cpp_stream_mutex_cim_l02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// CIM-L05
FT_TEST(test_cpp_stream_mutex_cim_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// CIM-L03
FT_TEST(test_cpp_stream_mutex_cim_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *previous = owner._mutex;
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(previous && owner._mutex == previous);
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// CIM-L04
FT_TEST(test_cpp_stream_mutex_cim_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    input_probe owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}
