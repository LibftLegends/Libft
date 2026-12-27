#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "test_cpp_file_fixture.hpp"

// CFL-01
FT_TEST(test_cpp_file_cfl_01)
{
    ft_file owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file::enable_thread_safety",
        "ft_file::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-02
FT_TEST(test_cpp_file_cfl_02)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_file::enable_thread_safety",
        "ft_file::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-03
FT_TEST(test_cpp_file_cfl_03)
{
    ft_file owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file::disable_thread_safety",
        "ft_file::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-04
FT_TEST(test_cpp_file_cfl_04)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_file::disable_thread_safety",
        "ft_file::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-05
FT_TEST(test_cpp_file_cfl_05)
{
    ft_file owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file::is_thread_safe",
        "ft_file::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-06
FT_TEST(test_cpp_file_cfl_06)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_file::is_thread_safe",
        "ft_file::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CFL-07
FT_TEST(test_cpp_file_cfl_07)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test && !owner._mutex);
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// CFL-08
FT_TEST(test_cpp_file_cfl_08)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test && !owner._mutex);
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// CFL-09
FT_TEST(test_cpp_file_cfl_09)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *previous = owner._mutex;
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    }
    FT_ASSERT(previous && owner._mutex == previous);
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFL-10
FT_TEST(test_cpp_file_cfl_10)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFL-11
FT_TEST(test_cpp_file_cfl_11)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    observer.fail_close = fd;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    return (1);
}

// CFL-12
FT_TEST(test_cpp_file_cfl_12)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    observer.fail_close = fd;
    FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    return (1);
}

// CFL-13
FT_TEST(test_cpp_file_cfl_13)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(2, source.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto original = source._file_descriptor;
    const auto *mutex = source._mutex;
    file_test_observer observer;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._file_descriptor == original && source._mutex == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(original, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFL-14
FT_TEST(test_cpp_file_cfl_14)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(2, source.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto original = source._file_descriptor;
    const auto *mutex = source._mutex;
    file_test_observer observer;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._file_descriptor == original && source._mutex == mutex);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(original, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFL-15
FT_TEST(test_cpp_file_cfl_15)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(2, source.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto original = source._file_descriptor;
    const auto *mutex = source._mutex;
    file_test_observer observer;
    observer.fail_close = fd;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(0U, trace.used);
    FT_ASSERT_EQ(1U, trace.occurrence);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._file_descriptor == original && source._mutex == mutex);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    char test_octet = 0;
    FT_ASSERT_EQ(1, source.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(original, owner._file_descriptor);
    test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-11
FT_TEST(test_cpp_file_file_own_11)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_test_observer observer;
    observer.fail_close = fd;
    owner.close();
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(-1, owner._file_descriptor);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    return (1);
}
