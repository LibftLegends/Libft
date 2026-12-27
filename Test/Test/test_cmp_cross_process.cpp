#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Compatebility/compatebility_cross_process.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_cross_process_test_hooks.hpp"

namespace
{
static cross_process_message fixture_descriptor()
{
    cross_process_message message{};
    message.stack_base_address = 0x100000U;
    message.shared_mutex_address = 0x100040U;
    message.remote_memory_address = 0x100100U;
    message.remote_memory_size = 4096U;
    message.error_memory_address = 0x100180U;
    std::memcpy(message.shared_memory_name, "/fixture", sizeof("/fixture"));
    return (message);
}
}

// CXP-01
FT_TEST(test_cmp_cross_null_output)
{
    cross_process_message source = fixture_descriptor();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_encode_wire(source,
        ft_nullptr, CMP_CROSS_PROCESS_WIRE_SIZE));
    return (1);
}

// CXP-02
FT_TEST(test_cmp_cross_short_output)
{
    cross_process_message source = fixture_descriptor();
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE];
    uint8_t original[sizeof(wire)];
    std::memset(wire, 0xa5, sizeof(wire));
    std::memcpy(original, wire, sizeof(wire));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_encode_wire(source,
        wire, sizeof(wire) - 1U));
    FT_ASSERT_EQ(0, std::memcmp(original, wire, sizeof(wire)));
    return (1);
}

// CXP-03
FT_TEST(test_cmp_cross_unterminated_name)
{
    cross_process_message source = fixture_descriptor();
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE];
    uint8_t original[sizeof(wire)];
    std::memset(wire, 0xa5, sizeof(wire));
    std::memcpy(original, wire, sizeof(wire));
    std::memset(source.shared_memory_name, 'x', sizeof(source.shared_memory_name));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_encode_wire(source,
        wire, sizeof(wire)));
    FT_ASSERT_EQ(0, std::memcmp(original, wire, sizeof(wire)));
    return (1);
}

// CXP-04
FT_TEST(test_cmp_cross_null_input)
{
    cross_process_message destination{};
    std::memset(&destination, 0x5a, sizeof(destination));
    const auto original = destination;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_decode_wire(
        ft_nullptr, CMP_CROSS_PROCESS_WIRE_SIZE, destination));
    FT_ASSERT_EQ(0, std::memcmp(&original, &destination, sizeof(destination)));
    return (1);
}

// CXP-05
FT_TEST(test_cmp_cross_trailing_byte)
{
    cross_process_message source = fixture_descriptor();
    cross_process_message destination{};
    std::memset(&destination, 0x5a, sizeof(destination));
    const auto original = destination;
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, wire, CMP_CROSS_PROCESS_WIRE_SIZE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_decode_wire(
        wire, sizeof(wire), destination));
    FT_ASSERT_EQ(0, std::memcmp(&original, &destination, sizeof(destination)));
    return (1);
}

// CXP-06
FT_TEST(test_cmp_cross_unsupported_version)
{
    cross_process_message source = fixture_descriptor();
    cross_process_message destination{};
    std::memset(&destination, 0x5a, sizeof(destination));
    const auto original = destination;
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, wire, CMP_CROSS_PROCESS_WIRE_SIZE));
    wire[5] ^= 0x40U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_decode_wire(
        wire, CMP_CROSS_PROCESS_WIRE_SIZE, destination));
    FT_ASSERT_EQ(0, std::memcmp(&original, &destination, sizeof(destination)));
    return (1);
}

// CXP-07
FT_TEST(test_cmp_cross_nonzero_reserved)
{
    cross_process_message source = fixture_descriptor();
    cross_process_message destination{};
    std::memset(&destination, 0x5a, sizeof(destination));
    const auto original = destination;
    uint8_t wire[CMP_CROSS_PROCESS_WIRE_SIZE + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, wire, CMP_CROSS_PROCESS_WIRE_SIZE));
    wire[7] = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_cross_process_decode_wire(
        wire, CMP_CROSS_PROCESS_WIRE_SIZE, destination));
    FT_ASSERT_EQ(0, std::memcmp(&original, &destination, sizeof(destination)));
    return (1);
}

