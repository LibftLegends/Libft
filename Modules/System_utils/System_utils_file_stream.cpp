#include "system_utils.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/pthread_internal.hpp"
#include <atomic>
#include <cstdlib>
#include <new>
#include <limits>
#include "../Basic/limits.hpp"

#ifdef LIBFT_TEST_BUILD
thread_local su_stream_test_hooks g_su_stream_test_hooks = {};

static std::atomic<ft_bool> g_force_file_stream_allocation_failure{FT_FALSE};
static thread_local int32_t g_file_stream_cleanup_close_result = FT_ERR_INVALID_STATE;
#endif

int32_t su_file_prepare_thread_safety(su_file *stream)
{
    pt_mutex    *mutex_pointer;
    int32_t         mutex_error;

    if (stream == ft_nullptr)
        return (-1);
    if (stream->mutex != ft_nullptr)
        return (0);
    mutex_pointer = new (std::nothrow) pt_mutex;
    if (mutex_pointer == ft_nullptr)
        return (-1);
    mutex_error = mutex_pointer->initialize();
    if (mutex_error != FT_ERR_SUCCESS)
    {
        delete mutex_pointer;
        return (-1);
    }
    stream->mutex = mutex_pointer;
    return (0);
}

void su_file_teardown_thread_safety(su_file *stream)
{
    if (stream == ft_nullptr)
        return ;
    if (stream->mutex == ft_nullptr)
        return ;
    (void)stream->mutex->destroy();
    delete stream->mutex;
    stream->mutex = ft_nullptr;
    return ;
}

#ifdef LIBFT_TEST_BUILD
void su_force_file_stream_allocation_failure(ft_bool should_fail)
{
    g_force_file_stream_allocation_failure.store(should_fail, std::memory_order_relaxed);
    return ;
}

int32_t su_take_file_stream_cleanup_close_result_for_test(void)
{
    const int32_t close_result = g_file_stream_cleanup_close_result;
    g_file_stream_cleanup_close_result = FT_ERR_INVALID_STATE;
    return (close_result);
}
#endif

