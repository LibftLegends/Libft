#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include <cstdio>
#include <cstring>
#include <cerrno>
#include <fcntl.h>
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
#else
# include <unistd.h>
#endif

namespace
{
struct su_boundary_fixture
{
    char path[96] = {};
    su_file *file = ft_nullptr;
    ft_bool owned = FT_FALSE;

    ft_bool prepare(const char *data = "abcd", int32_t flags = O_RDWR)
    {
#if defined(_WIN32) || defined(_WIN64)
        const int32_t pid = _getpid();
#else
        const int32_t pid = getpid();
#endif
        std::snprintf(path, sizeof(path), "libft_stream_boundary_%d.tmp", pid);
        FILE *seed = std::fopen(path, "wbx");
        if (!seed)
            return (FT_FALSE);
        owned = FT_TRUE;
        const ft_size_t size = std::strlen(data);
        const ft_size_t written = std::fwrite(data, 1U, size, seed);
        if (std::fclose(seed) != 0 || written != size)
            return (FT_FALSE);
        file = su_fopen(path, flags);
        return (file && file->mutex && file->_descriptor >= 0);
    }

    int32_t close_stream(void)
    {
        const int32_t result = su_fclose(file);
        if (result == 0)
            file = ft_nullptr;
        return (result);
    }

    ft_bool finish(const char *expected)
    {
        if (close_stream() != 0)
            return (FT_FALSE);
        FILE *saved = std::fopen(path, "rb");
        if (!saved)
            return (FT_FALSE);
        char bytes[16] = {};
        const ft_size_t count = std::fread(bytes, 1U, sizeof(bytes), saved);
        const ft_bool complete = std::feof(saved) && !std::ferror(saved);
        return (std::fclose(saved) == 0 && complete
            && count == std::strlen(expected) && std::memcmp(bytes, expected, count) == 0);
    }

    ~su_boundary_fixture()
    {
        if (file)
            (void)close_stream();
        if (owned)
            (void)std::remove(path);
    }
};
}

// SFS-L01
FT_TEST(test_system_utils_stream_native_bad_descriptor)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const int32_t descriptor = fixture.file->_descriptor;
    FT_ASSERT_EQ(0, su_close(descriptor));
    const int32_t status = fixture.close_stream();
    FT_ASSERT_EQ(-1, status);
    const ft_bool intact = !fixture.file->closed && fixture.file->_descriptor == descriptor;
    fixture.file->_descriptor = su_open(fixture.path, O_RDWR);
    FT_ASSERT(fixture.file->_descriptor >= 0);
    FT_ASSERT(fixture.finish("abcd"));
    FT_ASSERT(intact);
    return (1);
}

// SFS-L02
FT_TEST(test_system_utils_stream_closed_close)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    fixture.file->closed = FT_TRUE;
    const auto result = fixture.close_stream();
    FT_ASSERT(fixture.file && fixture.file->closed);
    fixture.file->closed = FT_FALSE;
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L03
FT_TEST(test_system_utils_stream_closed_read)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    char buffer[] = "??";
    fixture.file->closed = FT_TRUE;
    const auto result = su_fread(buffer, 1U, 2U, fixture.file);
    FT_ASSERT(fixture.file && fixture.file->closed);
    fixture.file->closed = FT_FALSE;
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(0, ft_strcmp(buffer, "??"));
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L04
FT_TEST(test_system_utils_stream_closed_write)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    fixture.file->closed = FT_TRUE;
    const auto result = su_fwrite("xx", 1U, 2U, fixture.file);
    FT_ASSERT(fixture.file && fixture.file->closed);
    fixture.file->closed = FT_FALSE;
    FT_ASSERT_EQ(0, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L05
FT_TEST(test_system_utils_stream_closed_seek)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    fixture.file->closed = FT_TRUE;
    const auto result = su_fseek(fixture.file, 3, SEEK_SET);
    FT_ASSERT(fixture.file && fixture.file->closed);
    fixture.file->closed = FT_FALSE;
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L06
FT_TEST(test_system_utils_stream_closed_tell)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    fixture.file->closed = FT_TRUE;
    const auto result = su_ftell(fixture.file);
    FT_ASSERT(fixture.file && fixture.file->closed);
    fixture.file->closed = FT_FALSE;
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L07
FT_TEST(test_system_utils_stream_lock_denied_close)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = fixture.close_stream();
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-M01
FT_TEST(test_system_utils_stream_lock_denied_read)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    char buffer[] = "??";
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = su_fread(buffer, 1U, 2U, fixture.file);
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(0, ft_strcmp(buffer, "??"));
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-M02
FT_TEST(test_system_utils_stream_lock_denied_write)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = su_fwrite("xx", 1U, 2U, fixture.file);
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-M03
FT_TEST(test_system_utils_stream_lock_denied_seek)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = su_fseek(fixture.file, 3, SEEK_SET);
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-M04
FT_TEST(test_system_utils_stream_lock_denied_tell)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    const int32_t descriptor = fixture.file->_descriptor;
    pt_mutex *mutex = fixture.file->mutex;
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = su_ftell(fixture.file);
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!fixture.file->closed && fixture.file->mutex == mutex);
    FT_ASSERT_EQ(descriptor, fixture.file->_descriptor);
    FT_ASSERT_EQ(1, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-L08
FT_TEST(test_system_utils_stream_prepare_twice)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    pt_mutex *original = fixture.file->mutex;
    FT_ASSERT_EQ(0, su_file_prepare_thread_safety(fixture.file));
    FT_ASSERT_EQ(original, fixture.file->mutex);
    return (1);
}

