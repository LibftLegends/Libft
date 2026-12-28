#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#ifndef _WIN32

#include "compatebility_cross_process.hpp"
#include "compatebility_internal.hpp"
#include "compatebility_cross_process_test_hooks.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"

#include <cerrno>
#include <fcntl.h>
#include <cstdio>
#include <limits>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static constexpr ft_size_t CROSS_PROCESS_SHARED_MEMORY_NAME_CAPACITY = 256U;

#if defined(LIBFT_TEST_BUILD)
static ft_bool g_cross_process_fail_next_unlock = FT_FALSE;
#endif

static int32_t compute_offset(uint64_t pointer_value, uint64_t base_value,
    ft_size_t &offset)
{
    uint64_t difference;

    if (pointer_value == 0U || base_value == 0U
        || pointer_value < base_value)
    {
        errno = EINVAL;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    difference = pointer_value - base_value;
    if constexpr (sizeof(ft_size_t) < sizeof(uint64_t))
    {
        if (difference > std::numeric_limits<ft_size_t>::max())
        {
            errno = EINVAL;
            return (FT_ERR_INVALID_ARGUMENT);
        }
    }
    offset = ft_platform_cast<ft_size_t>(difference);
    return (FT_ERR_SUCCESS);
}

static ft_bool has_terminated_name(const char *name)
{
    return (ft_memchr(name, '\0',
        CROSS_PROCESS_SHARED_MEMORY_NAME_CAPACITY)
        != ft_nullptr ? FT_TRUE : FT_FALSE);
}

int32_t cmp_cross_process_send_descriptor(int32_t socket_file_descriptor, const cross_process_message &message)
{
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE];
    ft_size_t total_size;
    ft_size_t offset;

    if (cmp_cross_process_encode_wire(message, wire, sizeof(wire))
        != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    total_size = sizeof(wire);
    offset = 0;
    while (offset < total_size)
    {
        int64_t written;

        written = CXP_NATIVE(write)(socket_file_descriptor, wire + offset,
                total_size - offset);
        if (written < 0)
        {
            if (errno == EINTR)
                continue;
            return (cmp_map_system_error_to_ft(errno));
        }
        if (written == 0)
        {
            errno = ECONNRESET;
            return (cmp_map_system_error_to_ft(errno));
        }
        offset += static_cast<ft_size_t>(written);
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_cross_process_receive_descriptor(int32_t socket_file_descriptor, cross_process_message &message)
{
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE];
    ft_size_t total_size;
    ft_size_t offset;

    total_size = sizeof(wire);
    offset = 0;
    while (offset < total_size)
    {
        int64_t received;

        received = CXP_NATIVE(read)(socket_file_descriptor, wire + offset,
                total_size - offset);
        if (received < 0)
        {
            if (errno == EINTR)
                continue;
            return (cmp_map_system_error_to_ft(errno));
        }
        if (received == 0)
        {
            errno = ECONNRESET;
            return (cmp_map_system_error_to_ft(errno));
        }
        offset += static_cast<ft_size_t>(received);
    }
    return (cmp_cross_process_decode_wire(wire, total_size, message));
}

int32_t cmp_cross_process_open_mapping(const cross_process_message &message, cmp_cross_process_mapping *mapping)
{
    int32_t shared_memory_fd;
    void *mapping_pointer;
    struct stat file_status;
    ft_size_t mutex_offset;

    if (mapping == ft_nullptr || message.remote_memory_size == 0U
        || message.shared_memory_name[0] == '\0'
        || has_terminated_name(message.shared_memory_name) == FT_FALSE)
    {
        errno = EINVAL;
        return (cmp_map_system_error_to_ft(errno));
    }
    if constexpr (sizeof(ft_size_t) < sizeof(uint64_t))
    {
        if (message.remote_memory_size > std::numeric_limits<ft_size_t>::max())
        {
            errno = EINVAL;
            return (cmp_map_system_error_to_ft(errno));
        }
    }

    if (compute_offset(message.shared_mutex_address, message.stack_base_address, mutex_offset)
        != FT_ERR_SUCCESS || mutex_offset > message.remote_memory_size
        || sizeof(pthread_mutex_t) > message.remote_memory_size - mutex_offset
        || mutex_offset % alignof(pthread_mutex_t) != 0U)
    {
        errno = EINVAL;
        return (cmp_map_system_error_to_ft(errno));
    }

    shared_memory_fd = CXP_NATIVE(shm_open)(message.shared_memory_name, O_RDWR, 0600);
    if (shared_memory_fd < 0)
    {
        shared_memory_fd = CXP_NATIVE(open)(message.shared_memory_name, O_RDWR | O_CLOEXEC);
        if (shared_memory_fd < 0)
            return (cmp_file_error_to_errno(errno));
    }
    if (CXP_NATIVE(fstat)(shared_memory_fd, &file_status) != 0)
    {
        const int32_t file_error = errno;
        CXP_NATIVE(close)(shared_memory_fd);
        errno = file_error;
        return (cmp_map_system_error_to_ft(file_error));
    }
    if (file_status.st_size < 0
        || static_cast<uint64_t>(file_status.st_size) < message.remote_memory_size)
    {
        CXP_NATIVE(close)(shared_memory_fd);
        errno = EINVAL;
        return (cmp_map_system_error_to_ft(errno));
    }
    mapping_pointer = CXP_NATIVE(mmap)(ft_nullptr, message.remote_memory_size, PROT_READ | PROT_WRITE,
        MAP_SHARED, shared_memory_fd, 0);
    const int32_t mapping_error = errno;
    CXP_NATIVE(close)(shared_memory_fd);
    if (mapping_pointer == MAP_FAILED)
    {
        errno = mapping_error;
        return (cmp_file_error_to_errno(mapping_error));
    }
    mapping->mapping_address = reinterpret_cast<unsigned char *>(mapping_pointer);
    mapping->mapping_length = message.remote_memory_size;
    mapping->platform_handle = ft_nullptr;
    mapping->mutex_address = mapping->mapping_address + mutex_offset;
    return (FT_ERR_SUCCESS);
}

int32_t cmp_cross_process_close_mapping(cmp_cross_process_mapping *mapping)
{
    if (mapping->mapping_address == ft_nullptr)
        return (FT_ERR_SUCCESS);
    if (CXP_NATIVE(munmap)(mapping->mapping_address, mapping->mapping_length) != 0)
        return (cmp_map_system_error_to_ft(errno));
    mapping->mapping_address = ft_nullptr;
    mapping->mapping_length = 0;
    mapping->platform_handle = ft_nullptr;
    mapping->mutex_address = ft_nullptr;
    return (FT_ERR_SUCCESS);
}

int32_t cmp_cross_process_lock_mutex(const cross_process_message &message, cmp_cross_process_mapping *mapping, cmp_cross_process_mutex_state *mutex_state)
{
    (void)message;
    if (!mapping || mapping->mutex_address == ft_nullptr || mutex_state == ft_nullptr)
    {
        errno = EINVAL;
        return (cmp_map_system_error_to_ft(errno));
    }

    auto *shared_mutex = reinterpret_cast<pthread_mutex_t *>(mapping->mutex_address);
    mutex_state->owner_recovered = FT_FALSE;
    int32_t lock_error = CXP_NATIVE(pthread_mutex_trylock)(shared_mutex);
#if defined(__linux__)
    if (lock_error == EBUSY)
    {
        timespec deadline;
        if (CXP_NATIVE(clock_gettime)(CLOCK_REALTIME, &deadline) != 0)
            return (cmp_map_system_error_to_ft(errno));
        deadline.tv_nsec += 200000000;
        if (deadline.tv_nsec >= 1000000000)
        {
            if (deadline.tv_sec == std::numeric_limits<time_t>::max())
            {
                errno = EOVERFLOW;
                return (cmp_map_system_error_to_ft(errno));
            }
            ++deadline.tv_sec;
            deadline.tv_nsec -= 1000000000;
        }
        lock_error = CXP_NATIVE(pthread_mutex_timedlock)(shared_mutex, &deadline);
    }
#else
    int32_t retries = 0;
    while (lock_error == EBUSY && retries < 4)
    {
        usleep(50000);
        lock_error = CXP_NATIVE(pthread_mutex_trylock)(shared_mutex);
        ++retries;
    }
    if (lock_error == EBUSY)
        lock_error = ETIMEDOUT;
#endif
#if defined(__linux__) && defined(EOWNERDEAD)
    if (lock_error == EOWNERDEAD)
    {
        const int32_t consistent_error = CXP_NATIVE(pthread_mutex_consistent)(shared_mutex);
        if (consistent_error != 0)
        {
            (void)CXP_NATIVE(pthread_mutex_unlock)(shared_mutex);
            errno = consistent_error;
            return (cmp_map_system_error_to_ft(consistent_error));
        }
        mutex_state->platform_mutex = shared_mutex;
        mutex_state->owner_recovered = FT_TRUE;
        errno = EOWNERDEAD;
        return (FT_ERR_SUCCESS);
    }
#endif
    if (lock_error != 0)
    {
        errno = lock_error;
        return (cmp_map_system_error_to_ft(lock_error));
    }
    mutex_state->platform_mutex = shared_mutex;
    return (FT_ERR_SUCCESS);
}

int32_t cmp_cross_process_unlock_mutex(const cross_process_message &message, cmp_cross_process_mapping *mapping, cmp_cross_process_mutex_state *mutex_state)
{
    pthread_mutex_t *shared_mutex;

    (void)message;
    (void)mapping;
    shared_mutex = reinterpret_cast<pthread_mutex_t *>(mutex_state->platform_mutex);
    if (shared_mutex == ft_nullptr)
        return (FT_ERR_SUCCESS);
    int32_t unlock_error = CXP_NATIVE(pthread_mutex_unlock)(shared_mutex);
    if (unlock_error != 0)
    {
        errno = unlock_error;
        return (cmp_map_system_error_to_ft(errno));
    }
    mutex_state->platform_mutex = ft_nullptr;
    mutex_state->owner_recovered = FT_FALSE;
#if defined(LIBFT_TEST_BUILD)
    if (g_cross_process_fail_next_unlock == FT_TRUE)
    {
        g_cross_process_fail_next_unlock = FT_FALSE;
        errno = EIO;
        return (cmp_map_system_error_to_ft(errno));
    }
#endif
    return (FT_ERR_SUCCESS);
}

#if defined(LIBFT_TEST_BUILD)
int32_t cmp_cross_process_test_fail_next_unlock(void)
{
    g_cross_process_fail_next_unlock = FT_TRUE;
    return (FT_ERR_SUCCESS);
}
#endif

#endif
