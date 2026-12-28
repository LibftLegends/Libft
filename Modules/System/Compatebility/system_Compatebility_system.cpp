#include "compatebility_internal.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../System_utils/system_utils.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cstdlib>
#include <ctime>
#include <cerrno>
#include <cstring>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

const char *cmp_service_null_device_path(void)
{
#if defined(_WIN32) || defined(_WIN64)
    return ("NUL");
#else
    return ("/dev/null");
#endif
}

uint64_t cmp_get_process_id(void) noexcept
{
#if defined(_WIN32) || defined(_WIN64)
    return (static_cast<uint64_t>(_getpid()));
#else
    return (static_cast<uint64_t>(getpid()));
#endif
}

int32_t cmp_service_format_pid_line(char *buffer, ft_size_t buffer_size,
    ft_size_t *length_out)
{
    if (!buffer || buffer_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    constexpr ft_size_t MAX_PID_DIGITS = 20U;
    char line[MAX_PID_DIGITS + 1U];
    const auto converted = std::to_chars(line, line + MAX_PID_DIGITS, cmp_get_process_id());
    *converted.ptr = '\n';
    const ft_size_t length = static_cast<ft_size_t>(converted.ptr - line) + 1U;
    ft_size_t copy_length = length;
    if (copy_length >= buffer_size)
        copy_length = buffer_size - 1U;
    (void)ft_memcpy(buffer, line, copy_length);
    buffer[copy_length] = '\0';
    if (copy_length != length)
        return (FT_ERR_IO);
    if (length_out != ft_nullptr)
        *length_out = length;
    return (FT_ERR_SUCCESS);
}

#if defined(LIBFT_TEST_BUILD)
void cmp_set_force_unsetenv_result(int32_t result, int32_t errno_value);
void cmp_clear_force_unsetenv_result(void);
void cmp_set_force_unsetenv_windows_errors(int32_t last_error, int32_t socket_error);
void cmp_set_force_putenv_result(int32_t result, int32_t errno_value);
void cmp_clear_force_putenv_result(void);
void cmp_set_force_putenv_windows_error(int32_t last_error);
void cmp_set_force_cpu_count_success(uint32_t cpu_count);
void cmp_set_force_cpu_count_failure(int32_t errno_value);
void cmp_clear_force_cpu_count_result(void);
void cmp_set_force_total_memory_success(uint64_t memory_size);
void cmp_set_force_total_memory_failure(int32_t errno_value);
#if defined(_WIN32) || defined(_WIN64)
void cmp_set_force_total_memory_windows_failure(uint64_t last_error);
#endif
void cmp_clear_force_total_memory_result(void);
#endif

#if defined(_WIN32) || defined(_WIN64)
# include <winsock2.h>
# include <windows.h>
# include <sysinfoapi.h>
# include <process.h>
#else
# include <unistd.h>
# if defined(__APPLE__) && defined(__MACH__)
#  include <sys/types.h>
#  include <sys/sysctl.h>
# endif
#endif

#if defined(LIBFT_TEST_BUILD)
static int32_t global_force_unsetenv_enabled = 0;
static int32_t global_force_unsetenv_result = 0;
static int32_t global_force_unsetenv_errno_value = 0;
static int32_t global_force_putenv_enabled = 0;
static int32_t global_force_putenv_result = 0;
static int32_t global_force_putenv_errno_value = 0;
#if defined(_WIN32) || defined(_WIN64)
static int32_t global_force_unsetenv_last_error = 0;
static int32_t global_force_unsetenv_socket_error = 0;
static int32_t global_force_putenv_last_error = 0;
#endif
static int32_t global_force_cpu_count_enabled = 0;
static int32_t global_force_cpu_count_should_fail = 0;
static uint32_t global_force_cpu_count_value = 0;
static int32_t global_force_cpu_count_errno_value = 0;
static int32_t global_force_total_memory_enabled = 0;
static int32_t global_force_total_memory_should_fail = 0;
static uint64_t global_force_total_memory_value = 0;
static int32_t global_force_total_memory_errno_value = 0;
#if defined(_WIN32) || defined(_WIN64)
static uint64_t global_force_total_memory_last_error = 0;
#endif
#endif

struct cmp_system_error_mapping
{
    int32_t native_error;
    int32_t libft_error;
};

template <int32_t First, int32_t Last, ft_size_t MappingCount>
static constexpr std::array<int32_t, Last - First + 1> cmp_make_system_error_table(
    const cmp_system_error_mapping (&mappings)[MappingCount])
{
    std::array<int32_t, Last - First + 1> table{};
    ft_size_t index = 0;
    while (index < MappingCount)
    {
        const cmp_system_error_mapping &mapping = mappings[index];
        if (mapping.native_error >= First && mapping.native_error <= Last)
        {
            const ft_size_t offset = static_cast<ft_size_t>(mapping.native_error - First);
            // Native error constants can alias. Preserve the first mapping.
            if (table[offset] == FT_ERR_SUCCESS)
                table[offset] = mapping.libft_error;
        }
        ++index;
    }
    return (table);
}

static int32_t cmp_system_error_with_offset(int32_t error_code)
{
    if (error_code > FT_INT32_MAX - ERRNO_OFFSET)
        return (FT_ERR_OUT_OF_RANGE);
    return (error_code + ERRNO_OFFSET);
}

#if defined(_WIN32) || defined(_WIN64)
static constexpr cmp_system_error_mapping WINDOWS_ERROR_MAPPINGS[] =
{
    {WSAEINTR, FT_ERR_INVALID_STATE},
    {WSAEWOULDBLOCK, FT_ERR_INVALID_STATE},
    {WSAEINPROGRESS, FT_ERR_INVALID_STATE},
    {WSAEALREADY, FT_ERR_INVALID_STATE},
    {WSAENOTSOCK, FT_ERR_INVALID_HANDLE},
    {WSAEDESTADDRREQ, FT_ERR_INVALID_ARGUMENT},
    {WSAEMSGSIZE, FT_ERR_INVALID_ARGUMENT},
    {WSAEPROTOTYPE, FT_ERR_INVALID_ARGUMENT},
    {WSAENOPROTOOPT, FT_ERR_INVALID_ARGUMENT},
    {WSAEPROTONOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {WSAESOCKTNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {WSAEOPNOTSUPP, FT_ERR_INVALID_OPERATION},
    {WSAEPFNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {WSAEAFNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {WSAEADDRINUSE, FT_ERR_ALREADY_EXISTS},
    {WSAEADDRNOTAVAIL, FT_ERR_NOT_FOUND},
    {WSAENETDOWN, FT_ERR_IO},
    {WSAENETUNREACH, FT_ERR_IO},
    {WSAENETRESET, FT_ERR_IO},
    {WSAECONNABORTED, FT_ERR_IO},
    {WSAECONNRESET, FT_ERR_IO},
    {WSAENOBUFS, FT_ERR_NO_MEMORY},
    {WSAEISCONN, FT_ERR_INVALID_STATE},
    {WSAENOTCONN, FT_ERR_INVALID_STATE},
    {WSAESHUTDOWN, FT_ERR_INVALID_STATE},
    {WSAETOOMANYREFS, FT_ERR_FULL},
    {WSAETIMEDOUT, FT_ERR_IO},
    {WSAECONNREFUSED, FT_ERR_SOCKET_CONNECT_FAILED},
    {WSAEHOSTDOWN, FT_ERR_IO},
    {WSAEHOSTUNREACH, FT_ERR_IO},
    {WSAEPROCLIM, FT_ERR_FULL},
    {WSAEUSERS, FT_ERR_FULL},
    {WSAEDQUOT, FT_ERR_FULL},
    {WSAESTALE, FT_ERR_IO},
    {WSAEREMOTE, FT_ERR_IO},
    {WSAEDISCON, FT_ERR_IO},
    {WSASYSNOTREADY, FT_ERR_INVALID_STATE},
    {WSAVERNOTSUPPORTED, FT_ERR_UNSUPPORTED_TYPE},
    {WSANOTINITIALISED, FT_ERR_INVALID_STATE},
    {WSAHOST_NOT_FOUND, FT_ERR_SOCKET_RESOLVE_NO_NAME},
    {WSATRY_AGAIN, FT_ERR_SOCKET_RESOLVE_AGAIN},
    {WSANO_RECOVERY, FT_ERR_SOCKET_RESOLVE_FAIL},
    {WSANO_DATA, FT_ERR_SOCKET_RESOLVE_NO_NAME},
    {ERROR_FILE_NOT_FOUND, FT_ERR_NOT_FOUND},
    {ERROR_PATH_NOT_FOUND, FT_ERR_NOT_FOUND},
#if defined(ERROR_FILENAME_EXCED_RANGE)
    {ERROR_FILENAME_EXCED_RANGE, FT_ERR_OUT_OF_RANGE},
#endif
    {EACCES, FT_ERR_INVALID_OPERATION},
    {EPERM, FT_ERR_INVALID_OPERATION},
    {EBADF, FT_ERR_INVALID_HANDLE},
    {ERROR_ACCESS_DENIED, FT_ERR_INVALID_OPERATION},
    {ERROR_SHARING_VIOLATION, FT_ERR_INVALID_OPERATION},
    {ERROR_LOCK_VIOLATION, FT_ERR_INVALID_OPERATION},
    {ERROR_ALREADY_EXISTS, FT_ERR_ALREADY_EXISTS},
    {ERROR_FILE_EXISTS, FT_ERR_ALREADY_EXISTS},
    {ERROR_INVALID_HANDLE, FT_ERR_INVALID_HANDLE},
    {ERROR_NOT_ENOUGH_MEMORY, FT_ERR_NO_MEMORY},
    {ERROR_OUTOFMEMORY, FT_ERR_NO_MEMORY},
    {ERROR_DISK_FULL, FT_ERR_FULL},
#if defined(ERROR_TOO_MANY_OPEN_FILES)
    {ERROR_TOO_MANY_OPEN_FILES, FT_ERR_FULL},
#endif
    {ERROR_HANDLE_EOF, FT_ERR_END_OF_FILE},
    {ERROR_INVALID_PARAMETER, FT_ERR_INVALID_ARGUMENT},
    {ERROR_INVALID_NAME, FT_ERR_INVALID_PATH},
#if defined(ERROR_BAD_PATHNAME)
    {ERROR_BAD_PATHNAME, FT_ERR_INVALID_PATH},
#endif
    {EINVAL, FT_ERR_INVALID_OPERATION},
    {ERROR_BROKEN_PIPE, FT_ERR_IO},
    {ERROR_GEN_FAILURE, FT_ERR_IO},
    {ETIMEDOUT, FT_ERR_IO},
};

static int32_t cmp_translate_windows_error(int32_t error_code)
{
    constexpr int32_t WIN32_TABLE_MAX = 255;
    static constexpr auto WIN32_ERRORS = cmp_make_system_error_table<0, WIN32_TABLE_MAX>(WINDOWS_ERROR_MAPPINGS);
    static constexpr auto SOCKET_ERRORS = cmp_make_system_error_table<WSAEINTR, WSAEDISCON>(WINDOWS_ERROR_MAPPINGS);
    static constexpr auto RESOLVER_ERRORS = cmp_make_system_error_table<WSAHOST_NOT_FOUND, WSANO_DATA>(WINDOWS_ERROR_MAPPINGS);

    int32_t translated = FT_ERR_SUCCESS;
    if (error_code >= 0 && error_code <= WIN32_TABLE_MAX)
        translated = WIN32_ERRORS[static_cast<ft_size_t>(error_code)];
    else if (error_code >= WSAEINTR && error_code <= WSAEDISCON)
        translated = SOCKET_ERRORS[static_cast<ft_size_t>(error_code - WSAEINTR)];
    else if (error_code >= WSAHOST_NOT_FOUND && error_code <= WSANO_DATA)
        translated = RESOLVER_ERRORS[static_cast<ft_size_t>(error_code - WSAHOST_NOT_FOUND)];
#if defined(ERROR_NO_SYSTEM_RESOURCES)
    else if (error_code == ERROR_NO_SYSTEM_RESOURCES)
        translated = FT_ERR_FULL;
#endif
    if (translated != FT_ERR_SUCCESS)
        return (translated);
    return (cmp_system_error_with_offset(error_code));
}
#else
static constexpr cmp_system_error_mapping POSIX_ERROR_MAPPINGS[] =
{
    {EINTR, FT_ERR_INVALID_STATE},
    {EAGAIN, FT_ERR_INVALID_STATE},
    {EWOULDBLOCK, FT_ERR_INVALID_STATE},
    {EINPROGRESS, FT_ERR_INVALID_STATE},
    {EALREADY, FT_ERR_INVALID_STATE},
    {ENOENT, FT_ERR_NOT_FOUND},
    {ENOTDIR, FT_ERR_INVALID_OPERATION},
    {EISDIR, FT_ERR_INVALID_OPERATION},
    {EACCES, FT_ERR_INVALID_OPERATION},
    {EPERM, FT_ERR_INVALID_OPERATION},
    {EINVAL, FT_ERR_INVALID_OPERATION},
#if defined(EFAULT)
    {EFAULT, FT_ERR_INVALID_POINTER},
#endif
#if defined(E2BIG)
    {E2BIG, FT_ERR_INVALID_ARGUMENT},
#endif
    {EDOM, FT_ERR_INVALID_ARGUMENT},
    {ESRCH, FT_ERR_NOT_FOUND},
    {EEXIST, FT_ERR_ALREADY_EXISTS},
    {EBUSY, FT_ERR_INVALID_STATE},
    {ECHILD, FT_ERR_NOT_FOUND},
#if defined(EDEADLK)
    {EDEADLK, FT_ERR_INVALID_STATE},
#endif
    {EADDRINUSE, FT_ERR_ALREADY_EXISTS},
    {EADDRNOTAVAIL, FT_ERR_NOT_FOUND},
    {EBADF, FT_ERR_INVALID_HANDLE},
#if defined(ENODEV)
    {ENODEV, FT_ERR_NOT_FOUND},
#endif
#if defined(ENXIO)
    {ENXIO, FT_ERR_NOT_FOUND},
#endif
    {ENOENT, FT_ERR_NOT_FOUND},
#if defined(ENFILE)
    {ENFILE, FT_ERR_FULL},
#endif
    {EMFILE, FT_ERR_FULL},
#if defined(EFBIG)
    {EFBIG, FT_ERR_FULL},
#endif
#if defined(ENOLCK)
    {ENOLCK, FT_ERR_INVALID_STATE},
#endif
    {ENOTSOCK, FT_ERR_INVALID_HANDLE},
#if defined(ENOTTY)
    {ENOTTY, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ENOTBLK)
    {ENOTBLK, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ESPIPE)
    {ESPIPE, FT_ERR_INVALID_OPERATION},
#endif
    {EDESTADDRREQ, FT_ERR_INVALID_ARGUMENT},
    {EMSGSIZE, FT_ERR_INVALID_ARGUMENT},
    {EPROTOTYPE, FT_ERR_INVALID_ARGUMENT},
    {ENOPROTOOPT, FT_ERR_INVALID_ARGUMENT},
    {EPROTONOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {ESOCKTNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {EOPNOTSUPP, FT_ERR_INVALID_OPERATION},
#if defined(ENOTSUP)
    {ENOTSUP, FT_ERR_INVALID_OPERATION},
#endif
    {EPFNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
    {EAFNOSUPPORT, FT_ERR_UNSUPPORTED_TYPE},
#if defined(ENAMETOOLONG)
    {ENAMETOOLONG, FT_ERR_OUT_OF_RANGE},
#endif
#if defined(ELOOP)
    {ELOOP, FT_ERR_INVALID_OPERATION},
#endif
    {ENOBUFS, FT_ERR_NO_MEMORY},
    {ENOMEM, FT_ERR_NO_MEMORY},
    {EIO, FT_ERR_IO},
#if defined(ENODATA)
    {ENODATA, FT_ERR_IO},
#endif
#if defined(ETIME)
    {ETIME, FT_ERR_IO},
#endif
#if defined(EBADMSG)
    {EBADMSG, FT_ERR_IO},
#endif
#if defined(EMULTIHOP)
    {EMULTIHOP, FT_ERR_IO},
#endif
#if defined(EPROTO)
    {EPROTO, FT_ERR_IO},
#endif
#if defined(EREMOTEIO)
    {EREMOTEIO, FT_ERR_IO},
#endif
#if defined(ENONET)
    {ENONET, FT_ERR_IO},
#endif
    {ENOSPC, FT_ERR_FULL},
#if defined(EOVERFLOW)
    {EOVERFLOW, FT_ERR_OUT_OF_RANGE},
#endif
    {ERANGE, FT_ERR_OUT_OF_RANGE},
#if defined(EILSEQ)
    {EILSEQ, FT_ERR_INVALID_ARGUMENT},
#endif
#if defined(ECANCELED)
    {ECANCELED, FT_ERR_TERMINATED},
#endif
#if defined(ENOSYS)
    {ENOSYS, FT_ERR_UNSUPPORTED_TYPE},
#endif
#if defined(ENOLINK)
    {ENOLINK, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ENOSTR)
    {ENOSTR, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ENOSR)
    {ENOSR, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ENOTEMPTY)
    {ENOTEMPTY, FT_ERR_INVALID_OPERATION},
#endif
#if defined(EROFS)
    {EROFS, FT_ERR_INVALID_OPERATION},
#endif
#if defined(EXDEV)
    {EXDEV, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ETXTBSY)
    {ETXTBSY, FT_ERR_INVALID_OPERATION},
#endif
#if defined(EUCLEAN)
    {EUCLEAN, FT_ERR_INVALID_OPERATION},
#endif
#if defined(ENOTUNIQ)
    {ENOTUNIQ, FT_ERR_ALREADY_EXISTS},
#endif
#if defined(EOWNERDEAD)
    {EOWNERDEAD, FT_ERR_INVALID_STATE},
#endif
#if defined(ENOTRECOVERABLE)
    {ENOTRECOVERABLE, FT_ERR_INVALID_STATE},
#endif
#if defined(ERFKILL)
    {ERFKILL, FT_ERR_INVALID_STATE},
#endif
#if defined(EHWPOISON)
    {EHWPOISON, FT_ERR_INVALID_STATE},
#endif
#if defined(EIDRM)
    {EIDRM, FT_ERR_NOT_FOUND},
#endif
    {ENETDOWN, FT_ERR_IO},
    {ENETUNREACH, FT_ERR_IO},
    {ENETRESET, FT_ERR_IO},
    {ECONNABORTED, FT_ERR_IO},
    {ECONNRESET, FT_ERR_IO},
    {ETIMEDOUT, FT_ERR_IO},
    {ECONNREFUSED, FT_ERR_SOCKET_CONNECT_FAILED},
    {EHOSTDOWN, FT_ERR_IO},
    {EHOSTUNREACH, FT_ERR_IO},
#if defined(EPROCLIM)
    {EPROCLIM, FT_ERR_FULL},
#endif
#if defined(EUSERS)
    {EUSERS, FT_ERR_FULL},
#endif
#if defined(EDQUOT)
    {EDQUOT, FT_ERR_FULL},
#endif
#if defined(ESTALE)
    {ESTALE, FT_ERR_IO},
#endif
#if defined(EREMOTE)
    {EREMOTE, FT_ERR_IO},
#endif
    {EISCONN, FT_ERR_INVALID_STATE},
    {ENOTCONN, FT_ERR_INVALID_STATE},
    {ESHUTDOWN, FT_ERR_INVALID_STATE},
    {ETOOMANYREFS, FT_ERR_FULL},
    {EPIPE, FT_ERR_IO},
};

static int32_t cmp_translate_posix_error(int32_t error_code)
{
    constexpr int32_t POSIX_TABLE_LIMIT = 4095;
    static constexpr int32_t POSIX_MAX_MAPPED_ERROR = []() constexpr
    {
        int32_t highest = 0;
        ft_size_t index = 0;
        while (index < sizeof(POSIX_ERROR_MAPPINGS) / sizeof(POSIX_ERROR_MAPPINGS[0]))
        {
            highest = std::max(highest, POSIX_ERROR_MAPPINGS[index].native_error);
            ++index;
        }
        return (highest);
    }();
    static constexpr int32_t POSIX_TABLE_MAX = std::min(POSIX_MAX_MAPPED_ERROR, POSIX_TABLE_LIMIT);
    static constexpr auto POSIX_ERRORS =
        cmp_make_system_error_table<0, POSIX_TABLE_MAX>(POSIX_ERROR_MAPPINGS);
    if (error_code >= 0 && error_code <= POSIX_TABLE_MAX)
    {
        const int32_t translated = POSIX_ERRORS[static_cast<ft_size_t>(error_code)];
        if (translated != FT_ERR_SUCCESS)
            return (translated);
    }
    else if (error_code > POSIX_TABLE_MAX && error_code <= POSIX_MAX_MAPPED_ERROR)
    {
        // Keep mappings on targets whose errno constants fall outside the table.
        ft_size_t index = 0;
        while (index < sizeof(POSIX_ERROR_MAPPINGS) / sizeof(POSIX_ERROR_MAPPINGS[0]))
        {
            const auto &mapping = POSIX_ERROR_MAPPINGS[index];
            if (mapping.native_error == error_code)
                return (mapping.libft_error);
            ++index;
        }
    }
    return (cmp_system_error_with_offset(error_code));
}
#endif

int32_t cmp_map_system_error_to_ft(int32_t error_code)
{
    if (error_code == 0)
        return (FT_ERR_SUCCESS);
#if defined(_WIN32) || defined(_WIN64)
    return (cmp_translate_windows_error(error_code));
#else
    return (cmp_translate_posix_error(error_code));
#endif
}

int32_t cmp_decode_errno_offset_error(int32_t error_code)
{
    int32_t normalized_error;

    if (error_code < ERRNO_OFFSET)
    {
        return (error_code);
    }
    normalized_error = cmp_map_system_error_to_ft(error_code - ERRNO_OFFSET);
    return (normalized_error);
}

#if defined(LIBFT_TEST_BUILD)
void cmp_set_force_unsetenv_result(int32_t result, int32_t errno_value)
{
    global_force_unsetenv_enabled = 1;
    global_force_unsetenv_result = result;
    global_force_unsetenv_errno_value = errno_value;
#if defined(_WIN32) || defined(_WIN64)
    global_force_unsetenv_last_error = 0;
    global_force_unsetenv_socket_error = 0;
#endif
    return ;
}

void cmp_clear_force_unsetenv_result(void)
{
    global_force_unsetenv_enabled = 0;
    return ;
}

void cmp_set_force_putenv_result(int32_t result, int32_t errno_value)
{
    global_force_putenv_enabled = 1;
    global_force_putenv_result = result;
    global_force_putenv_errno_value = errno_value;
#if defined(_WIN32) || defined(_WIN64)
    global_force_putenv_last_error = 0;
#endif
    return ;
}

void cmp_clear_force_putenv_result(void)
{
    global_force_putenv_enabled = 0;
    return ;
}

void cmp_set_force_unsetenv_windows_errors(int32_t last_error, int32_t socket_error)
{
#if defined(_WIN32) || defined(_WIN64)
    global_force_unsetenv_last_error = last_error;
    global_force_unsetenv_socket_error = socket_error;
#else
    (void)last_error;
    (void)socket_error;
#endif
    return ;
}

void cmp_set_force_putenv_windows_error(int32_t last_error)
{
#if defined(_WIN32) || defined(_WIN64)
    global_force_putenv_last_error = last_error;
#else
    (void)last_error;
#endif
    return ;
}

void cmp_set_force_cpu_count_success(uint32_t cpu_count)
{
    global_force_cpu_count_enabled = 1;
    global_force_cpu_count_should_fail = 0;
    global_force_cpu_count_value = cpu_count;
    global_force_cpu_count_errno_value = 0;
    return ;
}

void cmp_set_force_cpu_count_failure(int32_t errno_value)
{
    global_force_cpu_count_enabled = 1;
    global_force_cpu_count_should_fail = 1;
    global_force_cpu_count_errno_value = errno_value;
    global_force_cpu_count_value = 0;
    return ;
}

void cmp_clear_force_cpu_count_result(void)
{
    global_force_cpu_count_enabled = 0;
    global_force_cpu_count_should_fail = 0;
    global_force_cpu_count_value = 0;
    global_force_cpu_count_errno_value = 0;
    return ;
}

void cmp_set_force_total_memory_success(uint64_t memory_size)
{
    global_force_total_memory_enabled = 1;
    global_force_total_memory_should_fail = 0;
    global_force_total_memory_value = memory_size;
    global_force_total_memory_errno_value = 0;
#if defined(_WIN32) || defined(_WIN64)
    global_force_total_memory_last_error = 0;
#endif
    return ;
}

void cmp_set_force_total_memory_failure(int32_t errno_value)
{
    global_force_total_memory_enabled = 1;
    global_force_total_memory_should_fail = 1;
    global_force_total_memory_errno_value = errno_value;
    global_force_total_memory_value = 0;
#if defined(_WIN32) || defined(_WIN64)
    global_force_total_memory_last_error = 0;
#endif
    return ;
}

#if defined(_WIN32) || defined(_WIN64)
void cmp_set_force_total_memory_windows_failure(uint64_t last_error)
{
    global_force_total_memory_enabled = 1;
    global_force_total_memory_should_fail = 1;
    global_force_total_memory_last_error = last_error;
    global_force_total_memory_errno_value = 0;
    global_force_total_memory_value = 0;
    return ;
}
#endif

void cmp_clear_force_total_memory_result(void)
{
    global_force_total_memory_enabled = 0;
    global_force_total_memory_should_fail = 0;
    global_force_total_memory_value = 0;
    global_force_total_memory_errno_value = 0;
#if defined(_WIN32) || defined(_WIN64)
    global_force_total_memory_last_error = 0;
#endif
    return ;
}
#endif

int32_t cmp_secure_memzero(void *buffer, ft_size_t length)
{
    if (buffer == ft_nullptr)
    {
        return (FT_ERR_INVALID_POINTER);
    }
    if (length == 0)
    {
        return (FT_ERR_SUCCESS);
    }
#if defined(_WIN32) || defined(_WIN64)
    SecureZeroMemory(buffer, length);
    return (FT_ERR_SUCCESS);
#else
    volatile unsigned char *volatile byte_pointer;

    byte_pointer = reinterpret_cast<volatile unsigned char *>(buffer);
    while (length > 0)
    {
        *byte_pointer = 0;
        byte_pointer = byte_pointer + 1;
        length = length - 1;
    }
    return (FT_ERR_SUCCESS);
#endif
}

static int32_t cmp_environment_map_last_error(void)
{
#if defined(_WIN32) || defined(_WIN64)
    int32_t system_error;

    system_error = static_cast<int32_t>(GetLastError());
    if (system_error != 0)
        return (cmp_map_system_error_to_ft(system_error));
    system_error = WSAGetLastError();
    if (system_error != 0)
        return (cmp_map_system_error_to_ft(system_error));
    if (errno != 0)
        return (cmp_map_system_error_to_ft(errno));
    return (FT_ERR_INVALID_ARGUMENT);
#else
    if (errno != 0)
        return (cmp_map_system_error_to_ft(errno));
    return (FT_ERR_INVALID_ARGUMENT);
#endif
}

#ifdef LIBFT_TEST_BUILD
thread_local int32_t (*cmp_setenv_for_test)(const char *, const char *, int32_t) = ft_nullptr;
#endif

int32_t cmp_setenv(const char *name, const char *value, int32_t overwrite)
{
    if (name == ft_nullptr || value == ft_nullptr)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
    if (name[0] == '\0' || ft_strchr(name, '=') != ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
#if defined(_WIN32) || defined(_WIN64)
    if (!overwrite && getenv(name) != ft_nullptr)
    {
        return (FT_ERR_SUCCESS);
    }
    errno = 0;
    SetLastError(0);
    WSASetLastError(0);
    int32_t result;
#ifdef LIBFT_TEST_BUILD
    if (cmp_setenv_for_test)
        result = cmp_setenv_for_test(name, value, overwrite);
    else
#endif
        result = _putenv_s(name, value);
    if (result != 0)
    {
        if (errno == 0)
            errno = result;
        return (cmp_environment_map_last_error());
    }
    return (FT_ERR_SUCCESS);
#else
    errno = 0;
    int32_t result;
#ifdef LIBFT_TEST_BUILD
    if (cmp_setenv_for_test)
        result = cmp_setenv_for_test(name, value, overwrite);
    else
#endif
        result = setenv(name, value, overwrite);
    if (result != 0)
    {
        return (cmp_environment_map_last_error());
    }
    return (FT_ERR_SUCCESS);
#endif
}

int32_t cmp_unsetenv(const char *name)
{
    if (name == ft_nullptr)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
#if defined(_WIN32) || defined(_WIN64)
#if defined(LIBFT_TEST_BUILD)
    if (global_force_unsetenv_enabled != 0)
    {
        errno = global_force_unsetenv_errno_value;
        SetLastError(global_force_unsetenv_last_error);
        WSASetLastError(global_force_unsetenv_socket_error);
        return (global_force_unsetenv_result);
    }
#endif
    errno = 0;
    SetLastError(0);
    WSASetLastError(0);
    int32_t result = _putenv_s(name, "");
    if (result != 0)
    {
        if (errno == 0)
            errno = result;
        return (-1);
    }
    return (FT_ERR_SUCCESS);
#else
#if defined(LIBFT_TEST_BUILD)
    if (global_force_unsetenv_enabled != 0)
    {
        errno = global_force_unsetenv_errno_value;
        return (global_force_unsetenv_result);
    }
#endif
    errno = 0;
    int32_t result = unsetenv(name);
    if (result != 0)
    {
        return (result);
    }
    return (FT_ERR_SUCCESS);
#endif
}

int32_t cmp_putenv(char *string)
{
    int32_t result;

    if (string == ft_nullptr)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
#if defined(LIBFT_TEST_BUILD)
    if (global_force_putenv_enabled != 0)
    {
        errno = global_force_putenv_errno_value;
#if defined(_WIN32) || defined(_WIN64)
        SetLastError(global_force_putenv_last_error);
        WSASetLastError(0);
#endif
        result = global_force_putenv_result;
        if (result != 0)
            return (cmp_environment_map_last_error());
        return (FT_ERR_SUCCESS);
    }
#endif
#if defined(_WIN32) || defined(_WIN64)
    SetLastError(0);
    WSASetLastError(0);
    result = _putenv(string);
    if (result != 0)
    {
        return (cmp_environment_map_last_error());
    }
    return (FT_ERR_SUCCESS);
#else
    result = putenv(string);
    if (result != 0)
    {
        return (cmp_environment_map_last_error());
    }
    return (FT_ERR_SUCCESS);
#endif
}

char **cmp_get_environ_entries(void)
{
#if defined(_WIN32) || defined(_WIN64)
    return (_environ);
#else
    extern char **environ;
    return (environ);
#endif
}

#ifdef LIBFT_TEST_BUILD
# include "compatebility_query_test_hooks.hpp"
# define CMP_QUERY_CALL(name) g_cmp_query_native.call_##name
#else
# define CMP_QUERY_CALL(name) ::name
#endif

const char *cmp_system_strerror(int32_t error_code)
{
#if defined(_WIN32) || defined(_WIN64)
    static thread_local char message_buffer[512];
    DWORD system_error;
    DWORD format_result;

    if (error_code <= ERRNO_OFFSET)
        return (NULL);
    system_error = static_cast<DWORD>(error_code - ERRNO_OFFSET);
    format_result = CMP_QUERY_CALL(FormatMessageA)(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        system_error,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        message_buffer,
        static_cast<DWORD>(sizeof(message_buffer)),
        NULL);
    if (format_result != 0)
    {
        while (format_result > 0)
        {
            char current_character;

            current_character = message_buffer[format_result - 1];
            if (current_character != '\r' && current_character != '\n'
                && current_character != '\t' && current_character != ' '
                && current_character != '\0')
                break ;
            --format_result;
        }
        if (format_result != 0)
        {
            message_buffer[format_result] = '\0';
            return (message_buffer);
        }
    }
    return (CMP_QUERY_CALL(strerror)(static_cast<int32_t>(system_error)));
#else
    if (error_code > ERRNO_OFFSET)
    {
        int32_t standard_errno;

        standard_errno = error_code - ERRNO_OFFSET;
        return (CMP_QUERY_CALL(strerror)(standard_errno));
    }
    return (NULL);
#endif
}

#if defined(_WIN32) || defined(_WIN64)
static char *cmp_join_two_c_strings(const char *string_left, const char *string_right)
{
    const ft_size_t left_length = ft_strlen_size_t(string_left);
    const ft_size_t right_length = ft_strlen_size_t(string_right);
    if (left_length >= FT_SYSTEM_SIZE_MAX - right_length)
        return (ft_nullptr);
    char *output = static_cast<char *>(cma_malloc(left_length + right_length + 1U));
    if (output == ft_nullptr)
        return (ft_nullptr);
    (void)ft_memcpy(output, string_left, left_length);
    (void)ft_memcpy(output + left_length, string_right, right_length + 1U);
    return (output);
}
#endif

char *cmp_get_home_directory(void)
{
#if defined(_WIN32) || defined(_WIN64)
    char *home;
    char *home_drive;
    char *home_path;
    char *combined_home;

    home = CMP_QUERY_CALL(su_getenv)("USERPROFILE");
    if (home != ft_nullptr)
    {
        return (home);
    }
    home_drive = CMP_QUERY_CALL(su_getenv)("HOMEDRIVE");
    if (home_drive == ft_nullptr)
        return (ft_nullptr);
    home_path = CMP_QUERY_CALL(su_getenv)("HOMEPATH");
    if (home_path == ft_nullptr)
    {
        return (ft_nullptr);
    }
    combined_home = cmp_join_two_c_strings(home_drive, home_path);
    if (combined_home == ft_nullptr)
    {
        return (ft_nullptr);
    }
    return (combined_home);
#else
    char *home;

    home = su_getenv("HOME");
    if (home == ft_nullptr)
    {
        return (ft_nullptr);
    }
    return (home);
#endif
}

uint32_t cmp_get_cpu_count(void)
{
#if defined(LIBFT_TEST_BUILD)
    if (global_force_cpu_count_enabled != 0)
    {
        if (global_force_cpu_count_should_fail != 0)
            return (0);
        return (global_force_cpu_count_value);
    }
#endif
#if defined(_WIN32) || defined(_WIN64)
    SYSTEM_INFO system_info;

    CMP_QUERY_CALL(GetSystemInfo)(&system_info);
    return (system_info.dwNumberOfProcessors);
#elif defined(__APPLE__) && defined(__MACH__)
    int32_t cpu_count;
    size_t size;

    size = sizeof(cpu_count);
    errno = 0;
    if (CMP_QUERY_CALL(sysctlbyname)("hw.ncpu", &cpu_count, &size, ft_nullptr, 0) != 0)
        return (0);
    return (static_cast<uint32_t>(cpu_count));
#else
    int64_t cpu_count;

    errno = 0;
    cpu_count = CMP_QUERY_CALL(sysconf)(_SC_NPROCESSORS_ONLN);
    if (cpu_count < 0)
        return (0);
    return (static_cast<uint32_t>(cpu_count));
#endif
}

int32_t cmp_get_total_memory(uint64_t *total_memory)
{
    int32_t error_code;

    if (total_memory == ft_nullptr)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
#if defined(LIBFT_TEST_BUILD)
    if (global_force_total_memory_enabled != 0)
    {
#if defined(_WIN32) || defined(_WIN64)
        if (global_force_total_memory_should_fail != 0)
#else
        if (global_force_total_memory_should_fail != 0)
#endif
        {
#if defined(_WIN32) || defined(_WIN64)
            if (global_force_total_memory_last_error != 0)
                error_code = cmp_map_system_error_to_ft(static_cast<int32_t>(global_force_total_memory_last_error));
            else if (global_force_total_memory_errno_value != 0)
                error_code = cmp_map_system_error_to_ft(global_force_total_memory_errno_value);
            else
                error_code = FT_ERR_TERMINATED;
#else
            if (global_force_total_memory_errno_value != 0)
                error_code = cmp_map_system_error_to_ft(global_force_total_memory_errno_value);
            else
                error_code = FT_ERR_TERMINATED;
#endif
            *total_memory = 0;
            return (error_code);
        }
        *total_memory = global_force_total_memory_value;
        return (FT_ERR_SUCCESS);
    }
#endif
#if defined(_WIN32) || defined(_WIN64)
    MEMORYSTATUSEX memory_status;

    memory_status.dwLength = sizeof(memory_status);
    if (CMP_QUERY_CALL(GlobalMemoryStatusEx)(&memory_status) == 0)
    {
        DWORD last_error;

        last_error = GetLastError();
        if (last_error != 0)
            error_code = cmp_map_system_error_to_ft(static_cast<int32_t>(last_error));
        else
            error_code = FT_ERR_TERMINATED;
        *total_memory = 0;
        return (error_code);
    }
    *total_memory = memory_status.ullTotalPhys;
    return (FT_ERR_SUCCESS);
#elif defined(__APPLE__) && defined(__MACH__)
    uint64_t memory_size;
    size_t size;

    size = sizeof(memory_size);
    errno = 0;
    if (CMP_QUERY_CALL(sysctlbyname)("hw.memsize", &memory_size, &size, ft_nullptr, 0) != 0)
    {
        if (errno != 0)
            error_code = cmp_map_system_error_to_ft(errno);
        else
            error_code = FT_ERR_TERMINATED;
        *total_memory = 0;
        return (error_code);
    }
    *total_memory = memory_size;
    return (FT_ERR_SUCCESS);
#else
    int64_t pages;
    int64_t page_size;

    errno = 0;
    pages = CMP_QUERY_CALL(sysconf)(_SC_PHYS_PAGES);
    if (pages < 0)
    {
        if (errno != 0)
            error_code = cmp_map_system_error_to_ft(errno);
        else
            error_code = FT_ERR_TERMINATED;
        *total_memory = 0;
        return (error_code);
    }
    errno = 0;
    page_size = CMP_QUERY_CALL(sysconf)(_SC_PAGE_SIZE);
    if (page_size < 0)
    {
        if (errno != 0)
            error_code = cmp_map_system_error_to_ft(errno);
        else
            error_code = FT_ERR_TERMINATED;
        *total_memory = 0;
        return (error_code);
    }
    *total_memory = static_cast<uint64_t>(pages) *
        static_cast<uint64_t>(page_size);
    return (FT_ERR_SUCCESS);
#endif
}

std::time_t cmp_timegm(std::tm *time_pointer)
{
    std::time_t conversion_result;

    if (time_pointer == ft_nullptr)
    {
        return (static_cast<std::time_t>(-1));
    }
    errno = 0;
#if defined(_WIN32) || defined(_WIN64)
    conversion_result = CMP_QUERY_CALL(_mkgmtime)(time_pointer);
#else
    conversion_result = CMP_QUERY_CALL(timegm)(time_pointer);
#endif
    return (conversion_result);
}
