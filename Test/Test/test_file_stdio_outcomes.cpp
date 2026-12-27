#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "test_filesystem_requests.hpp"
#include "../../Modules/File/file_stdio_test_hooks.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <fcntl.h>

namespace
{
struct file_io_probe : filesystem_fixture
{
    inline static thread_local file_io_probe *active = ft_nullptr;
    FILE *stream = ft_nullptr;
    int32_t descriptor = -1;
    char events[16] = {};
    ft_size_t count = 0U;
    ft_size_t writes = 0U;
    const char *payload = "data";
    int32_t scenario = 0;
    ft_bool valid = FT_TRUE;
    path_requests requests;

    void record(char event, FILE *file)
    {
        if (!stream)
            stream = file;
        if (stream != file || count >= sizeof(events) - 1U)
            valid = FT_FALSE;
        else
            events[count++] = event;
    }

    static int32_t seek(FILE *file, long offset, int32_t origin)
    {
        if (offset != 0L)
            active->valid = FT_FALSE;
        if (origin == SEEK_END)
        {
            active->record('E', file);
            if (active->scenario == 6)
                return (-1);
        }
        else
        {
            active->record('S', file);
            if (origin != SEEK_SET)
                active->valid = FT_FALSE;
            if (active->scenario == 8)
                return (-1);
        }
        return (std::fseek(file, offset, origin));
    }

    static long tell(FILE *file)
    {
        active->record('T', file);
        if (active->scenario == 7)
            return (-1L);
        return (std::ftell(file));
    }

    static ft_size_t read(char *buffer, ft_size_t size, FILE *file)
    {
        active->record('R', file);
        if (size != 4U)
            active->valid = FT_FALSE;
        if (active->scenario == 9 && std::fseek(file, 2L, SEEK_SET) != 0)
            active->valid = FT_FALSE;
        if (active->scenario == 12)
        {
            // Reopen the private fixture write-only so fread sets the error flag.
            FILE *reopened = std::freopen(active->leaf, "wb", file);
            if (!reopened)
            {
                active->stream = ft_nullptr;
                active->valid = FT_FALSE;
                return (0U);
            }
            active->stream = reopened;
            file = reopened;
        }
        const ft_size_t received = std::fread(buffer, 1U, size, file);
        if (active->scenario == 9)
            active->valid = active->valid && received == 2U && std::feof(file)
                && !std::ferror(file) && std::memcmp(buffer, "ta", 2U) == 0;
        else if (active->scenario == 12)
            active->valid = active->valid && !received && std::ferror(file) && !std::feof(file);
        else if (received != 4U || std::memcmp(buffer, "data", 4U) != 0)
            active->valid = FT_FALSE;
        return (received);
    }

    static int32_t close_stream(FILE *file)
    {
        if (active->scenario == 12 && !active->stream)
            return (EOF);
        active->record('C', file);
        if (active->scenario == 17 && active->requests.count != 1U)
            active->valid = FT_FALSE;
        if (std::fclose(file) != 0)
            active->valid = FT_FALSE;
        if (active->scenario == 10 || active->scenario == 17
            || active->scenario == 19 || active->scenario == 23)
            return (EOF);
        return (0);
    }

