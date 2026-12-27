#include "compatebility_internal.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../Basic/limits.hpp"
#include "compatebility_socket_test_hooks.hpp"
#include <algorithm>
#include <cerrno>
#include <cstdint>

#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"
#if defined(_WIN32) || defined(_WIN64)
# include <winsock2.h>
# include <ws2tcpip.h>
#else
# include <sys/socket.h>
# include <sys/time.h>
# include <unistd.h>
#endif

#if defined(_WIN32) || defined(_WIN64)
void cmp_winsock_build_unique_fd_set(fd_set &set, const int32_t *descriptors,
    int32_t count) noexcept
{
    FD_ZERO(&set);
    int32_t index = 0;
    while (descriptors != ft_nullptr && index < count && set.fd_count < FD_SETSIZE)
    {
        if (descriptors[index] >= 0)
            set.fd_array[set.fd_count++] = static_cast<SOCKET>(descriptors[index]);
        ++index;
    }
    return ;
}
#endif

int32_t cmp_socket_set_io_timeout(intptr_t socket_handle, int32_t milliseconds)
{
    if (milliseconds < 0)
        return (FT_ERR_INVALID_ARGUMENT);
#if defined(_WIN32) || defined(_WIN64)
    const SOCKET descriptor = static_cast<SOCKET>(socket_handle);
    const char *timeout = reinterpret_cast<const char *>(&milliseconds);
    if (CSK_NATIVE(setsockopt)(descriptor, SOL_SOCKET, SO_RCVTIMEO, timeout, sizeof(milliseconds)) != 0
        || CSK_NATIVE(setsockopt)(descriptor, SOL_SOCKET, SO_SNDTIMEO, timeout, sizeof(milliseconds)) != 0)
        return (FT_ERR_CONFIGURATION);
#else
    const int32_t descriptor = static_cast<int32_t>(socket_handle);
    timeval timeout{};
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds % 1000) * 1000;
    if (CSK_NATIVE(setsockopt)(descriptor, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0
        || CSK_NATIVE(setsockopt)(descriptor, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)) != 0)
        return (FT_ERR_CONFIGURATION);
#endif
    return (FT_ERR_SUCCESS);
}

int32_t cmp_socket_send_all(intptr_t socket_handle, const void *buffer,
                            ft_size_t length, int32_t flags,
                            int64_t *bytes_sent_out)
{
    if (buffer == ft_nullptr)
    {
        if (bytes_sent_out != ft_nullptr)
            *bytes_sent_out = 0;
        return (FT_ERR_INVALID_POINTER);
    }
    if (length == 0)
    {
        if (bytes_sent_out != ft_nullptr)
            *bytes_sent_out = 0;
        return (FT_ERR_SUCCESS);
    }
    if (length > static_cast<ft_size_t>(INT64_MAX))
    {
        if (bytes_sent_out != ft_nullptr)
            *bytes_sent_out = 0;
        return (FT_ERR_OUT_OF_RANGE);
    }
#if defined(_WIN32) || defined(_WIN64)
    const SOCKET socket_descriptor = static_cast<SOCKET>(socket_handle);
    if (socket_descriptor == INVALID_SOCKET)
    {
        if (bytes_sent_out != ft_nullptr)
            *bytes_sent_out = 0;
        return (FT_ERR_INVALID_HANDLE);
    }
#else
    if (socket_handle < 0 || socket_handle > FT_INT32_MAX)
    {
        if (bytes_sent_out != ft_nullptr)
            *bytes_sent_out = 0;
        return (FT_ERR_INVALID_HANDLE);
    }
    const int32_t socket_descriptor = static_cast<int32_t>(socket_handle);
#endif
    const char *data = static_cast<const char *>(buffer);
    ft_size_t total_sent = 0;
    while (total_sent < length)
    {
        const int32_t send_length = static_cast<int32_t>(
            std::min(length - total_sent, static_cast<ft_size_t>(FT_INT32_MAX)));
        const int64_t chunk = CSK_NATIVE(send)(socket_descriptor, data + total_sent, send_length, flags);
        if (chunk < 0)
        {
#if defined(_WIN32) || defined(_WIN64)
            const int32_t native_error = WSAGetLastError();
#else
            const int32_t native_error = errno;
            if (native_error == EINTR)
                continue ;
#endif
            if (bytes_sent_out != ft_nullptr)
                *bytes_sent_out = static_cast<int64_t>(total_sent);
            if (native_error == 0)
                return (FT_ERR_IO);
            return (cmp_map_system_error_to_ft(native_error));
        }
        if (chunk == 0)
        {
            if (bytes_sent_out != ft_nullptr)
                *bytes_sent_out = static_cast<int64_t>(total_sent);
            return (FT_ERR_IO);
        }
        total_sent += static_cast<ft_size_t>(chunk);
    }
    if (bytes_sent_out != ft_nullptr)
        *bytes_sent_out = static_cast<int64_t>(total_sent);
    return (FT_ERR_SUCCESS);
}
