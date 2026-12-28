#include "logger_internal.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../System/Time/time.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#include <inttypes.h>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Errno/errno.hpp"
#ifdef LIBFT_TEST_BUILD
# include "logger_file_test_hooks.hpp"
# define cmp_open logger_test_open
# define cmp_close logger_test_close
# define cmp_file_get_size_and_mtime logger_test_metadata
#endif

static int32_t logger_build_rotation_path(const ft_string &rotation_base,
    ft_size_t entry_index, ft_string &path)
{
    char index_buffer[32];

    std::snprintf(index_buffer, sizeof(index_buffer), "%" PRIu64,
        entry_index);
    path = rotation_base + index_buffer;
    if (path.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

static int32_t logger_remove_oldest_rotation(const ft_string &rotation_base,
    ft_size_t retention_count)
{
    ft_string oldest_path;
    int32_t delete_error;

    if (logger_build_rotation_path(rotation_base, retention_count,
            oldest_path) != 0)
        return (FT_ERR_INTERNAL);
    delete_error = FT_ERR_SUCCESS;
    if (cmp_file_delete(oldest_path.c_str(), &delete_error) == FT_ERR_SUCCESS)
        return (FT_ERR_SUCCESS);
    if (delete_error != FT_ERR_IO)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

static int32_t logger_shift_rotation_chain(const ft_string &rotation_base,
    ft_size_t retention_count)
{
    ft_size_t current_index;
    ft_string source_path;
    ft_string destination_path;
    int32_t move_error;

    current_index = retention_count;
    while (current_index > 1)
    {
        if (logger_build_rotation_path(rotation_base, current_index - 1,
                source_path) != 0)
            return (FT_ERR_INTERNAL);
        if (logger_build_rotation_path(rotation_base, current_index,
                destination_path) != 0)
            return (FT_ERR_INTERNAL);
        move_error = FT_ERR_SUCCESS;
        if (cmp_file_move(source_path.c_str(), destination_path.c_str(),
                &move_error) != FT_ERR_SUCCESS)
        {
            if (move_error != FT_ERR_IO)
                return (FT_ERR_INTERNAL);
        }
        current_index -= 1;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t logger_check_rotation(s_file_sink &sink, ft_bool &should_rotate)
{
    should_rotate = FT_FALSE;
    if (sink.path.empty())
        return (FT_ERR_INTERNAL);
    if (sink.max_size == 0U && sink.max_age_seconds == 0U)
        return (FT_ERR_SUCCESS);
    ft_size_t file_size = 0U;
    t_time modification_time = 0;
    t_time *modification_time_out = ft_nullptr;
    if (sink.max_age_seconds != 0U)
        modification_time_out = &modification_time;
    if (cmp_file_get_size_and_mtime(sink.path.c_str(), &file_size,
            modification_time_out, ft_nullptr) != FT_ERR_SUCCESS)
        return (FT_ERR_INTERNAL);
    if (sink.retention_count == 0U || sink.retention_count > 1024U)
        sink.retention_count = 1U;
    if (sink.max_size != 0U && file_size >= sink.max_size)
        should_rotate = FT_TRUE;
    if (sink.max_age_seconds != 0U)
    {
        const t_time current_time = time_now();
        if (current_time == static_cast<t_time>(-1))
            return (FT_ERR_INTERNAL);
        if (current_time >= modification_time
            && static_cast<uint64_t>(current_time) - static_cast<uint64_t>(modification_time)
                >= sink.max_age_seconds)
            should_rotate = FT_TRUE;
    }
    return (FT_ERR_SUCCESS);
}

static void logger_execute_rotation(s_file_sink *sink)
{
    ft_string rotation_base;
    ft_string rotated_path;
    int32_t close_result;
    int32_t reopen_flags;
    int32_t rotation_errno = 0;
    ft_size_t retention_count;
    ft_bool rotation_failed = FT_FALSE;

    retention_count = sink->retention_count;
    reopen_flags = O_CREAT | O_WRONLY | O_APPEND;
    if (retention_count > 0)
    {
        rotation_base = sink->path + ".";
        if (rotation_base.get_error() != FT_ERR_SUCCESS)
        {
            rotation_failed = FT_TRUE;
            rotation_errno = ENAMETOOLONG;
        }
        else if (logger_remove_oldest_rotation(rotation_base, retention_count) != 0)
        {
            rotation_failed = FT_TRUE;
            rotation_errno = (errno != 0) ? errno : ENAMETOOLONG;
        }
        if (rotation_failed == FT_FALSE
            && logger_shift_rotation_chain(rotation_base, retention_count) != 0)
        {
            rotation_failed = FT_TRUE;
            rotation_errno = (errno != 0) ? errno : ENAMETOOLONG;
        }
        rotated_path = sink->path + ".1";
        if (rotated_path.get_error() != FT_ERR_SUCCESS)
        {
            rotation_failed = FT_TRUE;
            rotation_errno = ENAMETOOLONG;
        }
        else if (rotation_failed == FT_FALSE
            && cmp_file_move(sink->path.c_str(), rotated_path.c_str(), ft_nullptr) != FT_ERR_SUCCESS)
        {
            rotation_failed = FT_TRUE;
            rotation_errno = (errno != 0) ? errno : ENAMETOOLONG;
        }
    }
    else
    {
        reopen_flags = O_CREAT | O_WRONLY | O_TRUNC | O_APPEND;
    }
    if (rotation_failed != FT_FALSE && retention_count > 0)
        goto cleanup;
    close_result = cmp_close(sink->file_descriptor);
    if (close_result == -1)
    {
        sink->file_descriptor = -1;
        goto cleanup;
    }
    sink->file_descriptor = -1;
    sink->file_descriptor = cmp_open(sink->path.c_str(), reopen_flags, 0644);
    if (sink->file_descriptor == -1)
        goto cleanup;
    if (rotation_failed != FT_FALSE && rotation_errno != 0)
        errno = rotation_errno;

cleanup:
    if (rotation_failed != FT_FALSE && sink->file_descriptor != -1 && rotation_errno != 0)
        errno = rotation_errno;
    return ;
}

int32_t logger_write_rotating_file(s_file_sink *sink, const char *message)
{
    ft_bool acquired = FT_FALSE;
    if (file_sink_lock(sink, &acquired) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_bool should_rotate = FT_FALSE;
    int32_t error = logger_check_rotation(*sink, should_rotate);
    if (error != FT_ERR_SUCCESS)
        error = FT_ERR_INVALID_OPERATION;
    if (error == FT_ERR_SUCCESS)
        error = logger_write_file_unlocked(*sink, message);
    if (error == FT_ERR_SUCCESS && should_rotate == FT_FALSE
        && (sink->max_size != 0U || sink->max_age_seconds != 0U))
    {
        if (logger_check_rotation(*sink, should_rotate) != FT_ERR_SUCCESS)
            error = FT_ERR_INVALID_OPERATION;
    }
    if (error == FT_ERR_SUCCESS && should_rotate == FT_TRUE)
    {
        logger_execute_rotation(sink);
        if (sink->file_descriptor == -1)
            error = FT_ERR_IO;
    }
    file_sink_unlock(sink, acquired);
    return (error);
}

void ft_log_rotate(s_file_sink *sink)
{
    ft_bool acquired = FT_FALSE;
    if (file_sink_lock(sink, &acquired) != FT_ERR_SUCCESS)
        return ;
    ft_bool should_rotate = FT_FALSE;
    if (logger_check_rotation(*sink, should_rotate) == FT_ERR_SUCCESS
        && should_rotate == FT_TRUE)
        logger_execute_rotation(sink);
    file_sink_unlock(sink, acquired);
    return ;
}