    ft_bool read_failure(int32_t number, const char *order, int32_t expected)
    {
        scenario = number;
        ft_string output;
        if (!create() || file_write_all(leaf, payload, 4U) != FT_ERR_SUCCESS
            || output.initialize("old") != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (number == 4 && output.enable_thread_safety() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const char *original = output.c_str();
        ft_size_t deny = 0U;
        if (number == 17)
            deny = 1U;
        if (!requests.begin(deny))
            return (FT_FALSE);
        active = this;
        g_file_stdio.seek = seek;
        g_file_stdio.tell = tell;
        g_file_stdio.close = close_stream;
        file_read_all_read_for_test = read;
        const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
        if (number == 4)
            pt_recursive_mutex_fail_lock_for_test = output._mutex;
        const int32_t status = file_read_all(leaf, output);
        pt_recursive_mutex_fail_lock_for_test = previous;
        file_read_all_read_for_test = ft_nullptr;
        g_file_stdio = {};
        active = ft_nullptr;
        const ft_bool retained = output.c_str() == original && ft_strcmp(output.c_str(), "old") == 0;
        if (!retained)
            (void)output.destroy();
        if (number >= 6 && number <= 8)
            valid = requests.verify({}, 0U) && valid;
        else
            valid = requests.verify({5U}, 0U) && valid;
        return (valid && retained && status == expected && ft_strcmp(events, order) == 0);
    }

    ft_bool check_progress(const void *data, ft_size_t size)
    {
        ++writes;
        if (writes > 2U)
            return (FT_FALSE);
        const ft_size_t offset = (writes - 1U) * 2U;
        return (data == payload + offset && size == 4U - offset);
    }

    static std::size_t write_bytes(const void *data, std::size_t size,
        std::size_t count, FILE *file)
    {
        active->record('W', file);
        if (size != 1U || !active->check_progress(data, count))
        {
            active->valid = FT_FALSE;
            return (0U);
        }
        if (active->scenario == 18 || active->scenario == 23
            || (active->scenario == 22 && active->writes == 2U))
            return (0U);
        if (active->scenario == 19)
            return (std::fwrite(data, size, count, file));
        return (std::fwrite(data, size, 2U, file));
    }

    ft_bool write_file(int32_t number, const char *order, int32_t expected,
        const char *contents)
    {
        if (!create())
            return (FT_FALSE);
        scenario = number;
        active = this;
        g_file_stdio.write = write_bytes;
        g_file_stdio.close = close_stream;
        const int32_t status = file_write_all(leaf, payload, 4U);
        g_file_stdio = {};
        active = ft_nullptr;
        return (valid && status == expected && ft_strcmp(events, order) == 0
            && exact(contents));
    }

    static int32_t write_descriptor(int32_t fd, const char *data,
        ft_size_t size, int64_t *written)
    {
        if (fd != active->descriptor || !active->check_progress(data, size))
        {
            active->valid = FT_FALSE;
            return (FT_ERR_IO);
        }
        if (active->scenario == 9)
        {
            *written = 0;
            return (FT_ERR_SUCCESS);
        }
        if (active->scenario == 11 && active->writes == 2U)
            return (FT_ERR_TERMINATED);
        return (cmp_write(fd, data, 2U, written));
    }

    ft_bool borrowed(int32_t number, int32_t expected, ft_size_t calls, const char *contents)
    {
        if (!create())
            return (FT_FALSE);
        scenario = number;
        if (number == 10)
        {
            if (file_write_all(leaf, "seed", 4U) != FT_ERR_SUCCESS)
                return (FT_FALSE);
            descriptor = cmp_open(leaf, O_RDONLY);
        }
        else
            descriptor = cmp_open(leaf, O_CREAT | O_EXCL | O_RDWR, 0600);
        if (descriptor < 0)
            return (FT_FALSE);
        active = this;
        if (number != 10)
            file_replace_test_hooks::write = write_descriptor;
        const int32_t status = file_write_all_to_descriptor(descriptor, payload, 4U);
        file_replace_test_hooks::write = ft_nullptr;
        active = ft_nullptr;
        const ft_bool usable = su_lseek(descriptor, 0, SEEK_SET) == 0;
        const int32_t closed = cmp_close(descriptor);
        return (valid && usable && closed == FT_ERR_SUCCESS && writes == calls
            && status == expected && exact(contents));
    }
};
}

// FIO-06
FT_TEST(test_file_stdio_read_seek_end)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(6, "EC", FT_ERR_IO));
    return (1);
}

// FIO-07
FT_TEST(test_file_stdio_read_tell)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(7, "ETC", FT_ERR_IO));
    return (1);
}

// FIO-08
FT_TEST(test_file_stdio_read_rewind)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(8, "ETSC", FT_ERR_IO));
    return (1);
}

// FIO-09
FT_TEST(test_file_stdio_read_short_eof)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(9, "ETSRC", FT_ERR_IO));
    return (1);
}

// FIO-10
FT_TEST(test_file_stdio_read_close)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(10, "ETSRC", FT_ERR_IO));
    return (1);
}

// FSI-04
FT_TEST(test_file_stdio_read_adopt_lock)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(4, "ETSRC", FT_ERR_SYS_MUTEX_LOCK_FAILED));
    return (1);
}

// FSI-07
FT_TEST(test_file_stdio_read_allocation_precedes_close)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(17, "ETSC", FT_ERR_NO_MEMORY));
    return (1);
}

