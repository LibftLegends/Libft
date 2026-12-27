#include "system_utils.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include "../Basic/limits.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"

#ifdef LIBFT_TEST_BUILD
# include "system_utils_service_test_hooks.hpp"
thread_local su_service_test_hooks g_su_service_hooks = {};
static ft_bool g_su_service_force_no_fork = FT_FALSE;
#endif

#ifdef LIBFT_TEST_BUILD
void su_service_force_no_fork(ft_bool enable)
{
    g_su_service_force_no_fork = enable;
    return ;
}
#endif

static int32_t su_service_redirect_standard_streams(int32_t *error_code)
{
    const char  *null_path;
    FILE        *stream;

    null_path = cmp_service_null_device_path();
#ifdef LIBFT_TEST_BUILD
    if (g_su_service_hooks.reopen)
        stream = g_su_service_hooks.reopen(null_path, "r", stdin);
    else
#endif
        stream = std::freopen(null_path, "r", stdin);
    if (stream == ft_nullptr)
    {
        int32_t local_error_code;

        if (errno != 0)
            local_error_code = cmp_map_system_error_to_ft(errno);
        else
            local_error_code = FT_ERR_IO;
        if (error_code != ft_nullptr)
            *error_code = local_error_code;
        return (-1);
    }
#ifdef LIBFT_TEST_BUILD
    if (g_su_service_hooks.reopen)
        stream = g_su_service_hooks.reopen(null_path, "w", stdout);
    else
#endif
        stream = std::freopen(null_path, "w", stdout);
    if (stream == ft_nullptr)
    {
        int32_t local_error_code;

        if (errno != 0)
            local_error_code = cmp_map_system_error_to_ft(errno);
        else
            local_error_code = FT_ERR_IO;
        if (error_code != ft_nullptr)
            *error_code = local_error_code;
        return (-1);
    }
#ifdef LIBFT_TEST_BUILD
    if (g_su_service_hooks.reopen)
        stream = g_su_service_hooks.reopen(null_path, "w", stderr);
    else
#endif
        stream = std::freopen(null_path, "w", stderr);
    if (stream == ft_nullptr)
    {
        int32_t local_error_code;

        if (errno != 0)
            local_error_code = cmp_map_system_error_to_ft(errno);
        else
            local_error_code = FT_ERR_IO;
        if (error_code != ft_nullptr)
            *error_code = local_error_code;
        return (-1);
    }
    if (error_code != ft_nullptr)
        *error_code = FT_ERR_SUCCESS;
    return (0);
}

static int32_t su_service_close_pid(int32_t descriptor)
{
#ifdef LIBFT_TEST_BUILD
    if (g_su_service_hooks.close_pid)
        return (g_su_service_hooks.close_pid(descriptor));
#endif
    return (su_close(descriptor));
}

static int32_t su_service_write_pid_file(const char *pid_file_path,
    int32_t *error_code)
{
    char    buffer[64];
    int32_t file_descriptor;
    ft_size_t  length;
    int64_t bytes_written;
    int32_t close_error;
    int32_t pid_error;

    if (pid_file_path == ft_nullptr)
    {
        if (error_code != ft_nullptr)
            *error_code = FT_ERR_SUCCESS;
        return (0);
    }
    pid_error = cmp_service_format_pid_line(buffer, sizeof(buffer), &length);
    if (pid_error != FT_ERR_SUCCESS)
    {
        if (error_code != ft_nullptr)
            *error_code = pid_error;
        return (-1);
    }
#ifdef LIBFT_TEST_BUILD
    if (g_su_service_hooks.before_open)
        g_su_service_hooks.before_open();
#endif
    file_descriptor = su_open(pid_file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_descriptor < 0)
    {
        if (error_code != ft_nullptr)
            *error_code = FT_ERR_FILE_OPEN_FAILED;
        return (-1);
    }
    bytes_written = su_write(file_descriptor, buffer, length);
    if (bytes_written < 0 || static_cast<ft_size_t>(bytes_written) != length)
    {
        (void)su_service_close_pid(file_descriptor);
        if (error_code != ft_nullptr)
            *error_code = FT_ERR_IO;
        return (-1);
    }
    close_error = su_service_close_pid(file_descriptor);
    if (close_error != 0)
    {
        if (error_code != ft_nullptr)
            *error_code = FT_ERR_IO;
        return (-1);
    }
    if (error_code != ft_nullptr)
        *error_code = FT_ERR_SUCCESS;
    return (0);
}

int32_t su_service_daemonize(const char *working_directory,
    const char *pid_file_path, ft_bool redirect_standard_streams)
{
    int32_t detach_result;

#ifdef LIBFT_TEST_BUILD
    detach_result = cmp_service_detach_process(g_su_service_force_no_fork);
#else
    detach_result = cmp_service_detach_process(FT_FALSE);
#endif
    if (detach_result != 0)
        return (detach_result);
    if (cmp_service_set_working_directory(working_directory) != 0)
        return (-1);
    if (redirect_standard_streams == FT_TRUE)
    {
        if (su_service_redirect_standard_streams(ft_nullptr) != 0)
            return (-1);
    }
    if (su_service_write_pid_file(pid_file_path, ft_nullptr) != 0)
        return (-1);
    return (0);
}

int32_t su_service_install_signal_handlers(t_su_service_signal_handler handler,
    void *user_context)
{
    return (cmp_service_install_signal_handlers(handler, user_context));
}

void su_service_clear_signal_handlers(void)
{
    cmp_service_clear_signal_handlers();
    return ;
}
