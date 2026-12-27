#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Compatebility/compatebility_cross_process.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_cross_process_test_hooks.hpp"
#ifndef _WIN32
# include <sys/socket.h>

// CP-06
FT_TEST(test_cross_process_public_prefix_eof)
{
    cross_process_message source{};
    source.stack_base_address = 0x1000U;
    source.shared_mutex_address = 0x1000U;
    source.remote_memory_address = 0x1040U;
    source.remote_memory_size = 128U;
    std::memcpy(source.shared_memory_name, "/fixture", sizeof("/fixture"));
    uint8_t bytes[CMP_CROSS_PROCESS_WIRE_SIZE];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_encode_wire(source, bytes, sizeof(bytes)));
    int pair[2];
    FT_ASSERT_EQ(0, socketpair(AF_UNIX, SOCK_STREAM, 0, pair));
    const auto sent = write(pair[0], bytes, 51);
    close(pair[0]);
    cross_process_message result{};
    std::memset(&result, 0x5a, sizeof(result));
    const auto original = result;
    const int32_t status = cp_receive_descriptor(pair[1], result);
    const int32_t error = errno;
    close(pair[1]);
    FT_ASSERT_EQ(51, sent);
    FT_ASSERT_EQ(ECONNRESET, error);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ECONNRESET), status);
    FT_ASSERT_EQ(0, std::memcmp(&original, &result, sizeof(result)));
    return (1);
}
#endif

// CP-07
FT_TEST(test_cross_process_public_invalid_sender)
{
    cross_process_message source{};
    source.stack_base_address = 0x1000U;
    source.shared_mutex_address = 0x1000U;
    source.remote_memory_address = 0x1040U;
    source.remote_memory_size = 128U;
    std::memcpy(source.shared_memory_name, "/fixture", sizeof("/fixture"));
    const auto snapshot = source;
#ifdef _WIN32
    WSADATA data{};
    FT_ASSERT_EQ(0, WSAStartup(MAKEWORD(2, 2), &data));
    const int32_t expected = WSAENOTSOCK;
#else
    const int32_t expected = EBADF;
#endif
    const int32_t status = cp_send_descriptor(-1, source);
    const int32_t error = errno;
#ifdef _WIN32
    WSACleanup();
#endif
    FT_ASSERT_EQ(expected, error);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(expected), status);
    FT_ASSERT_EQ(0, std::memcmp(&snapshot, &source, sizeof(source)));
    return (1);
}

#ifdef _WIN32
# include <thread>
# include <atomic>
# include <cstdio>
# include "../../Modules/CMA/CMA.hpp"
# include "../../Modules/CMA/cma_internal.hpp"
# include "test_cma_failure_injection.hpp"

namespace
{
struct shared_record
{
    static constexpr uint32_t offset = 64U;
    static constexpr uint32_t length = 32U;
    uint8_t prior[length]{};
    uint8_t *view = ft_nullptr;
    HANDLE mapping = ft_nullptr;
    HANDLE mutex = ft_nullptr;
    SOCKET sender = INVALID_SOCKET;
    SOCKET receiver = INVALID_SOCKET;
    ft_bool started = FT_FALSE;
    cross_process_message message{};
    cross_process_read_result result{};
    inline static std::atomic<uint32_t> sequence{0U};