// FSI-12
FT_TEST(test_file_stdio_read_read_error)
{
    file_io_probe probe;
    FT_ASSERT(probe.read_failure(12, "ETSRC", FT_ERR_IO));
    return (1);
}

// FIO-18
FT_TEST(test_file_stdio_write_zero)
{
    file_io_probe probe;
    FT_ASSERT(probe.write_file(18, "WC", FT_ERR_IO, ""));
    return (1);
}

// FIO-19
FT_TEST(test_file_stdio_write_close)
{
    file_io_probe probe;
    FT_ASSERT(probe.write_file(19, "WC", EOF, "data"));
    return (1);
}

// FSI-01
FT_TEST(test_file_stdio_write_partial)
{
    file_io_probe probe;
    FT_ASSERT(probe.write_file(21, "WWC", FT_ERR_SUCCESS, "data"));
    return (1);
}

// FSI-02
FT_TEST(test_file_stdio_write_partial_then_zero)
{
    file_io_probe probe;
    FT_ASSERT(probe.write_file(22, "WWC", FT_ERR_IO, "da"));
    return (1);
}

// FSI-03
FT_TEST(test_file_stdio_write_zero_then_close_error)
{
    file_io_probe probe;
    FT_ASSERT(probe.write_file(23, "WC", FT_ERR_IO, ""));
    return (1);
}

// FSI-08
FT_TEST(test_file_stdio_descriptor_partial)
{
    file_io_probe probe;
    FT_ASSERT(probe.borrowed(8, FT_ERR_SUCCESS, 2U, "data"));
    return (1);
}

// FSI-09
FT_TEST(test_file_stdio_descriptor_zero)
{
    file_io_probe probe;
    FT_ASSERT(probe.borrowed(9, FT_ERR_IO, 1U, ""));
    return (1);
}

// FSI-10
FT_TEST(test_file_stdio_descriptor_read_only)
{
    file_io_probe probe;
    FT_ASSERT(probe.borrowed(10, FT_ERR_INVALID_HANDLE, 0U, "seed"));
    return (1);
}

// FSI-11
FT_TEST(test_file_stdio_descriptor_error_after_prefix)
{
    file_io_probe probe;
    FT_ASSERT(probe.borrowed(11, FT_ERR_TERMINATED, 2U, "da"));
    return (1);
}

// FSI-05
FT_TEST(test_file_stdio_adopt_fresh)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(fixture.leaf, "data", 4U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(fixture.leaf, output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "data", 5U));
    return (1);
}

// FSI-06
FT_TEST(test_file_stdio_adopt_destroyed)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(fixture.leaf, "data", 4U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(fixture.leaf, output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "data", 5U));
    return (1);
}

// FIO-05
FT_TEST(test_file_stdio_read_buffer_denied)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(fixture.leaf, "data", 4U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const char *saved = output.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    g_cma_malloc_failure_for_test = {};
    const int32_t status = file_read_all(fixture.leaf, output);
    const cma_malloc_failure denied = g_cma_malloc_failure_for_test;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(5U, denied.size);
    FT_ASSERT_EQ(1U, denied.allocation_limit);
    FT_ASSERT(denied.phase && ft_strcmp(denied.phase, "allocation limit") == 0);
    FT_ASSERT(saved == output.c_str() && ft_strcmp(saved, "keep") == 0);
    return (1);
}

// FIO-13
FT_TEST(test_file_stdio_write_null_path)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_write_all(ft_nullptr, "data", 4U));
    return (1);
}

// FIO-16
FT_TEST(test_file_stdio_write_truncate)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT(fixture.seed(fixture.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(fixture.leaf, "new", 3U));
    FT_ASSERT(fixture.exact("new"));
    return (1);
}

// FIO-17
FT_TEST(test_file_stdio_write_missing_parent)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, file_write_all(fixture.nested, "x", 1U));
    FT_ASSERT(!std::filesystem::exists(fixture.nested));
    return (1);
}

// FPH-04
FT_TEST(test_file_stdio_empty_path_value)
{
    ft_string *value = file_path_normalize("");
    FT_ASSERT(value != ft_nullptr);
    const ft_bool empty = value->is_initialised() && value->empty() && value->c_str()[0] == 0;
    delete value;
    FT_ASSERT(empty);
    return (1);
}