namespace
{
struct transfer_probe
{
    inline static thread_local transfer_probe *active = ft_nullptr;
    cmp_cross_native_calls saved = g_cmp_cross_native;
    uint8_t bytes[CMP_CROSS_PROCESS_WIRE_SIZE]{};
    const uint8_t *base = ft_nullptr;
    int32_t calls = 0;
    int32_t script;
    ft_size_t offset = 0;
    ft_bool valid = FT_TRUE;

    int32_t transfer(uint64_t fd, const uint8_t *source, uint8_t *destination, ft_size_t size)
    {
        const uint8_t *current = source;
        if (destination)
            current = destination;
        if (++calls == 1)
            base = current;
        if (calls > 3 || !base || current != base + offset || fd != 71U
            || size != sizeof(bytes) - offset || (source != ft_nullptr) != (script <= 10))
        {
            valid = FT_FALSE;
            return (0);
        }
        if (script == 9)
            return (0);
        if (calls == 2 && (script == 10 || script == 12))
        {
            errno = EINTR;
            return (-1);
        }
#ifdef _WIN32
        if (calls == 2 && script == 13)
        {
            WSASetLastError(WSAECONNRESET);
            return (SOCKET_ERROR);
        }
#endif
        if (calls == 1)
            size = 53U;
        if (source)
            std::memcpy(bytes + offset, source, size);
        else
            std::memcpy(destination, bytes + offset, size);
        offset += size;
        return (static_cast<int32_t>(size));
    }

#ifdef _WIN32
    static int WSAAPI send_data(SOCKET fd, const char *data, int size, int flags)
    {
        if (flags)
            active->valid = FT_FALSE;
        return (active->transfer(fd, reinterpret_cast<const uint8_t *>(data),
                ft_nullptr, static_cast<ft_size_t>(size)));
    }

    static int WSAAPI receive_data(SOCKET fd, char *data, int size, int flags)
    {
        if (flags)
            active->valid = FT_FALSE;
        return (active->transfer(fd, ft_nullptr, reinterpret_cast<uint8_t *>(data),
                static_cast<ft_size_t>(size)));
    }
#else
    static ssize_t send_data(int fd, const void *data, size_t size) noexcept
    {
        return (active->transfer(static_cast<uint64_t>(fd), static_cast<const uint8_t *>(data),
                ft_nullptr, size));
    }

    static ssize_t receive_data(int fd, void *data, size_t size) noexcept
    {
        return (active->transfer(static_cast<uint64_t>(fd), ft_nullptr,
                static_cast<uint8_t *>(data), size));
    }
#endif

    explicit transfer_probe(int32_t id) : script(id)
    {
        active = this;
#ifdef _WIN32
        g_cmp_cross_native.call_send = send_data;
        g_cmp_cross_native.call_recv = receive_data;
#else
        g_cmp_cross_native.call_write = send_data;
        g_cmp_cross_native.call_read = receive_data;
#endif
    }

    ~transfer_probe()
    {
        g_cmp_cross_native = saved;
        active = ft_nullptr;
    }
};
}