    ft_bool initialize(ft_bool create = FT_TRUE)
    {
        if (result.shared_memory_name.initialize("old-name") != FT_ERR_SUCCESS
            || result.payload.initialize("old-data") != FT_ERR_SUCCESS)
            return (FT_FALSE);
        result.consumed = FT_TRUE;
        message.stack_base_address = 0x1000U;
        message.shared_mutex_address = message.stack_base_address;
        message.remote_memory_address = message.stack_base_address + offset;
        message.remote_memory_size = offset + length;
        message.error_memory_address = message.remote_memory_address + length - sizeof(int32_t);
        std::snprintf(message.shared_memory_name, sizeof(message.shared_memory_name),
            "LibftRecord_%u_%u", static_cast<uint32_t>(GetCurrentProcessId()), ++sequence);
        WSADATA data{};
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
            return (FT_FALSE);
        started = FT_TRUE;
        sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        socklen_t size = sizeof(address);
        const DWORD timeout = 2000;
        if (sender > INT32_MAX || receiver > INT32_MAX
            || bind(receiver, reinterpret_cast<sockaddr *>(&address), sizeof(address)) != 0
            || getsockname(receiver, reinterpret_cast<sockaddr *>(&address), &size) != 0
            || connect(sender, reinterpret_cast<sockaddr *>(&address), size) != 0
            || setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO,
                reinterpret_cast<const char *>(&timeout), sizeof(timeout)) != 0)
            return (FT_FALSE);
        if (!create)
            return (FT_TRUE);
        mutex = CreateMutexA(ft_nullptr, FALSE, ft_nullptr);
        mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, ft_nullptr, PAGE_READWRITE,
            0, offset + length, message.shared_memory_name);
        if (!mapping || GetLastError() == ERROR_ALREADY_EXISTS || !mutex)
            return (FT_FALSE);
        view = static_cast<uint8_t *>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS,
                0, 0, offset + length));
        if (!view)
            return (FT_FALSE);
        std::memcpy(view, &mutex, sizeof(mutex));
        std::memset(prior, 0x5a, sizeof(prior));
        prior[3] = 0;
        std::memcpy(view + offset, prior, length);
        return (FT_TRUE);
    }

    ~shared_record()
    {
        if (view)
            UnmapViewOfFile(view);
        if (mapping)
            CloseHandle(mapping);
        if (mutex)
            CloseHandle(mutex);
        if (sender != INVALID_SOCKET)
            closesocket(sender);
        if (receiver != INVALID_SOCKET)
            closesocket(receiver);
        if (started)
            WSACleanup();
    }

    int32_t queue()
    {
        return (cp_send_descriptor(static_cast<int32_t>(sender), message));
    }

    int32_t receive()
    {
        return (cp_receive_memory(static_cast<int32_t>(receiver), result));
    }

    int32_t write()
    {
        const uint8_t bytes[] = {17, 0, 19};
        return (cp_write_memory(message, bytes, sizeof(bytes), 37));
    }

    ft_bool unchanged() const
    {
        return (std::memcmp(view + offset, prior, length) == 0);
    }

    ft_bool preserved() const
    {
        return (!result.consumed && std::strcmp(result.shared_memory_name.c_str(), "old-name") == 0
            && std::strcmp(result.payload.c_str(), "old-data") == 0);
    }

    ft_bool published() const
    {
        uint8_t zeros[length]{};
        return (result.consumed && result.payload.size() == length
            && std::memcmp(result.payload.c_str(), prior, length) == 0
            && std::strcmp(result.shared_memory_name.c_str(), message.shared_memory_name) == 0
            && std::memcmp(view + offset, zeros, length) == 0);
    }

    ft_bool committed() const
    {
        uint8_t expected[length] = {17, 0, 19};
        const int32_t error = 37;
        std::memcpy(expected + length - sizeof(error), &error, sizeof(error));
        return (std::memcmp(view + offset, expected, length) == 0);
    }

    ft_bool available() const
    {
        ft_bool acquired = FT_FALSE;
        std::thread other([&]()
        {
            if (WaitForSingleObject(mutex, 1000) == WAIT_OBJECT_0)
                acquired = ReleaseMutex(mutex) != 0;
        });
        other.join();
        return (acquired);
    }

    ft_bool abandon()
    {
        ft_bool acquired = FT_FALSE;
        std::thread owner([&]() { acquired = WaitForSingleObject(mutex, 1000) == WAIT_OBJECT_0; });
        owner.join();
        return (acquired);
    }
};

