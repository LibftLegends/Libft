#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/limits.hpp"
#include <cerrno>
#include <fcntl.h>
#include <limits>
#include <sys/stat.h>
#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
# include "../../Modules/Compatebility/compatebility_io_test_hooks.hpp"
# include <windows.h>
# include <winioctl.h>
#else
# include <unistd.h>
#endif

namespace
{
struct io_fixture : filesystem_fixture
{
    int32_t fd = -1;
    int32_t ends[2] = {-1, -1};
    FILE *stream = ft_nullptr;
    int64_t bytes = -1;
    int32_t detail = -1;

    ft_bool open_file()
    {
        if (!create() || !seed(leaf))
            return (FT_FALSE);
        fd = cmp_open(leaf, O_RDWR);
        return (fd >= 0);
    }

    ft_bool open_stream()
    {
        if (!create() || !seed(leaf))
            return (FT_FALSE);
        stream = std::fopen(leaf, "rb");
        return (stream != ft_nullptr);
    }

    ft_bool pipe_stream()
    {
#if defined(_WIN32) || defined(_WIN64)
        if (_pipe(ends, 4096U, _O_BINARY) != 0)
            return (FT_FALSE);
        stream = _fdopen(ends[0], "rb");
#else
        if (pipe(ends) != 0)
            return (FT_FALSE);
        stream = fdopen(ends[0], "rb");
#endif
        if (stream == ft_nullptr)
            return (FT_FALSE);
        ends[0] = -1;
        return (FT_TRUE);
    }

#if defined(_WIN32) || defined(_WIN64)
    static constexpr ft_size_t extent = 2147483691U;

    ft_bool sparse()
    {
        if (!create())
            return (FT_FALSE);
        fd = cmp_open(leaf, O_CREAT | O_EXCL | O_RDWR);
        if (fd < 0)
            return (FT_FALSE);
        HANDLE file = reinterpret_cast<HANDLE>(_get_osfhandle(fd));
        DWORD returned = 0;
        if (!DeviceIoControl(file, FSCTL_SET_SPARSE, ft_nullptr, 0,
            ft_nullptr, 0, &returned, ft_nullptr))
            return (FT_FALSE);
        LARGE_INTEGER position = {};
        position.QuadPart = extent;
        return (SetFilePointerEx(file, position, ft_nullptr, FILE_BEGIN)
            && SetEndOfFile(file));
    }
#endif

    ~io_fixture()
    {
        if (fd >= 0)
            cmp_close(fd);
        if (stream)
            std::fclose(stream);
        if (ends[0] >= 0)
            cmp_close(ends[0]);
        if (ends[1] >= 0)
            cmp_close(ends[1]);
    }
};
}