int32_t su_file_lock(su_file *stream, ft_bool *lock_acquired)
{
    int32_t lock_error;

    if (stream == ft_nullptr || lock_acquired == ft_nullptr)
        return (-1);
    *lock_acquired = FT_FALSE;
    lock_error = pt_mutex_lock_if_not_null(stream->mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (-1);
    *lock_acquired = FT_TRUE;
    return (0);
}

void su_file_unlock(su_file *stream, ft_bool lock_acquired)
{
    if (stream == ft_nullptr)
        return ;
    if (lock_acquired == FT_FALSE)
        return ;
    (void)pt_mutex_unlock_if_not_null(stream->mutex);
    return ;
}

static su_file *create_file_stream(int32_t file_descriptor)
{
    su_file *file_stream = ft_nullptr;

    if (file_descriptor < 0)
        return (ft_nullptr);
#ifdef LIBFT_TEST_BUILD
    if (g_force_file_stream_allocation_failure.load(std::memory_order_relaxed) == FT_FALSE)
#endif
        file_stream = static_cast<su_file *>(std::malloc(sizeof(su_file)));
    if (file_stream != ft_nullptr)
    {
        file_stream->mutex = ft_nullptr;
        file_stream->closed = FT_FALSE;
        file_stream->_descriptor = file_descriptor;
        if (su_file_prepare_thread_safety(file_stream) == 0)
            return (file_stream);
        std::free(file_stream);
    }
    const int32_t close_result = cmp_close(file_descriptor);
#ifdef LIBFT_TEST_BUILD
    g_file_stream_cleanup_close_result = close_result;
#else
    (void)close_result;
#endif
    return (ft_nullptr);
}

su_file *su_fopen(const char *path_name)
{
    int32_t file_descriptor;

    if (path_name == ft_nullptr)
        return (ft_nullptr);
    file_descriptor = su_open(path_name);
    if (file_descriptor < 0)
        return (ft_nullptr);
    return (create_file_stream(file_descriptor));
}

su_file *su_fopen(const char *path_name, int32_t flags)
{
    int32_t file_descriptor;

    if (path_name == ft_nullptr)
        return (ft_nullptr);
    file_descriptor = su_open(path_name, flags);
    if (file_descriptor < 0)
        return (ft_nullptr);
    return (create_file_stream(file_descriptor));
}

su_file *su_fopen(const char *path_name, int32_t flags, mode_t mode)
{
    int32_t file_descriptor;

    if (path_name == ft_nullptr)
        return (ft_nullptr);
    file_descriptor = su_open(path_name, flags, mode);
    if (file_descriptor < 0)
        return (ft_nullptr);
    return (create_file_stream(file_descriptor));
}

int32_t su_fclose(su_file *stream)
{
    ft_bool    lock_acquired;
    int32_t     close_result;

    if (stream == ft_nullptr)
        return (-1);
    if (su_file_lock(stream, &lock_acquired) != 0)
        return (-1);
    if (stream->closed == FT_TRUE)
    {
        su_file_unlock(stream, lock_acquired);
        return (-1);
    }
    stream->closed = FT_TRUE;
    close_result = cmp_close(stream->_descriptor);
    if (close_result != 0)
    {
        stream->closed = FT_FALSE;
        su_file_unlock(stream, lock_acquired);
        return (-1);
    }
    su_file_unlock(stream, lock_acquired);
    su_file_teardown_thread_safety(stream);
    std::free(stream);
#ifdef LIBFT_TEST_BUILD
    if (g_su_stream_test_hooks.after_close)
        return (g_su_stream_test_hooks.after_close());
#endif
    return (0);
}

ft_size_t su_fread(void *buffer, ft_size_t size, ft_size_t count, su_file *stream)
{
    if (buffer == ft_nullptr || stream == ft_nullptr)
        return (0);
    if (size == 0U || count == 0U
        || (size != 1U && count > std::numeric_limits<ft_size_t>::max() / size))
        return (0);
    ft_bool lock_acquired;
    if (su_file_lock(stream, &lock_acquired) != 0)
        return (0);
    if (stream->closed == FT_TRUE)
    {
        su_file_unlock(stream, lock_acquired);
        return (0);
    }
    const ft_size_t total_size = size * count;
    ft_size_t total_read = 0U;
    char *byte_buffer = static_cast<char *>(buffer);
    auto read_bytes = su_read;
#ifdef LIBFT_TEST_BUILD
    if (g_su_stream_test_hooks.read)
        read_bytes = g_su_stream_test_hooks.read;
#endif
    while (total_read < total_size)
    {
        const int64_t bytes_read = read_bytes(stream->_descriptor,
            byte_buffer + total_read, total_size - total_read);
        if (bytes_read <= 0)
            break ;
        total_read += static_cast<ft_size_t>(bytes_read);
    }
    su_file_unlock(stream, lock_acquired);
    if (size == 1U)
        return (total_read);
    return (total_read / size);
}

ft_size_t su_fwrite(const void *buffer, ft_size_t size, ft_size_t count, su_file *stream)
{
    if (buffer == ft_nullptr || stream == ft_nullptr)
        return (0);
    if (size == 0U || count == 0U
        || (size != 1U && count > std::numeric_limits<ft_size_t>::max() / size))
        return (0);
    ft_bool lock_acquired;
    if (su_file_lock(stream, &lock_acquired) != 0)
        return (0);
    if (stream->closed == FT_TRUE)
    {
        su_file_unlock(stream, lock_acquired);
        return (0);
    }
    const int64_t bytes_written = su_write(stream->_descriptor, buffer, size * count);
    su_file_unlock(stream, lock_acquired);
    if (bytes_written < 0)
        return (0);
    if (size == 1U)
        return (static_cast<ft_size_t>(bytes_written));
    return (static_cast<ft_size_t>(bytes_written) / size);
}

static int64_t su_file_seek(su_file *stream, int64_t offset, int32_t origin)
{
    ft_bool lock_acquired;
    if (su_file_lock(stream, &lock_acquired) != 0)
        return (-1);
    int64_t position = -1;
    if (stream->closed == FT_FALSE && stream->_descriptor >= 0)
    {
#ifdef LIBFT_TEST_BUILD
        if (g_su_stream_test_hooks.seek)
            position = g_su_stream_test_hooks.seek(stream->_descriptor, offset, origin);
        else
#endif
            position = cmp_file_seek(stream->_descriptor, offset, origin);
    }
    su_file_unlock(stream, lock_acquired);
    return (position);
}

int32_t su_fseek(su_file *stream, int64_t offset, int32_t origin)
{
    if (su_file_seek(stream, offset, origin) < 0)
        return (-1);
    return (0);
}

int64_t su_ftell(su_file *stream)
{
    return (su_file_seek(stream, 0, SEEK_CUR));
}