// SFS-L09
FT_TEST(test_system_utils_stream_teardown_unprepared)
{
    su_file stream = {};
    stream._descriptor = 123;
    stream.closed = FT_TRUE;
    su_file_teardown_thread_safety(&stream);
    FT_ASSERT_EQ(ft_nullptr, stream.mutex);
    FT_ASSERT_EQ(123, stream._descriptor);
    FT_ASSERT(stream.closed);
    return (1);
}

// SFS-M05
FT_TEST(test_system_utils_stream_lock_denied_direct)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    ft_bool acquired = FT_TRUE;
    const int32_t previous = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = su_file_lock(fixture.file, &acquired);
    pt_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(0, su_file_lock(fixture.file, &acquired));
    su_file_unlock(fixture.file, acquired);
    FT_ASSERT(acquired);
    return (1);
}

// SFS-M06
FT_TEST(test_system_utils_stream_lock_null)
{
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(-1, su_file_lock(ft_nullptr, &acquired));
    FT_ASSERT(acquired);
    return (1);
}

// SFS-M07
FT_TEST(test_system_utils_stream_lock_null_output)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(-1, su_file_lock(fixture.file, ft_nullptr));
    FT_ASSERT_EQ(0, su_file_lock(fixture.file, &acquired));
    su_file_unlock(fixture.file, acquired);
    FT_ASSERT(acquired);
    return (1);
}

// SFS-M08
FT_TEST(test_system_utils_stream_lock_without_mutex)
{
    su_file stream = {};
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(0, su_file_lock(&stream, &acquired));
    FT_ASSERT(acquired);
    su_file_unlock(&stream, acquired);
    FT_ASSERT_EQ(ft_nullptr, stream.mutex);
    return (1);
}

// SFS-M09
FT_TEST(test_system_utils_stream_unlock_false)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(0, su_file_lock(fixture.file, &acquired));
    su_file_unlock(fixture.file, FT_FALSE);
    const ft_bool held = fixture.file->mutex->is_owned_by_thread(pt_thread_self());
    su_file_unlock(fixture.file, acquired);
    FT_ASSERT(held);
    FT_ASSERT(!fixture.file->mutex->is_owned_by_thread(pt_thread_self()));
    return (1);
}

// SFS-M10
FT_TEST(test_system_utils_stream_prepare_null)
{
    FT_ASSERT_EQ(-1, su_file_prepare_thread_safety(ft_nullptr));
    return (1);
}

// SFS-O01
FT_TEST(test_system_utils_stream_zero_read)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare("abcd", O_RDWR));
    char buffer[] = "!!!!!!";
    FT_ASSERT_EQ(0U, su_fread(buffer, 2U, 0U, fixture.file));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "!!!!!!", 6U));
    FT_ASSERT_EQ(0, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-O03
FT_TEST(test_system_utils_stream_read_elements)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare("abcd", O_RDWR));
    char buffer[] = "!!!!!!";
    FT_ASSERT_EQ(2U, su_fread(buffer, 2U, 2U, fixture.file));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abcd!!", 6U));
    FT_ASSERT_EQ(4, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-O04
FT_TEST(test_system_utils_stream_read_partial)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare("abcde", O_RDWR));
    char buffer[] = "!!!!!!";
    FT_ASSERT_EQ(2U, su_fread(buffer, 2U, 3U, fixture.file));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abcde!", 6U));
    FT_ASSERT_EQ(5, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcde"));
    return (1);
}

// SFS-O05
FT_TEST(test_system_utils_stream_empty_read)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare("", O_RDWR));
    char buffer[] = "!!!!!!";
    FT_ASSERT_EQ(0U, su_fread(buffer, 2U, 3U, fixture.file));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "!!!!!!", 6U));
    FT_ASSERT_EQ(0, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish(""));
    return (1);
}

// SFS-O06
FT_TEST(test_system_utils_stream_read_write_only)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare("abcd", O_WRONLY));
    char buffer[] = "!!!!!!";
    FT_ASSERT_EQ(0U, su_fread(buffer, 2U, 2U, fixture.file));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "!!!!!!", 6U));
    FT_ASSERT_EQ(0, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-O02
FT_TEST(test_system_utils_stream_zero_write)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0U, su_fwrite("WXYZ", 2U, 0U, fixture.file));
    FT_ASSERT_EQ(0, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("abcd"));
    return (1);
}