struct cleanup_probe
{
    inline static thread_local cleanup_probe *active = ft_nullptr;
    cmp_cross_native_calls saved = g_cmp_cross_native;
    HANDLE mutex;
    const void *mapped = ft_nullptr;
    int32_t waits = 0;
    int32_t closes = 0;
    int32_t unlocks = 0;
    ft_bool deny;
    ft_bool valid = FT_TRUE;

    static LPVOID WINAPI map(HANDLE handle, DWORD access, DWORD high, DWORD low, SIZE_T length)
    {
        void *view = MapViewOfFile(handle, access, high, low, length);
        active->mapped = view;
        return (view);
    }

    static BOOL WINAPI unmap(LPCVOID view)
    {
        if (!view || view != active->mapped || !UnmapViewOfFile(view))
            active->valid = FT_FALSE;
        ++active->closes;
        SetLastError(ERROR_INVALID_HANDLE);
        return (FALSE);
    }

    static DWORD WINAPI wait(HANDLE mutex, DWORD budget)
    {
        ++active->waits;
        if (mutex != active->mutex)
            active->valid = FT_FALSE;
        if (active->deny)
        {
            SetLastError(ERROR_ACCESS_DENIED);
            return (WAIT_FAILED);
        }
        return (WaitForSingleObject(mutex, budget));
    }

    static BOOL WINAPI unlock(HANDLE mutex)
    {
        if (mutex != active->mutex)
            active->valid = FT_FALSE;
        ++active->unlocks;
        return (ReleaseMutex(mutex));
    }

    cleanup_probe(HANDLE handle, ft_bool deny_lock) : mutex(handle), deny(deny_lock)
    {
        active = this;
        g_cmp_cross_native.call_MapViewOfFile = map;
        g_cmp_cross_native.call_UnmapViewOfFile = unmap;
        g_cmp_cross_native.call_WaitForSingleObject = wait;
        g_cmp_cross_native.call_ReleaseMutex = unlock;
    }

    ~cleanup_probe()
    {
        g_cmp_cross_native = saved;
        active = ft_nullptr;
    }
};
}

// CP-WIN-01
FT_TEST(test_cross_process_public_receive_timeout)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(WAIT_OBJECT_0, WaitForSingleObject(f.mutex, 1000));
    int32_t status = FT_ERR_INTERNAL;
    int32_t saved_error = 0;
    std::thread caller([&]()
    {
        status = f.receive();
        saved_error = errno;
    });
    caller.join();
    const BOOL released = ReleaseMutex(f.mutex);
    FT_ASSERT(released);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ETIMEDOUT), status);
    FT_ASSERT_EQ(ETIMEDOUT, saved_error);
    FT_ASSERT(f.unchanged());
    FT_ASSERT(f.preserved());
    return (1);
}

// CP-WIN-02
FT_TEST(test_cross_process_public_write_timeout)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(WAIT_OBJECT_0, WaitForSingleObject(f.mutex, 1000));
    int32_t status = FT_ERR_INTERNAL;
    int32_t saved_error = 0;
    std::thread caller([&]()
    {
        status = f.write();
        saved_error = errno;
    });
    caller.join();
    const BOOL released = ReleaseMutex(f.mutex);
    FT_ASSERT(released);
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(ETIMEDOUT, saved_error);
    FT_ASSERT(f.unchanged());
    return (1);
}

// CP-WIN-03
FT_TEST(test_cross_process_public_write_abandoned)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT(f.abandon());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, f.write());
    FT_ASSERT(f.unchanged());
    FT_ASSERT(f.available());
    return (1);
}

// CP-WIN-04
FT_TEST(test_cross_process_public_receive_abandoned)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT(f.abandon());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, f.receive());
    FT_ASSERT(f.unchanged());
    FT_ASSERT(f.available());
    FT_ASSERT(f.preserved());
    return (1);
}

// CP-MC-05
FT_TEST(test_cross_process_public_recovery_before_unlock_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT(f.abandon());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_test_fail_next_unlock());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, f.receive());
    FT_ASSERT(f.unchanged());
    FT_ASSERT(f.available());
    FT_ASSERT(f.preserved());
    return (1);
}

