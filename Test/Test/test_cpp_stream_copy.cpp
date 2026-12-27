#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "test_cpp_file_fixture.hpp"
#include "../../Modules/CPP_class/class_file_stream.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include <climits>

extern thread_local ft_size_t (*stream_write_window_for_test)(const char *, ft_size_t);

namespace
{
struct copy_read_probe
{
    static inline thread_local copy_read_probe *current = ft_nullptr;
    t_su_read_syscall_hook previous = g_su_read_for_test;
    uint32_t calls = 0;
    ft_size_t observed = 0;
    ft_bool clamp;

    explicit copy_read_probe(ft_bool stop) : clamp(stop)
    {
        current = this;
        g_su_read_for_test = [](int32_t descriptor, void *data, ft_size_t count,
            int64_t *bytes, int32_t *system_error) -> int32_t {
            ++current->calls;
            current->observed = count;
            if (current->clamp)
            {
                *bytes = 0;
                *system_error = 0;
                return (FT_ERR_SUCCESS);
            }
            return (cmp_read(descriptor, data, count, bytes, system_error));
        };
    }

    ~copy_read_probe()
    {
        g_su_read_for_test = previous;
        current = ft_nullptr;
    }
};
}

// CFC-01
FT_TEST(test_cpp_file_cfc_01)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    const auto previous = g_cma_alloc_limit.load();
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const auto status = ft_file_stream_copy(source, target, 8U);
    const auto failure = g_cma_malloc_failure_for_test;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(previous));
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT(failure.phase && std::strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(8U, failure.size);
    FT_ASSERT_EQ(0, cmp_file_seek(from, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_END));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy(source, target, 8U));
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abc"));
    return (1);
}

// CFC-02
FT_TEST(test_cpp_file_cfc_02)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    const auto previous = g_cma_alloc_limit.load();
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const auto status = ft_file_stream_copy(source, target, 0U);
    const auto failure = g_cma_malloc_failure_for_test;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(previous));
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT(failure.phase && std::strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(ft_file_default_buffer_size(), failure.size);
    FT_ASSERT_EQ(0, cmp_file_seek(from, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_END));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy(source, target, 0U));
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abc"));
    return (1);
}

// CFC-03
FT_TEST(test_cpp_file_cfc_03)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    FT_ASSERT_EQ(-1, ft_file_stream_copy_into_buffer(source, target, ft_nullptr, 2U));
    FT_ASSERT_EQ(0, cmp_file_seek(from, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_CUR));
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFC-04
FT_TEST(test_cpp_file_cfc_04)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char test_octet = 73;
    FT_ASSERT_EQ(-1, ft_file_stream_copy_into_buffer(source, target, &test_octet, 0U));
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(0, cmp_file_seek(from, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, cmp_file_seek(to, 0, SEEK_CUR));
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFC-05
FT_TEST(test_cpp_file_cfc_05)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_WRONLY | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[3] = {};
    FT_ASSERT_EQ(-1, ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch)));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, source.get_error());
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFC-06
FT_TEST(test_cpp_file_cfc_06)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[3] = {};
    static thread_local uint32_t calls;
    static thread_local ft_size_t sizes[2];
    calls = 0U;
    su_set_write_syscall_hook([](int32_t, const void *, ft_size_t size) -> int64_t {
        if (calls < 2U)
            sizes[calls] = size;
        ++calls;
        if (calls == 1U)
            return (1);
        errno = EIO;
        return (-1);
    });
    const auto status = ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch));
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(3U, sizes[0]);
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(2U, sizes[1]);
    FT_ASSERT_EQ(3, cmp_file_seek(from, 0, SEEK_CUR));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch)));
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abc"));
    return (1);
}

// CFC-07
FT_TEST(test_cpp_file_cfc_07)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[3] = {};
    static thread_local uint32_t calls;
    static thread_local ft_size_t sizes[2];
    calls = 0U;
    su_set_write_syscall_hook([](int32_t, const void *, ft_size_t size) -> int64_t {
        if (calls < 2U)
            sizes[calls] = size;
        ++calls;
        return (0);
    });
    const auto status = ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch));
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(3U, sizes[0]);
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFS-05
FT_TEST(test_cpp_file_cfs_05)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[3] = {};
    {
        file_write_error writer;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch)));
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFS-07
FT_TEST(test_cpp_file_cfs_07)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(5, source.write("abcde"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[2];
    copy_read_probe reads(FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch)));
    FT_ASSERT_EQ(4U, reads.calls);
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abcde"));
    return (1);
}