// SFS-O07
FT_TEST(test_system_utils_stream_write_elements)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(2U, su_fwrite("WXYZ", 2U, 2U, fixture.file));
    FT_ASSERT_EQ(4, su_ftell(fixture.file));
    FT_ASSERT(fixture.finish("WXYZ"));
    return (1);
}

static thread_local int32_t g_stream_calls;
static thread_local int32_t g_stream_descriptor;
static thread_local ft_bool g_stream_partial;
static thread_local ft_bool g_stream_arguments;

static int64_t stream_reject_write(int32_t descriptor, const void *buffer, ft_size_t size)
{
    ++g_stream_calls;
    if (descriptor != g_stream_descriptor || g_stream_calls > 2)
        g_stream_arguments = FT_FALSE;
    if (g_stream_calls == 1)
    {
        if (size != 4U || std::memcmp(buffer, "WXYZ", 4U) != 0)
            g_stream_arguments = FT_FALSE;
        if (g_stream_partial && g_stream_arguments)
        {
            int64_t written = 0;
            if (cmp_write(descriptor, buffer, 2U, &written) == FT_ERR_SUCCESS)
                return (written);
        }
    }
    else if (size != 2U || std::memcmp(buffer, "YZ", 2U) != 0)
        g_stream_arguments = FT_FALSE;
    errno = EIO;
    return (-1);
}

// SFS-O08
FT_TEST(test_system_utils_stream_partial_write_error)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare(""));
    g_stream_calls = 0;
    g_stream_descriptor = fixture.file->_descriptor;
    g_stream_arguments = FT_TRUE;
    g_stream_partial = FT_TRUE;
    su_set_write_syscall_hook(stream_reject_write);
    const ft_size_t result = su_fwrite("WXYZ", 2U, 2U, fixture.file);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT(g_stream_arguments);
    FT_ASSERT_EQ(g_stream_descriptor, fixture.file->_descriptor);
    FT_ASSERT(!fixture.file->closed);
    FT_ASSERT_EQ(2, g_stream_calls);
    FT_ASSERT(fixture.finish("WX"));
    return (1);
}

// SU-G01a
FT_TEST(test_system_utils_stream_write_retry)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare(""));
    g_stream_calls = 0;
    g_stream_descriptor = fixture.file->_descriptor;
    g_stream_arguments = FT_TRUE;
    g_stream_partial = FT_FALSE;
    su_set_write_syscall_hook(stream_reject_write);
    const ft_size_t result = su_fwrite("WXYZ", 2U, 2U, fixture.file);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT(g_stream_arguments);
    FT_ASSERT_EQ(g_stream_descriptor, fixture.file->_descriptor);
    FT_ASSERT(!fixture.file->closed);
    FT_ASSERT_EQ(1, g_stream_calls);
    FT_ASSERT_EQ(0, su_ftell(fixture.file));
    FT_ASSERT_EQ(2U, su_fwrite("WXYZ", 2U, 2U, fixture.file));
    FT_ASSERT(fixture.finish("WXYZ"));
    return (1);
}

// SFS-O09
FT_TEST(test_system_utils_stream_seek_current)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_CUR));
    char next_character = 0;
    FT_ASSERT_EQ(1U, su_fread(&next_character, 1U, 1U, fixture.file));
    FT_ASSERT_EQ('c', next_character);
    return (1);
}

// SFS-O10
FT_TEST(test_system_utils_stream_seek_end)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    FT_ASSERT_EQ(0, su_fseek(fixture.file, -1, SEEK_END));
    char next_character = 0;
    FT_ASSERT_EQ(1U, su_fread(&next_character, 1U, 1U, fixture.file));
    FT_ASSERT_EQ('d', next_character);
    return (1);
}

// SFS-O11
FT_TEST(test_system_utils_stream_seek_negative)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, su_fseek(fixture.file, 1, SEEK_SET));
    FT_ASSERT_EQ(-1, su_fseek(fixture.file, -1, SEEK_SET));
    char next_character = 0;
    FT_ASSERT_EQ(1U, su_fread(&next_character, 1U, 1U, fixture.file));
    FT_ASSERT_EQ('b', next_character);
    return (1);
}

// SFS-O12
FT_TEST(test_system_utils_stream_missing_flags)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, fixture.close_stream());
    FT_ASSERT_EQ(0, std::remove(fixture.path));
    fixture.owned = FT_FALSE;
    fixture.file = su_fopen(fixture.path, O_RDONLY);
    FT_ASSERT_EQ(ft_nullptr, fixture.file);
    return (1);
}

// SFS-O13
FT_TEST(test_system_utils_stream_missing_mode)
{
    su_boundary_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, fixture.close_stream());
    FT_ASSERT_EQ(0, std::remove(fixture.path));
    fixture.owned = FT_FALSE;
    fixture.file = su_fopen(fixture.path, O_RDONLY, 0600);
    FT_ASSERT_EQ(ft_nullptr, fixture.file);
    return (1);
}