// CP-WIN-05
FT_TEST(test_cross_process_public_oversize)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    uint8_t bytes[shared_record::length - sizeof(int32_t) + 1U]{};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cp_write_memory(f.message, bytes, sizeof(bytes), 41));
    FT_ASSERT(f.unchanged());
    FT_ASSERT(f.available());
    return (1);
}

// CP-WIN-06
FT_TEST(test_cross_process_public_unavailable)
{
    shared_record f;
    FT_ASSERT(f.initialize(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_IO, f.receive());
    FT_ASSERT(f.preserved());
    return (1);
}

// CP-WIN-07
FT_TEST(test_cross_process_public_commit_before_unlock_error)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cross_process_test_fail_next_unlock());
    FT_ASSERT_EQ(FT_ERR_IO, f.write());
    FT_ASSERT(f.committed());
    FT_ASSERT(f.available());
    return (1);
}

// CP-MC-01
FT_TEST(test_cross_process_public_receive_close_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    cleanup_probe probe(f.mutex, FT_FALSE);
    const int32_t status = f.receive();
    FT_ASSERT_EQ(1, probe.waits);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(1, probe.unlocks);
    FT_ASSERT(probe.valid);
    FT_ASSERT(f.available());
    FT_ASSERT(f.published());
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_INVALID_HANDLE), status);
    return (1);
}

// CP-MC-02
FT_TEST(test_cross_process_public_write_close_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    cleanup_probe probe(f.mutex, FT_FALSE);
    const int32_t status = f.write();
    FT_ASSERT_EQ(1, probe.waits);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(1, probe.unlocks);
    FT_ASSERT(probe.valid);
    FT_ASSERT(f.available());
    FT_ASSERT(f.committed());
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_INVALID_HANDLE), status);
    return (1);
}

// CP-MC-03
FT_TEST(test_cross_process_public_receive_first_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    cleanup_probe probe(f.mutex, FT_TRUE);
    const int32_t status = f.receive();
    FT_ASSERT_EQ(1, probe.waits);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, probe.unlocks);
    FT_ASSERT(probe.valid);
    FT_ASSERT(f.available());
    FT_ASSERT(f.preserved() && f.unchanged());
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED), status);
    return (1);
}

// CP-MC-04
FT_TEST(test_cross_process_public_write_first_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    cleanup_probe probe(f.mutex, FT_TRUE);
    const int32_t status = f.write();
    FT_ASSERT_EQ(1, probe.waits);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, probe.unlocks);
    FT_ASSERT(probe.valid);
    FT_ASSERT(f.available());
    FT_ASSERT(f.unchanged());
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED), status);
    return (1);
}

// CP-MC-06
FT_TEST(test_cross_process_public_zero_payload)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    uint8_t expected[shared_record::length]{};
    const int32_t code = 57;
    std::memcpy(expected + sizeof(expected) - sizeof(code), &code, sizeof(code));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cp_write_memory(f.message, ft_nullptr, 0, code));
    FT_ASSERT_EQ(0, std::memcmp(expected, f.view + f.offset, sizeof(expected)));
    return (1);
}

// CP-MC-07
FT_TEST(test_cross_process_public_exact_without_slot)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    f.message.error_memory_address = 0;
    uint8_t expected[shared_record::length];
    std::memset(expected, 0x71, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cp_write_memory(f.message, expected, sizeof(expected), 41));
    FT_ASSERT_EQ(0, std::memcmp(expected, f.view + f.offset, sizeof(expected)));
    return (1);
}

// CP-RS-01
FT_TEST(test_cross_process_public_destroyed_shared_memory_name)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.shared_memory_name.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    return (1);
}

// CP-RS-02
FT_TEST(test_cross_process_public_destroyed_payload)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.payload.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    return (1);
}