// CFS-08
FT_TEST(test_cpp_file_cfs_08)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    char scratch[3] = {};
    static thread_local uint32_t calls;
    static thread_local const char *addresses[2];
    static thread_local ft_size_t sizes[2];
    calls = 0U;
    const auto previous = stream_write_window_for_test;
    stream_write_window_for_test = [](const char *bytes, ft_size_t count) -> ft_size_t {
        if (calls < 2U)
        {
            addresses[calls] = bytes;
            sizes[calls] = count;
        }
        ++calls;
        if (calls == 1U)
            return (1U);
        return (count);
    };
    const auto status = ft_file_stream_copy_into_buffer(source, target, scratch, sizeof(scratch));
    stream_write_window_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT(addresses[0] == scratch && addresses[1] == scratch + 1U);
    FT_ASSERT_EQ(3U, sizes[0]);
    FT_ASSERT_EQ(2U, sizes[1]);
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abc"));
    return (1);
}

// CFS-10
FT_TEST(test_cpp_file_cfs_10)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(3, source.write("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    copy_read_probe reads(FT_TRUE);
    char test_octet = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_stream_copy_into_buffer(source, target, &test_octet, static_cast<ft_size_t>(INT_MAX) + 1U));
    FT_ASSERT_EQ(1U, reads.calls);
    FT_ASSERT_EQ(INT_MAX, reads.observed);
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFS-11
FT_TEST(test_cpp_file_cfs_11)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(5, source.write("abcde"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        copy_read_probe reads(FT_FALSE);
        FT_ASSERT_EQ(0, ft_file_stream_copy(source, target, 0U));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(ft_file_default_buffer_size(), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(2U, reads.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abcde"));
    return (1);
}

// CFS-12
FT_TEST(test_cpp_file_cfs_12)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(5, source.write("abcde"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        copy_read_probe reads(FT_FALSE);
        FT_ASSERT_EQ(0, ft_file_stream_copy(source, target, 2U));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(2U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(4U, reads.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact("abcde"));
    return (1);
}

// CFS-14
FT_TEST(test_cpp_file_cfs_14)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_WRONLY | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(5, source.write("abcde"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        copy_read_probe reads(FT_FALSE);
        FT_ASSERT_EQ(-1, ft_file_stream_copy(source, target, 2U));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(2U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, reads.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFS-15
FT_TEST(test_cpp_file_cfs_15)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    FT_ASSERT_EQ(5, source.write("abcde"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.seek(0, SEEK_SET));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        copy_read_probe reads(FT_FALSE);
        file_write_error writer;
        FT_ASSERT_EQ(-1, ft_file_stream_copy(source, target, 2U));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(2U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, reads.calls);
        FT_ASSERT_EQ(to, writer.descriptor);
        FT_ASSERT_EQ(1U, writer.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}

// CFS-16
FT_TEST(test_cpp_file_cfs_16)
{
    filesystem_fixture files;
    FT_ASSERT(files.create());
    ft_file source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(files.peer, O_RDWR | O_CREAT | O_TRUNC));
    ft_file target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.open(files.leaf, O_RDWR | O_CREAT | O_TRUNC));
    const auto from = source.get_file_descriptor();
    const auto to = target.get_file_descriptor();
    FT_ASSERT(from >= 0 && to >= 0);
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        copy_read_probe reads(FT_FALSE);
        file_write_error writer;
        FT_ASSERT_EQ(0, ft_file_stream_copy(source, target, 2U));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(2U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, reads.calls);
        FT_ASSERT_EQ(0U, writer.calls);
    }
    FT_ASSERT_EQ(from, source.get_file_descriptor());
    FT_ASSERT_EQ(to, target.get_file_descriptor());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(files.exact(""));
    return (1);
}
