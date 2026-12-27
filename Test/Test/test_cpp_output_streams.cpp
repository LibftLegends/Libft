#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "test_cpp_file_fixture.hpp"

// OF-L10
FT_TEST(test_cpp_file_of_l10)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file._file_descriptor < 0);
    return (1);
}

// OF-L11
FT_TEST(test_cpp_file_of_l11)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    observer.fail_close = fd;
    FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file._file_descriptor < 0);
    return (1);
}

// OF-L14
FT_TEST(test_cpp_file_of_l14)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    file_test_observer observer;
    int32_t fd = -1;
    {
        ft_ofstream owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        fd = owner._file._file_descriptor;
        FT_ASSERT(fd >= 0);
    }
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OF-L19
FT_TEST(test_cpp_file_of_l19)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._file.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto original = source._file._file_descriptor;
    const auto *outer = source._mutex;
    const auto *inner = source._file._mutex;
    FT_ASSERT_EQ(1, source.write("a"));
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._mutex == outer && owner._file._mutex == inner);
    FT_ASSERT_EQ(original, owner._file._file_descriptor);
    FT_ASSERT_EQ(1, owner.write("b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.close());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// OF-L20
FT_TEST(test_cpp_file_of_l20)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._file.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto original = source._file._file_descriptor;
    const auto *outer = source._mutex;
    const auto *inner = source._file._mutex;
    FT_ASSERT_EQ(1, source.write("a"));
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto fd = owner._file._file_descriptor;
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._mutex == outer && owner._file._mutex == inner);
    FT_ASSERT_EQ(original, owner._file._file_descriptor);
    FT_ASSERT_EQ(1, owner.write("b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.close());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// OF-L22
FT_TEST(test_cpp_file_of_l22)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._file.enable_thread_safety());
    const auto original = source._file._file_descriptor;
    const auto *outer = source._mutex;
    const auto *inner = source._file._mutex;
    FT_ASSERT_EQ(1, source.write("a"));
    ft_ofstream owner;
    math_lock_trace trace(source._file._mutex, ft_nullptr, source._file._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._file._file_descriptor == original && source._file._mutex == inner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._mutex == outer && owner._file._mutex == inner);
    FT_ASSERT_EQ(original, owner._file._file_descriptor);
    FT_ASSERT_EQ(1, owner.write("b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.close());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// OF-FU-L01
FT_TEST(test_cpp_file_of_fu_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_ofstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto diagnostic = source.get_error();
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file._file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// OF-FU-L02
FT_TEST(test_cpp_file_of_fu_l02)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_test_observer observer;
    ft_ofstream source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_ofstream::move",
        "ft_ofstream::move", [&]() { (void)owner.move(source); },
        [&]() { return (observer.closes == 0U && owner._file._file_descriptor == fd); }));
    return (1);
}

// OF-G22
FT_TEST(test_cpp_file_of_g22)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *prior = owner._mutex;
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    }
    FT_ASSERT(prior && prior == owner._mutex);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    return (1);
}

// OF-G23
FT_TEST(test_cpp_file_of_g23)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// OF-G24
FT_TEST(test_cpp_file_of_g24)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    parser_heap heap;
    FT_ASSERT(heap.begin());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// OF-G27
FT_TEST(test_cpp_file_of_g27)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G29
FT_TEST(test_cpp_file_of_g29)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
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
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G04
FT_TEST(test_cpp_file_of_g04)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    FT_ASSERT(files.seed(files.leaf));
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// OF-G05
FT_TEST(test_cpp_file_of_g05)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ENOENT), owner.open(files.nested));
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ENOENT), owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._file._file_descriptor == -1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G06
FT_TEST(test_cpp_file_of_g06)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    {
        file_write_error writer;
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.open(files.peer);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G12
FT_TEST(test_cpp_file_of_g12)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    {
        file_write_error writer;
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.write("abc");
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(-1, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G18
FT_TEST(test_cpp_file_of_g18)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    file_test_observer observer;
    {
        file_write_error writer;
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.close();
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(fd, owner._file._file_descriptor);
    FT_ASSERT_EQ(2, owner.write("ab"));
    return (1);
}

// OF-G09
FT_TEST(test_cpp_file_of_g09)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(-1, owner.write(ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// OF-G11
FT_TEST(test_cpp_file_of_g11)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(-1, owner.write("abc"));
        FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
        FT_ASSERT_EQ(1U, writer.calls);
        FT_ASSERT_EQ(fd, writer.descriptor);
        FT_ASSERT_EQ(3U, writer.size);
        FT_ASSERT_EQ(0, std::memcmp(writer.bytes, "abc", 3U));
    }
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// OF-FU-04
FT_TEST(test_cpp_file_of_fu_04)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(0, owner.write(""));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// OF-G15
FT_TEST(test_cpp_file_of_g15)
{
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.close());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, observer.closes);
    return (1);
}

// OF-G33
FT_TEST(test_cpp_file_of_g33)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    (void)owner.set_error(FT_ERR_INTERNAL);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// OF-FU-03
FT_TEST(test_cpp_file_of_fu_03)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_ofstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf));
    const auto fd = owner._file._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(2, owner.write("ab"));
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer));
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT(owner._file._file_descriptor >= 0 && owner._file._file_descriptor != fd);
    FT_ASSERT_EQ(1, owner.write("z"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.close());
    FT_ASSERT(files.exact("ab"));
    std::error_code error;
    FT_ASSERT_EQ(1U, std::filesystem::file_size(files.peer, error));
    FT_ASSERT(!error);
    FILE *second = std::fopen(files.peer, "rb");
    FT_ASSERT(second != ft_nullptr);
    const auto test_octet = std::fgetc(second);
    FT_ASSERT_EQ(0, std::fclose(second));
    FT_ASSERT_EQ('z', test_octet);
    return (1);
}