// CP-RS-07
FT_TEST(test_cross_process_public_reset_consumed)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    f.message.remote_memory_size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.receive());
    FT_ASSERT_EQ(FT_FALSE, f.result.consumed);
    FT_ASSERT_EQ(f.length, f.result.payload.size());
    FT_ASSERT_EQ(0, std::memcmp(f.result.payload.c_str(), f.prior, f.length));
    FT_ASSERT_EQ(0, std::strcmp(f.result.shared_memory_name.c_str(), f.message.shared_memory_name));
    return (1);
}

namespace
{
struct retirement_probe
{
    inline static thread_local retirement_probe *active = ft_nullptr;
    test_cma_failure_controller controller{};
    const void *name = ft_nullptr;
    const void *payload = ft_nullptr;
    int32_t names = 0;
    int32_t payloads = 0;
    ft_bool ready = FT_FALSE;

    static void release(void *memory, void *context)
    {
        if (memory && memory == active->name)
            ++active->names;
        if (memory && memory == active->payload)
            ++active->payloads;
        active->controller.hooks.deallocate(memory, context);
    }

    ft_bool begin()
    {
        if (test_cma_failure_controller_initialize(controller) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        ready = FT_TRUE;
        if (test_cma_failure_controller_begin(controller) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        active = this;
        auto hooks = controller.hooks;
        hooks.deallocate = release;
        return (cma_set_backend(&hooks) == FT_ERR_SUCCESS);
    }

    ~retirement_probe()
    {
        if (ready)
            (void)test_cma_failure_controller_destroy(controller);
        active = ft_nullptr;
    }
};
}

// CP-RS-03
FT_TEST(test_cross_process_public_retire_previous_buffers)
{
    retirement_probe probe;
    FT_ASSERT(probe.begin());
    shared_record f;
    FT_ASSERT(f.initialize());
    probe.name = f.result.shared_memory_name.c_str();
    probe.payload = f.result.payload.c_str();
    FT_ASSERT(probe.name && probe.payload && probe.name != probe.payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    FT_ASSERT_EQ(1, probe.names);
    FT_ASSERT_EQ(1, probe.payloads);
    return (1);
}

// CP-RS-04
FT_TEST(test_cross_process_public_name_allocation_failure)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    cleanup_probe probe(f.mutex, FT_FALSE);
    g_cmp_cross_native.call_UnmapViewOfFile = probe.saved.call_UnmapViewOfFile;
    g_cma_malloc_failure_for_test = {};
    const ft_size_t name_bytes = 2U * std::strlen(f.message.shared_memory_name) + 1U;
    FT_ASSERT(name_bytes > f.length + 1U);
    cma_set_alloc_limit(name_bytes - 1U);
    const int32_t status = f.receive();
    cma_set_alloc_limit(0U);
    const auto failed = g_cma_malloc_failure_for_test;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed.error);
    FT_ASSERT_EQ(name_bytes, failed.size);
    FT_ASSERT_STR_EQ("allocation limit", failed.phase);
    FT_ASSERT_EQ(0, probe.waits);
    FT_ASSERT(f.preserved() && f.unchanged());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT_EQ(1, probe.waits);
    FT_ASSERT(f.published());
    return (1);
}

// CP-RS-05
FT_TEST(test_cross_process_public_deny_shared_memory_name_publication)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.shared_memory_name.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.payload.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    const auto *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = f.result.shared_memory_name._mutex;
    const int32_t status = f.receive();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, f.result.consumed);
    FT_ASSERT(f.preserved() && f.unchanged());
    FT_ASSERT(f.available());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    return (1);
}

// CP-RS-06
FT_TEST(test_cross_process_public_deny_payload_publication)
{
    shared_record f;
    FT_ASSERT(f.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.shared_memory_name.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.result.payload.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    const auto *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = f.result.payload._mutex;
    const int32_t status = f.receive();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, f.result.consumed);
    FT_ASSERT(f.preserved() && f.unchanged());
    FT_ASSERT(f.available());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.queue());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.receive());
    FT_ASSERT(f.published());
    return (1);
}
#endif
