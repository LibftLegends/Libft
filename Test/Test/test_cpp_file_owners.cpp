#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "test_cpp_file_fixture.hpp"
#include <limits>

// FILE-OWN-01
FT_TEST(test_cpp_file_file_own_01)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_file::initialize",
        "ft_file::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// FILE-OWN-02
FT_TEST(test_cpp_file_file_own_02)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// FILE-OWN-03
FT_TEST(test_cpp_file_file_own_03)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_test_observer observer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    FT_ASSERT_EQ(1U, observer.closes);
    return (1);
}

// FILE-OWN-04
FT_TEST(test_cpp_file_file_own_04)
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
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    return (1);
}

// FILE-OWN-05
FT_TEST(test_cpp_file_file_own_05)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(-1, owner.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    return (1);
}

// FILE-OWN-06
FT_TEST(test_cpp_file_file_own_06)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto missing = std::filesystem::path(files.peer) / "missing";
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.open(missing.string().c_str(), O_RDONLY));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(-1, owner._file_descriptor);
    return (1);
}

// FILE-OWN-07
FT_TEST(test_cpp_file_file_own_07)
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
    const auto missing = std::filesystem::path(files.peer) / "missing";
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.open(missing.string().c_str(), O_RDONLY));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-08
FT_TEST(test_cpp_file_file_own_08)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(fd, observer.closed[0]);
    FT_ASSERT(fd != owner.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, su_close(fd));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-09
FT_TEST(test_cpp_file_file_own_09)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.open(ft_nullptr, O_RDONLY));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-09a
FT_TEST(test_cpp_file_file_own_09a)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, owner.open("", O_RDONLY));
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, owner.get_error());
    FT_ASSERT_EQ(fd, owner._file_descriptor);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-10
FT_TEST(test_cpp_file_file_own_10)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    owner.close();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, su_close(fd));
    return (1);
}

// FILE-OWN-12
FT_TEST(test_cpp_file_file_own_12)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    char test_octet = 'z';
    FT_ASSERT_EQ(0, owner.read(&test_octet, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ('z', test_octet);
    return (1);
}

// FILE-OWN-13
FT_TEST(test_cpp_file_file_own_13)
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
    char test_octet = 'z';
    FT_ASSERT_EQ(-1, owner.read(ft_nullptr, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ('z', test_octet);
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-13a
FT_TEST(test_cpp_file_file_own_13a)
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
    char test_octet = 'z';
    FT_ASSERT_EQ(-1, owner.read(&test_octet, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ('z', test_octet);
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-13b
FT_TEST(test_cpp_file_file_own_13b)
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
    char test_octet = 'z';
    FT_ASSERT_EQ(-1, owner.read(&test_octet, -1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ('z', test_octet);
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-14
FT_TEST(test_cpp_file_file_own_14)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char test_octet = 'z';
    FT_ASSERT_EQ(-1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    return (1);
}

// FILE-OWN-15
FT_TEST(test_cpp_file_file_own_15)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char test_octet = 'z';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_close(fd));
    FT_ASSERT_EQ(-1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._file_descriptor == -1);
    return (1);
}

// FILE-OWN-16
FT_TEST(test_cpp_file_file_own_16)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_write_error writer;
    FT_ASSERT_EQ(-1, owner.write(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(0U, writer.calls);
    return (1);
}

// FILE-OWN-17
FT_TEST(test_cpp_file_file_own_17)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_write_error writer;
    FT_ASSERT_EQ(-1, owner.write_buffer(ft_nullptr, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(0U, writer.calls);
    return (1);
}

// FILE-OWN-18
FT_TEST(test_cpp_file_file_own_18)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_write_error writer;
    FT_ASSERT_EQ(0, owner.write_buffer("x", 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, writer.calls);
    return (1);
}

// FILE-OWN-19
FT_TEST(test_cpp_file_file_own_19)
{
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    file_write_error writer;
    FT_ASSERT_EQ(-1, owner.write_buffer("x", 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.get_error());
    FT_ASSERT_EQ(0U, writer.calls);
    return (1);
}

// FILE-OWN-22
FT_TEST(test_cpp_file_file_own_22)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    file_write_error writer;
    FT_ASSERT_EQ(-1, owner.write_buffer("x", static_cast<ft_size_t>((std::numeric_limits<ssize_t>::max)()) + 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(0U, writer.calls);
    return (1);
}

// FILE-OWN-20
FT_TEST(test_cpp_file_file_own_20)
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
        FT_ASSERT_EQ(-1, owner.write_buffer("ab", 2));
        FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
        FT_ASSERT_EQ(fd, writer.descriptor);
        FT_ASSERT_EQ(1U, writer.calls);
    }
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-21
FT_TEST(test_cpp_file_file_own_21)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto fd = owner._file_descriptor;
    FT_ASSERT(fd >= 0);
    static thread_local uint32_t calls;
    calls = 0;
    su_set_write_syscall_hook([](int32_t descriptor, const void *data, ft_size_t size) -> int64_t {
        ++calls;
        int64_t sent = 0;
        if (size > 1)
            size = 1;
        if (cmp_write(descriptor, data, size, &sent) != FT_ERR_SUCCESS)
            return (-1);
        return (sent);
    });
    const auto written = owner.write_buffer("ab", 2);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(2, written);
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// FILE-OWN-23
FT_TEST(test_cpp_file_file_own_23)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_to(files.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(65536U, heap.control.request_bytes[0]);
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// FILE-OWN-24
FT_TEST(test_cpp_file_file_own_24)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_to_with_buffer(files.leaf, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(65536U, heap.control.request_bytes[0]);
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// FILE-OWN-25
FT_TEST(test_cpp_file_file_own_25)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_to(files.leaf));
    FT_ASSERT(std::filesystem::exists(files.leaf));
    FT_ASSERT(files.exact(""));
    return (1);
}

// FILE-OWN-26
FT_TEST(test_cpp_file_file_own_26)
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
    const auto missing = std::filesystem::path(files.peer) / "missing";
    FT_ASSERT_EQ(FT_ERR_IO, owner.copy_to(missing.string().c_str()));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT(!std::filesystem::exists(missing));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-27
FT_TEST(test_cpp_file_file_own_27)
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
    {
        file_write_error writer;
        FT_ASSERT_EQ(-1, owner.copy_to(files.peer));
        FT_ASSERT_EQ(-1, owner.get_error());
        FT_ASSERT_EQ(1U, observer.opens);
        FT_ASSERT_EQ(1U, writer.calls);
        FT_ASSERT_EQ(0, std::memcmp(writer.bytes, "ab", 2));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// FILE-OWN-29
FT_TEST(test_cpp_file_file_own_29)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    file_test_observer observer;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(-1, owner.copy_to_with_buffer(files.leaf, 317));
    FT_ASSERT_EQ(-1, owner.get_error());
    FT_ASSERT_EQ(317U, heap.control.denied_size);
    FT_ASSERT_EQ(1U, observer.opens);
    FT_ASSERT_EQ(1U, observer.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_to_with_buffer(files.leaf, 317));
    FT_ASSERT(files.exact("ab"));
    return (1);
}

// FILE-OWN-30
FT_TEST(test_cpp_file_file_own_30)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.copy_to_with_buffer(ft_nullptr, 8));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(0U, observer.opens);
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// FILE-OWN-31
FT_TEST(test_cpp_file_file_own_31)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(2, owner.write("ab"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.seek(0, SEEK_SET));
    FT_ASSERT(files.seed(files.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_to_with_buffer(files.leaf, 1));
    FT_ASSERT(files.exact("ab"));
    return (1);
}