// CXP-08
FT_TEST(test_cmp_cross_split_send)
{
    transfer_probe p(8);
    const auto source = fixture_descriptor();
    uint8_t expected[CMP_CROSS_PROCESS_WIRE_SIZE];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, expected, sizeof(expected)));
    const int32_t status = cmp_cross_process_send_descriptor(71, source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, std::memcmp(expected, p.bytes, sizeof(expected)));
    FT_ASSERT_EQ(2, p.calls);
    FT_ASSERT_EQ(sizeof(p.bytes), p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-09
FT_TEST(test_cmp_cross_zero_send)
{
    transfer_probe p(9);
    const auto source = fixture_descriptor();
    const int32_t status = cmp_cross_process_send_descriptor(71, source);
    FT_ASSERT_EQ(ECONNRESET, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ECONNRESET), status);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(0U, p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#ifndef _WIN32

// CXP-10
FT_TEST(test_cmp_cross_interrupted_write)
{
    transfer_probe p(10);
    const auto source = fixture_descriptor();
    uint8_t expected[CMP_CROSS_PROCESS_WIRE_SIZE];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, expected, sizeof(expected)));
    const int32_t status = cmp_cross_process_send_descriptor(71, source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, std::memcmp(expected, p.bytes, sizeof(expected)));
    FT_ASSERT_EQ(3, p.calls);
    FT_ASSERT_EQ(sizeof(p.bytes), p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif

// CXP-11
FT_TEST(test_cmp_cross_split_receive)
{
    transfer_probe p(11);
    const auto source = fixture_descriptor();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, p.bytes, sizeof(p.bytes)));
    cross_process_message result{};
    std::memset(&result, 0x5a, sizeof(result));
    const int32_t status = cmp_cross_process_receive_descriptor(71, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, std::memcmp(&source, &result, sizeof(result)));
    FT_ASSERT_EQ(2, p.calls);
    FT_ASSERT_EQ(sizeof(p.bytes), p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#ifndef _WIN32

// CXP-12
FT_TEST(test_cmp_cross_interrupted_read)
{
    transfer_probe p(12);
    const auto source = fixture_descriptor();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, p.bytes, sizeof(p.bytes)));
    cross_process_message result{};
    std::memset(&result, 0x5a, sizeof(result));
    const int32_t status = cmp_cross_process_receive_descriptor(71, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, std::memcmp(&source, &result, sizeof(result)));
    FT_ASSERT_EQ(3, p.calls);
    FT_ASSERT_EQ(sizeof(p.bytes), p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif
#ifdef _WIN32

// CXP-13
FT_TEST(test_cmp_cross_receive_error)
{
    transfer_probe p(13);
    const auto source = fixture_descriptor();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, p.bytes, sizeof(p.bytes)));
    cross_process_message result{};
    std::memset(&result, 0x5a, sizeof(result));
    const auto original = result;
    const int32_t status = cmp_cross_process_receive_descriptor(71, result);
    FT_ASSERT_EQ(WSAECONNRESET, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(WSAECONNRESET), status);
    FT_ASSERT_EQ(0, std::memcmp(&original, &result, sizeof(result)));
    FT_ASSERT_EQ(2, p.calls);
    FT_ASSERT_EQ(53U, p.offset);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif

namespace
{
struct mapping_probe
{
    inline static thread_local mapping_probe *active = ft_nullptr;
    cmp_cross_native_calls saved = g_cmp_cross_native;
    int32_t script;
    alignas(16) uint8_t view[4096]{};
    uint8_t prior[128]{};
    cmp_cross_process_mapping mapping{prior, sizeof(prior), prior + 1, prior + 32};
    cmp_cross_process_mapping original = mapping;
    // Open, fallback, size, map, close, query and unmap use O/F/S/M/C/Q/U.
    char sequence[16]{};
    uint32_t count = 0;
    ft_bool valid = FT_TRUE;

    void record(char event, ft_bool correct)
    {
        if (!correct || count >= sizeof(sequence) - 1U)
            valid = FT_FALSE;
        else
            sequence[count++] = event;
    }

    ft_bool retained() const
    {
        return (mapping.mapping_address == original.mapping_address
            && mapping.mapping_length == original.mapping_length
            && mapping.platform_handle == original.platform_handle
            && mapping.mutex_address == original.mutex_address);
    }

    ft_bool cleared() const
    {
        return (!mapping.mapping_address && !mapping.mapping_length
            && !mapping.platform_handle && !mapping.mutex_address);
    }

#ifdef _WIN32
    static HANDLE WINAPI open_view(DWORD access, BOOL inherit, LPCSTR name)
    {
        active->record('O', access == FILE_MAP_ALL_ACCESS && !inherit
            && std::strcmp(name, "/fixture") == 0);
        return (active);
    }

    static LPVOID WINAPI map_view(HANDLE handle, DWORD access, DWORD high, DWORD low, SIZE_T length)
    {
        active->record('M', handle == active && access == FILE_MAP_ALL_ACCESS
            && !high && !low && length == sizeof(active->view));
        if (active->script == 14)
        {
            SetLastError(ERROR_ACCESS_DENIED);
            return (ft_nullptr);
        }
        return (active->view);
    }

    static BOOL WINAPI close_handle(HANDLE handle)
    {
        active->record('C', handle == active);
        SetLastError(ERROR_INVALID_HANDLE);
        return (TRUE);
    }

    static SIZE_T WINAPI query(LPCVOID address, PMEMORY_BASIC_INFORMATION info, SIZE_T size)
    {
        active->record('Q', address == active->view && size == sizeof(*info));
        if (active->script == 15)
            return (0);
        info->RegionSize = sizeof(active->view) - 1U;
        return (sizeof(*info));
    }

    static BOOL WINAPI unmap(LPCVOID address)
    {
        active->record('U', address == active->view);
        if (active->script == 21)
        {
            SetLastError(ERROR_ACCESS_DENIED);
            return (FALSE);
        }
        return (TRUE);
    }

    static constexpr int32_t unmap_error = ERROR_ACCESS_DENIED;
#else
    static int open_shared(const char *name, int flags, mode_t mode) noexcept
    {
        active->record('O', std::strcmp(name, "/fixture") == 0 && flags == O_RDWR && mode == 0600);
        if (active->script == 19)
        {
            errno = ENOENT;
            return (-1);
        }
        return (81);
    }

    static int open_file(const char *name, int flags) noexcept
    {
        active->record('F', std::strcmp(name, "/fixture") == 0 && flags == (O_RDWR | O_CLOEXEC));
        return (95);
    }

    static int expected_fd()
    {
        if (active->script == 19)
            return (95);
        return (81);
    }

    static int check_size(int fd, struct stat *info) noexcept
    {
        active->record('S', fd == expected_fd());
        if (active->script == 17)
        {
            errno = EACCES;
            return (-1);
        }
        info->st_size = sizeof(active->view);
        return (0);
    }

    static void *map_view(void *address, size_t length, int protection, int flags,
        int fd, off_t offset) noexcept
    {
        active->record('M', fd == expected_fd() && !address && length == sizeof(active->view)
            && protection == (PROT_READ | PROT_WRITE) && flags == MAP_SHARED && offset == 0);
        if (active->script == 18)
        {
            errno = ENOMEM;
            return (MAP_FAILED);
        }
        return (active->view);
    }

    static int close_fd(int fd) noexcept
    {
        active->record('C', fd == expected_fd());
        errno = EBADF;
        return (0);
    }

    static int unmap(void *address, size_t size) noexcept
    {
        active->record('U', address == active->view && size == sizeof(active->view));
        if (active->script == 21)
        {
            errno = EACCES;
            return (-1);
        }
        return (0);
    }

    static constexpr int32_t unmap_error = EACCES;
#endif

    explicit mapping_probe(int32_t id) : script(id)
    {
        if (id == 20 || id == 21)
        {
            mapping = cmp_cross_process_mapping{view, sizeof(view), this, view + 64};
            original = mapping;
        }
        active = this;
        auto &calls = g_cmp_cross_native;
#ifdef _WIN32
        calls.call_OpenFileMappingA = open_view;
        calls.call_MapViewOfFile = map_view;
        calls.call_CloseHandle = close_handle;
        calls.call_VirtualQuery = query;
        calls.call_UnmapViewOfFile = unmap;
#else
        calls.call_shm_open = open_shared;
        calls.call_open = open_file;
        calls.call_fstat = check_size;
        calls.call_mmap = map_view;
        calls.call_close = close_fd;
        calls.call_munmap = unmap;
#endif
    }

    ~mapping_probe()
    {
        g_cmp_cross_native = saved;
        active = ft_nullptr;
    }
};
}

#ifdef _WIN32

// CXP-14
FT_TEST(test_cmp_cross_view_failure)
{
    mapping_probe p(14);
    const int32_t status = cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED), status);
    FT_ASSERT(p.retained());
    FT_ASSERT_EQ(0, std::strcmp("OMC", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-15
FT_TEST(test_cmp_cross_query_failure)
{
    mapping_probe p(15);
    const int32_t status = cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping);
    FT_ASSERT_EQ(EINVAL, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINVAL), status);
    FT_ASSERT(p.retained());
    FT_ASSERT_EQ(0, std::strcmp("OMCQU", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-16
FT_TEST(test_cmp_cross_short_region)
{
    mapping_probe p(16);
    const int32_t status = cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping);
    FT_ASSERT_EQ(EINVAL, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINVAL), status);
    FT_ASSERT(p.retained());
    FT_ASSERT_EQ(0, std::strcmp("OMCQU", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#else

// CXP-17
FT_TEST(test_cmp_cross_stat_error)
{
    mapping_probe p(17);
    const int32_t status = cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping);
    FT_ASSERT_EQ(EACCES, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EACCES), status);
    FT_ASSERT(p.retained());
    FT_ASSERT_EQ(0, std::strcmp("OSC", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-18
FT_TEST(test_cmp_cross_mmap_error)
{
    mapping_probe p(18);
    const int32_t status = cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping);
    FT_ASSERT_EQ(ENOMEM, errno);
    FT_ASSERT_EQ(cmp_file_error_to_errno(ENOMEM), status);
    FT_ASSERT(p.retained());
    FT_ASSERT_EQ(0, std::strcmp("OSMC", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-19
FT_TEST(test_cmp_cross_fallback_file)
{
    mapping_probe p(19);
    p.mapping = cmp_cross_process_mapping{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_open_mapping(fixture_descriptor(), &p.mapping));
    FT_ASSERT(p.mapping.mapping_address == p.view);
    FT_ASSERT_EQ(sizeof(p.view), p.mapping.mapping_length);
    FT_ASSERT(p.mapping.mutex_address == p.view + 64 && !p.mapping.platform_handle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_close_mapping(&p.mapping));
    FT_ASSERT(p.cleared());
    FT_ASSERT_EQ(0, std::strcmp("OFSMCU", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif

// CXP-20
FT_TEST(test_cmp_cross_clear_view)
{
    mapping_probe p(20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_close_mapping(&p.mapping));
    FT_ASSERT(p.cleared());
    FT_ASSERT_EQ(0, std::strcmp("U", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-21
FT_TEST(test_cmp_cross_retry_unmap)
{
    mapping_probe p(21);
    const int32_t failure = cmp_cross_process_close_mapping(&p.mapping);
    FT_ASSERT_EQ(mapping_probe::unmap_error, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(mapping_probe::unmap_error), failure);
    FT_ASSERT(p.retained());
    p.script = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_close_mapping(&p.mapping));
    FT_ASSERT(p.cleared());
    FT_ASSERT_EQ(0, std::strcmp("UU", p.sequence));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

namespace
{
struct mutex_probe
{
    inline static thread_local mutex_probe *active = ft_nullptr;
    cmp_cross_native_calls saved = g_cmp_cross_native;
    cmp_cross_process_mutex_state state{};
    cmp_cross_process_mapping mapping{};
    int32_t script;
    int32_t locks = 0;
    int32_t releases = 0;
    ft_bool valid = FT_TRUE;
#ifdef _WIN32
    HANDLE token = this;
    static constexpr int32_t release_error = ERROR_NOT_OWNER;

    static DWORD WINAPI wait(HANDLE mutex, DWORD budget)
    {
        ++active->locks;
        if (mutex != active->token || budget != 200U)
            active->valid = FT_FALSE;
        if (active->script == 22)
        {
            SetLastError(ERROR_INVALID_HANDLE);
            return (WAIT_FAILED);
        }
        return (WAIT_OBJECT_0);
    }

    static BOOL WINAPI release(HANDLE mutex)
    {
        ++active->releases;
        if (mutex != active->token)
            active->valid = FT_FALSE;
        if (active->script == 25)
        {
            SetLastError(release_error);
            return (FALSE);
        }
        return (TRUE);
    }
#else
    pthread_mutex_t token{};
    static constexpr int32_t release_error = EPERM;
    int32_t clocks = 0;
    int32_t timed = 0;
    int32_t consistent = 0;

    static int lock(pthread_mutex_t *mutex) noexcept
    {
        ++active->locks;
        if (mutex != &active->token)
            active->valid = FT_FALSE;
#ifdef __linux__
        if (active->script == 23)
            return (EBUSY);
        if (active->script == 24)
            return (EOWNERDEAD);
#endif
        return (0);
    }

    static int release(pthread_mutex_t *mutex) noexcept
    {
        ++active->releases;
        if (mutex != &active->token)
            active->valid = FT_FALSE;
        if (active->script == 25)
            return (release_error);
        return (0);
    }

#ifdef __linux__
    static int clock_read(clockid_t id, timespec *) noexcept
    {
        ++active->clocks;
        if (id != CLOCK_REALTIME)
            active->valid = FT_FALSE;
        errno = EIO;
        return (-1);
    }

    static int deadline_lock(pthread_mutex_t *, const timespec *) noexcept
    {
        ++active->timed;
        return (ETIMEDOUT);
    }

    static int recover(pthread_mutex_t *mutex) noexcept
    {
        ++active->consistent;
        if (mutex != &active->token || active->releases)
            active->valid = FT_FALSE;
        return (EINVAL);
    }
#endif
#endif

    explicit mutex_probe(int32_t id) : script(id)
    {
        active = this;
        mapping.mutex_address = &token;
#ifdef _WIN32
        g_cmp_cross_native.call_WaitForSingleObject = wait;
        g_cmp_cross_native.call_ReleaseMutex = release;
#else
        g_cmp_cross_native.call_pthread_mutex_trylock = lock;
        g_cmp_cross_native.call_pthread_mutex_unlock = release;
# ifdef __linux__
        g_cmp_cross_native.call_clock_gettime = clock_read;
        g_cmp_cross_native.call_pthread_mutex_timedlock = deadline_lock;
        g_cmp_cross_native.call_pthread_mutex_consistent = recover;
# endif
#endif
    }

    ~mutex_probe()
    {
        g_cmp_cross_native = saved;
        active = ft_nullptr;
    }
};
}
#ifdef _WIN32

// CXP-22
FT_TEST(test_cmp_cross_wait_error)
{
    mutex_probe p(22);
    const int32_t result = cmp_cross_process_lock_mutex(fixture_descriptor(), &p.mapping, &p.state);
    FT_ASSERT_EQ(ERROR_INVALID_HANDLE, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_INVALID_HANDLE), result);
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(0, p.releases);
    FT_ASSERT(!p.state.platform_mutex && !p.state.owner_recovered);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#elif defined(__linux__)

// CXP-23
FT_TEST(test_cmp_cross_deadline_error)
{
    mutex_probe p(23);
    const int32_t result = cmp_cross_process_lock_mutex(fixture_descriptor(), &p.mapping, &p.state);
    FT_ASSERT_EQ(EIO, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), result);
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(0, p.releases);
    FT_ASSERT(!p.state.platform_mutex && !p.state.owner_recovered);
    FT_ASSERT_EQ(1, p.clocks);
    FT_ASSERT_EQ(0, p.timed);
    FT_ASSERT_EQ(0, p.consistent);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CXP-24
FT_TEST(test_cmp_cross_consistency_error)
{
    mutex_probe p(24);
    const int32_t result = cmp_cross_process_lock_mutex(fixture_descriptor(), &p.mapping, &p.state);
    FT_ASSERT_EQ(EINVAL, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINVAL), result);
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.releases);
    FT_ASSERT(!p.state.platform_mutex && !p.state.owner_recovered);
    FT_ASSERT_EQ(0, p.clocks);
    FT_ASSERT_EQ(0, p.timed);
    FT_ASSERT_EQ(1, p.consistent);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif

// CXP-25
FT_TEST(test_cmp_cross_unlock_retry)
{
    mutex_probe p(25);
    const auto message = fixture_descriptor();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_lock_mutex(message, &p.mapping, &p.state));
    void *held = p.state.platform_mutex;
    FT_ASSERT(held != ft_nullptr);
    const int32_t result = cmp_cross_process_unlock_mutex(message, &p.mapping, &p.state);
    FT_ASSERT_EQ(mutex_probe::release_error, errno);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(mutex_probe::release_error), result);
    FT_ASSERT_EQ(1, p.releases);
    FT_ASSERT(p.state.platform_mutex == held);
    p.script = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_unlock_mutex(message, &p.mapping, &p.state));
    FT_ASSERT_EQ(2, p.releases);
    FT_ASSERT(!p.state.platform_mutex && !p.state.owner_recovered);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
