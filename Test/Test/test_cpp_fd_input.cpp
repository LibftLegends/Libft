#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_fd_istream.hpp"
#include <unistd.h>

namespace
{
struct seeded_input
{
    int32_t descriptors[2] = {-1, -1};

    int32_t prepare()
    {
        FT_ASSERT_EQ(0, pipe(descriptors));
        FT_ASSERT_EQ(2, write(descriptors[1], "xy", 2));
        FT_ASSERT_EQ(0, close(descriptors[1]));
        descriptors[1] = -1;
        return (1);
    }

    ~seeded_input()
    {
        if (descriptors[0] >= 0)
            (void)close(descriptors[0]);
        if (descriptors[1] >= 0)
            (void)close(descriptors[1]);
    }
};
}

// FDI-L10
FT_TEST(test_cpp_fd_input_l10)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_fd_istream owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.set_file_descriptor(input.descriptors[0]);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_istream::enable_thread_safety());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    char test_octet = 0;
    FT_ASSERT_EQ(1, read(input.descriptors[0], &test_octet, 1U));
    FT_ASSERT_EQ('x', test_octet);
    return (1);
}

// FDI-M05
FT_TEST(test_cpp_fd_input_m05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_file_descriptor(input.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.ft_istream::enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *first = source.ft_istream::_mutex;
    const auto *second = source._mutex;
    seeded_input prior;
    FT_ASSERT(prior.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(prior.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_istream::enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(first == owner.ft_istream::_mutex && second == owner._mutex);
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    char test_octet = 0;
    FT_ASSERT_EQ(1, read(prior.descriptors[0], &test_octet, 1U));
    FT_ASSERT_EQ('x', test_octet);
    return (1);
}

// FDI-M07
FT_TEST(test_cpp_fd_input_m07)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_fd_istream source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_fd_istream::move",
        "ft_fd_istream::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._file_descriptor == input.descriptors[0] && owner._mutex != ft_nullptr); }));
    return (1);
}

// FDI-M08
FT_TEST(test_cpp_fd_input_m08)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_file_descriptor(input.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.ft_istream::enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *first = source.ft_istream::_mutex;
    const auto *second = source._mutex;
    ft_fd_istream owner;
    math_lock_trace trace(first, second, first, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(first == source.ft_istream::_mutex && second == source._mutex);
    FT_ASSERT_EQ(input.descriptors[0], source.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(first == owner.ft_istream::_mutex && second == owner._mutex);
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    return (1);
}

// FDI-D03
FT_TEST(test_cpp_fd_input_d03)
{
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_fd_istream::set_file_descriptor",
        "ft_fd_istream::set_file_descriptor", [&]() { owner.set_file_descriptor(-1); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// FDI-D04
FT_TEST(test_cpp_fd_input_d04)
{
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_fd_istream::get_file_descriptor",
        "ft_fd_istream::get_file_descriptor", [&]() { (void)owner.get_file_descriptor(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// FDI-D05
FT_TEST(test_cpp_fd_input_d05)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_file_descriptor(-1);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    return (1);
}

// FDI-D06
FT_TEST(test_cpp_fd_input_d06)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_file_descriptor();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    return (1);
}

// FDI-D07
FT_TEST(test_cpp_fd_input_d07)
{
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 0;
    FT_ASSERT_EQ(-1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT(!owner.is_valid());
    return (1);
}

// FDI-D08
FT_TEST(test_cpp_fd_input_d08)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
    char test_octet = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_istream::enable_thread_safety());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    test_octet = 73;
    math_lock_trace trace(owner.ft_istream::_mutex, ft_nullptr, owner.ft_istream::_mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.read(&test_octet, 1U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, diagnostic);
    FT_ASSERT_EQ(1U, owner.gcount());
    FT_ASSERT_EQ(FT_TRUE, owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('y', test_octet);
    return (1);
}

// FDI-D09
FT_TEST(test_cpp_fd_input_d09)
{
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
    char test_octet = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    test_octet = 73;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.read(&test_octet, 1U);
    const auto diagnostic = owner.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT_EQ(FT_FALSE, owner.is_valid());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('x', test_octet);
    return (1);
}

// FDI-MTH01
FT_TEST(test_cpp_fd_input_mth01)
{
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *previous = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(previous == owner._mutex && owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// FDI-MTH02
FT_TEST(test_cpp_fd_input_mth02)
{
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// FDI-MTH03
FT_TEST(test_cpp_stream_mutex_fdi_mth03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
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
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('y', test_octet);
    return (1);
}

// FDI-MTH04
FT_TEST(test_cpp_stream_mutex_fdi_mth04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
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
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('y', test_octet);
    return (1);
}

// FDI-MTH05
FT_TEST(test_cpp_stream_mutex_fdi_mth05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    seeded_input input;
    FT_ASSERT(input.prepare());
    ft_fd_istream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_file_descriptor(input.descriptors[0]);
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
    FT_ASSERT_EQ(input.descriptors[0], owner.get_file_descriptor());
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('y', test_octet);
    return (1);
}