// CIO-05
FT_TEST(test_cmp_io_contract_exclusive_collision)
{
    io_fixture p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.fd = cmp_open(p.leaf, O_CREAT | O_EXCL | O_WRONLY);
    FT_ASSERT_EQ(-1, p.fd);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#if !defined(_WIN32) && !defined(_WIN64)

// CIO-06
FT_TEST(test_cmp_io_contract_mode)
{
    io_fixture p;
    FT_ASSERT(p.create());
    const mode_t previous = umask(0027);
    p.fd = cmp_open(p.leaf, O_CREAT | O_EXCL | O_RDWR, 0765);
    umask(previous);
    FT_ASSERT(p.fd >= 0);
    struct stat data = {};
    FT_ASSERT_EQ(0, fstat(p.fd, &data));
    FT_ASSERT_EQ(0740U, data.st_mode & 0777U);
    return (1);
}
#endif

// CIO-07
FT_TEST(test_cmp_io_contract_read_null)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_read(p.fd, ft_nullptr, 3U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(0, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT_EQ(0, cmp_file_seek(p.fd, 0, SEEK_CUR));
    return (1);
}

// CIO-08
FT_TEST(test_cmp_io_contract_read_zero)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    char marker = '?';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_read(p.fd, &marker, 0U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(0, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT_EQ('?', marker);
    FT_ASSERT_EQ(0, cmp_file_seek(p.fd, 0, SEEK_CUR));
    return (1);
}

// CIO-09
FT_TEST(test_cmp_io_contract_read_eof)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT(cmp_file_seek(p.fd, 0, SEEK_END) > 0);
    char marker = '?';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_read(p.fd, &marker, 1U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(0, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT_EQ('?', marker);
    return (1);
}

// CIO-10
FT_TEST(test_cmp_io_contract_read_bytes)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    char data[4] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_read(p.fd, data, 3U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(3, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT(std::strcmp(data, "old") == 0);
    return (1);
}

// CIO-13
FT_TEST(test_cmp_io_contract_write_null)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_write(p.fd, ft_nullptr, 1U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(0, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT_EQ(0, cmp_file_seek(p.fd, 0, SEEK_CUR));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CIO-14
FT_TEST(test_cmp_io_contract_write_limit)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
#if defined(_WIN32) || defined(_WIN64)
    constexpr ft_size_t limit = FT_INT32_MAX;
#else
    constexpr ft_size_t limit = std::numeric_limits<ssize_t>::max();
#endif
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cmp_write(p.fd, "a", limit + 1U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(0, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT_EQ(0, cmp_file_seek(p.fd, 0, SEEK_CUR));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CIO-15
FT_TEST(test_cmp_io_contract_write_bytes)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_write(p.fd, "new", 3U, &p.bytes, &p.detail));
    FT_ASSERT_EQ(3, p.bytes);
    FT_ASSERT_EQ(0, p.detail);
    FT_ASSERT(p.exact("new data with a longer tail"));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CIO-19
FT_TEST(test_cmp_io_contract_handle_registered)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    HANDLE handle = cmp_retrieve_handle(p.fd);
    FT_ASSERT(handle != INVALID_HANDLE_VALUE);
    FT_ASSERT(handle == reinterpret_cast<HANDLE>(_get_osfhandle(p.fd)));
    return (1);
}

// CIO-20
FT_TEST(test_cmp_io_contract_handle_removed)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    const int32_t fd = p.fd;
    FT_ASSERT(cmp_retrieve_handle(fd) != INVALID_HANDLE_VALUE);
    const int32_t status = cmp_close(fd);
    p.fd = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(cmp_retrieve_handle(fd) == INVALID_HANDLE_VALUE);
    return (1);
}

namespace
{
thread_local HANDLE rejected_file = INVALID_HANDLE_VALUE;
thread_local int32_t attach_calls = 0;

static int32_t reject_descriptor(intptr_t handle, int32_t)
{
    ++attach_calls;
    rejected_file = reinterpret_cast<HANDLE>(handle);
    errno = EMFILE;
    return (-1);
}
}

// CIO-21
FT_TEST(test_cmp_io_contract_attach_failed)
{
    io_fixture p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    rejected_file = INVALID_HANDLE_VALUE;
    attach_calls = 0;
    const auto previous = g_cmp_attach_descriptor;
    g_cmp_attach_descriptor = reject_descriptor;
    p.fd = cmp_open(p.leaf);
    g_cmp_attach_descriptor = previous;
    const int32_t native = cmp_get_last_open_error();
    const int32_t mapped = cmp_get_last_open_error_code();
    DWORD flags = 0;
    const BOOL live = GetHandleInformation(rejected_file, &flags);
    const DWORD last = GetLastError();
    if (live && p.fd < 0)
        CloseHandle(rejected_file);
    FT_ASSERT_EQ(-1, p.fd);
    FT_ASSERT_EQ(1, attach_calls);
    FT_ASSERT(rejected_file != INVALID_HANDLE_VALUE && rejected_file != ft_nullptr);
    FT_ASSERT_EQ(EMFILE, native);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EMFILE), mapped);
    FT_ASSERT(!live && last == ERROR_INVALID_HANDLE);
    return (1);
}
#endif

// CIO-25
FT_TEST(test_cmp_io_contract_invalid_destination)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_prepare_file_copy_destination(p.fd, -1, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#if !defined(_WIN32) && !defined(_WIN64)

// CIO-26
FT_TEST(test_cmp_io_contract_invalid_source)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_prepare_file_copy_destination(-1, p.fd, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#else

// CIO-29
FT_TEST(test_cmp_io_contract_invalid_source_windows)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_prepare_file_copy_destination(-1, p.fd, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#endif

// CMF-06
FT_TEST(test_cmp_io_contract_descriptor_null_output)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_descriptor_size(p.fd, ft_nullptr));
    return (1);
}

// CMF-07
FT_TEST(test_cmp_io_contract_negative_descriptor)
{
    ft_size_t size = 123U;
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_descriptor_size(-1, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMF-08
FT_TEST(test_cmp_io_contract_empty_file)
{
    io_fixture p;
    FT_ASSERT(p.create());
    ft_size_t size = 123U;
    p.fd = cmp_open(p.leaf, O_CREAT | O_EXCL | O_RDWR);
    FT_ASSERT(p.fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_descriptor_size(p.fd, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMF-09
FT_TEST(test_cmp_io_contract_stream_null_output)
{
    io_fixture p;
    FT_ASSERT(p.open_stream());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_stream_size(p.stream, ft_nullptr));
    return (1);
}

// CMF-10
FT_TEST(test_cmp_io_contract_pipe_size)
{
    io_fixture p;
    FT_ASSERT(p.pipe_stream());
    ft_size_t size = 123U;
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_stream_size(p.stream, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMF-11
FT_TEST(test_cmp_io_contract_seek_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_stream_seek_absolute(ft_nullptr, 0U));
    return (1);
}

// CMF-12
FT_TEST(test_cmp_io_contract_seek_pipe)
{
    io_fixture p;
    FT_ASSERT(p.pipe_stream());
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_stream_seek_absolute(p.stream, 1U));
    return (1);
}

// CMF-13
FT_TEST(test_cmp_io_contract_seek_range)
{
    io_fixture p;
    FT_ASSERT(p.open_stream());
    FT_ASSERT_EQ('o', std::fgetc(p.stream));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        cmp_file_stream_seek_absolute(p.stream, std::numeric_limits<ft_size_t>::max()));
    FT_ASSERT_EQ('l', std::fgetc(p.stream));
    return (1);
}

// CMF-14
FT_TEST(test_cmp_io_contract_seek_success)
{
    io_fixture p;
    FT_ASSERT(p.open_stream());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_stream_seek_absolute(p.stream, 4U));
    FT_ASSERT_EQ('d', std::fgetc(p.stream));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMF-15
FT_TEST(test_cmp_io_contract_sparse_descriptor)
{
    io_fixture p;
    ft_size_t size = 123U;
    FT_ASSERT(p.sparse());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_descriptor_size(p.fd, &size));
    FT_ASSERT_EQ(io_fixture::extent, size);
    return (1);
}
#endif

// CMF-16
FT_TEST(test_cmp_io_contract_stat_missing)
{
    io_fixture p;
    FT_ASSERT(p.create());
    ft_size_t size = 123U;
    t_time modified = 123;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        cmp_file_get_size_and_mtime(p.leaf, &size, &modified, &p.detail));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, p.detail);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0, modified);
    return (1);
}

// CMF-18
FT_TEST(test_cmp_io_contract_stat_null)
{
    io_fixture p;
    FT_ASSERT(p.create());
    ft_size_t size = 123U;
    t_time modified = 123;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_file_get_size_and_mtime(ft_nullptr, &size, &modified, &p.detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, p.detail);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0, modified);
    return (1);
}

// CMF-17
FT_TEST(test_cmp_io_contract_stat_no_outputs)
{
    io_fixture p;
    FT_ASSERT(p.open_file());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_file_get_size_and_mtime(p.leaf, ft_nullptr, ft_nullptr, &p.detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, p.detail);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMF-19
FT_TEST(test_cmp_io_contract_sparse_metadata)
{
    io_fixture p;
    ft_size_t size = 123U;
    FT_ASSERT(p.sparse());
    t_time modified = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cmp_file_get_size_and_mtime(p.leaf, &size, &modified, &p.detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, p.detail);
    FT_ASSERT_EQ(io_fixture::extent, size);
    FT_ASSERT(modified > 0);
    return (1);
}
#endif
