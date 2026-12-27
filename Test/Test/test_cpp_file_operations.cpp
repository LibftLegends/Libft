#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "test_cpp_file_fixture.hpp"

// CFO-01
FT_TEST(test_cpp_file_cfo_01)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.seek(0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    FT_ASSERT_EQ(-1, observer.sought);
    return (1);
}

// CFO-02
FT_TEST(test_cpp_file_cfo_02)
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
    file_test_observer observer;
    observer.fail_seek = fd;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), owner.seek(1, SEEK_CUR));
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), owner.get_error());
    FT_ASSERT_EQ(fd, observer.sought);
    FT_ASSERT_EQ(1, observer.offset);
    FT_ASSERT_EQ(SEEK_CUR, observer.origin);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-04
FT_TEST(test_cpp_file_cfo_04)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(3, owner.printf("v%d", 42));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact("v42"));
    return (1);
}

// CFO-05
FT_TEST(test_cpp_file_cfo_05)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(0, owner.printf("%s", ""));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFO-06
FT_TEST(test_cpp_file_cfo_06)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        const auto print = &ft_file::printf;
        FT_ASSERT_EQ(0, (owner.*print)(ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFO-08
FT_TEST(test_cpp_file_cfo_08)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(-1, owner.printf("abc"));
        FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
        FT_ASSERT_EQ(1U, writer.calls);
        FT_ASSERT_EQ(fd, writer.descriptor);
        FT_ASSERT_EQ(3U, writer.size);
        FT_ASSERT_EQ(0, std::memcmp(writer.bytes, "abc", 3U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFO-15
FT_TEST(test_cpp_file_cfo_15)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    {
        file_write_error writer;
        FT_ASSERT_EQ(0, owner.write_buffer(ft_nullptr, 0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFO-16
FT_TEST(test_cpp_file_cfo_16)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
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

// CFO-07
FT_TEST(test_cpp_file_cfo_07)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.printf("abc"));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    return (1);
}

// CFO-03
FT_TEST(test_cpp_file_cfo_03)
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
    file_test_observer observer;
    {
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.seek(1, SEEK_CUR);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-09
FT_TEST(test_cpp_file_cfo_09)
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
    file_test_observer observer;
    {
        file_write_error writer;
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.printf("abc");
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(0, status);
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-10
FT_TEST(test_cpp_file_cfo_10)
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
    file_test_observer observer;
    {
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.open(files.peer, O_CREAT | O_WRONLY);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-11
FT_TEST(test_cpp_file_cfo_11)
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
    file_test_observer observer;
    {
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.get_file_descriptor();
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(-1, status);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-12
FT_TEST(test_cpp_file_cfo_12)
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
    file_test_observer observer;
    char buffer = 73;
    {
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.read(&buffer, 1);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(-1, status);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    FT_ASSERT_EQ(73, buffer);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-13
FT_TEST(test_cpp_file_cfo_13)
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
    file_test_observer observer;
    {
        file_write_error writer;
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.write_buffer("z", 1U);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
        FT_ASSERT_EQ(-1, status);
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-14
FT_TEST(test_cpp_file_cfo_14)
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
    file_test_observer observer;
    {
        math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        owner.close();
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    FT_ASSERT_EQ(0U, observer.opens);
    FT_ASSERT_EQ(0U, observer.closes);
    FT_ASSERT_EQ(-1, observer.sought);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// CFO-17
FT_TEST(test_cpp_file_cfo_17)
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
    FT_ASSERT_EQ(FT_ERR_IO, owner.open(files.peer, O_RDWR | O_CREAT));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(-1, owner._file_descriptor);
    FT_ASSERT_EQ(2U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT(observer.closed[1] >= 0 && observer.closed[1] != fd);
    return (1);
}

// CFO-18
FT_TEST(test_cpp_file_cfo_18)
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
    char data[4] = {0, 0, 'c', 'd'};
    (void)owner.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(2, owner.read(data, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0, std::memcmp(data, "abcd", 4U));
    return (1);
}

// CFO-19
FT_TEST(test_cpp_file_cfo_19)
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
    char data[2];
    FT_ASSERT_EQ(2, owner.read(data, 2));
    char sentinel = 73;
    FT_ASSERT_EQ(0, owner.read(&sentinel, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(73, sentinel);
    return (1);
}

// CFO-20
FT_TEST(test_cpp_file_cfo_20)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(1, SEEK_CUR));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// CFO-21
FT_TEST(test_cpp_file_cfo_21)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(-1, SEEK_END));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// FILE-OWN-28
FT_TEST(test_cpp_file_file_own_28)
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
    file_test_observer observer;
    static thread_local int32_t observed;
    observed = -1;
    const auto previous = g_su_read_for_test;
    g_su_read_for_test = [](int32_t descriptor, void *, ft_size_t,
        int64_t *bytes, int32_t *system_error) -> int32_t {
        observed = descriptor;
        *bytes = -1;
        *system_error = EIO;
        return (FT_ERR_IO);
    };
    const auto status = owner.copy_to_with_buffer(files.peer, 8U);
    const auto diagnostic = owner.get_error();
    g_su_read_for_test = previous;
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(-1, diagnostic);
    FT_ASSERT_EQ(fd, observed);
    FT_ASSERT_EQ(1U, observer.opens);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT(observer.closed[0] >= 0 && observer.closed[0] != fd);
    std::error_code error;
    FT_ASSERT_EQ(0U, std::filesystem::file_size(files.peer, error));
    FT_ASSERT(!error);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}
