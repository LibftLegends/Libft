#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Compatebility/compatebility_cross_process.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if defined(_WIN32)
# include <winsock2.h>
# include <windows.h>
# include <cstdio>

static ft_bool exercise_cross_process_memory(SOCKET sender, SOCKET receiver, HANDLE mutex,
    unsigned char *view, cross_process_message &message)
{
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t address_length = sizeof(address);
    const DWORD timeout = 2000;
    if (bind(receiver, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) != 0
        || getsockname(receiver, reinterpret_cast<sockaddr *>(&address), &address_length) != 0
        || connect(sender, reinterpret_cast<const sockaddr *>(&address), address_length) != 0
        || setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char *>(&timeout),
            sizeof(timeout)) != 0 || sender > INT32_MAX || receiver > INT32_MAX)
        return (FT_FALSE);

    const auto outgoing = static_cast<int32_t>(sender);
    const auto incoming = static_cast<int32_t>(receiver);
    const uint8_t payload[] = {'p', '\0', 'q'};
    constexpr ft_size_t DATA_OFFSET = 64;
    const ft_size_t readable = message.remote_memory_size - DATA_OFFSET;
    const ft_size_t writable = readable - sizeof(int32_t);
    (void)ft_memcpy(view, &mutex, sizeof(mutex));
    (void)ft_memset(view + DATA_OFFSET, 0x7f, readable);
    if (cp_write_memory(message, payload, sizeof(payload), 23) != FT_ERR_SUCCESS
        || ft_memcmp(view + DATA_OFFSET, payload, sizeof(payload)) != 0
        || view[DATA_OFFSET + sizeof(payload)] != 0 || view[DATA_OFFSET + writable - 1U] != 0)
        return (FT_FALSE);
    int32_t stored_error = 0;
    (void)ft_memcpy(&stored_error, view + DATA_OFFSET + writable, sizeof(stored_error));
    if (stored_error != 23 || cp_send_descriptor(outgoing, message) != FT_ERR_SUCCESS)
        return (FT_FALSE);

    cross_process_read_result result{};
    if (result.payload.initialize("previous") != FT_ERR_SUCCESS)
        return (FT_FALSE);
    cma_set_alloc_limit(readable - 1U);
    const int32_t allocation_status = cp_receive_memory(incoming, result);
    cma_set_alloc_limit(0);
    if (allocation_status != FT_ERR_NO_MEMORY || result.consumed != FT_FALSE
        || ft_strcmp(result.payload.c_str(), "previous") != 0 || view[DATA_OFFSET] != 'p'
        || cp_send_descriptor(outgoing, message) != FT_ERR_SUCCESS)
        return (FT_FALSE);

    cma_set_alloc_limit(readable + 1U);
    const int32_t receive_status = cp_receive_memory(incoming, result);
    cma_set_alloc_limit(0);
    if (receive_status != FT_ERR_SUCCESS || result.consumed != FT_TRUE
        || result.payload.size() != readable || result.payload.c_str()[readable] != '\0'
        || ft_memcmp(result.payload.c_str(), payload, sizeof(payload)) != 0
        || ft_strcmp(result.shared_memory_name.c_str(), message.shared_memory_name) != 0)
        return (FT_FALSE);
    (void)ft_memcpy(&stored_error, result.payload.c_str() + writable, sizeof(stored_error));
    if (stored_error != 23 || view[DATA_OFFSET] != 0 || view[message.remote_memory_size - 1U] != 0)
        return (FT_FALSE);
# if defined(LIBFT_TEST_BUILD)
    if (cp_write_memory(message, payload, sizeof(payload), 24) != FT_ERR_SUCCESS
        || cp_send_descriptor(outgoing, message) != FT_ERR_SUCCESS
        || cmp_cross_process_test_fail_next_unlock() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (cp_receive_memory(incoming, result) == FT_ERR_SUCCESS || result.consumed != FT_TRUE
        || ft_memcmp(result.payload.c_str(), payload, sizeof(payload)) != 0
        || view[DATA_OFFSET] != 0)
        return (FT_FALSE);
# endif
    return (FT_TRUE);
}

FT_TEST(test_cross_process_memory_windows_exact_buffer_and_retry)
{
    constexpr DWORD MAPPING_SIZE = 4096;
    cross_process_message message{};
    message.stack_base_address = 0x1000U;
    message.shared_mutex_address = message.stack_base_address;
    message.remote_memory_address = message.stack_base_address + 64U;
    message.remote_memory_size = MAPPING_SIZE;
    message.error_memory_address = message.stack_base_address + MAPPING_SIZE - sizeof(int32_t);
    std::snprintf(message.shared_memory_name, sizeof(message.shared_memory_name),
        "LibftCrossProcessMemoryTest_%u", static_cast<uint32_t>(GetCurrentProcessId()));

    WSADATA winsock;
    FT_ASSERT_EQ(0, WSAStartup(MAKEWORD(2, 2), &winsock));
    const SOCKET sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    const SOCKET receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    const HANDLE mutex = CreateMutexA(ft_nullptr, FALSE, ft_nullptr);
    const HANDLE mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, ft_nullptr, PAGE_READWRITE,
        0, MAPPING_SIZE, message.shared_memory_name);
    unsigned char *view = ft_nullptr;
    if (mapping != ft_nullptr)
        view = static_cast<unsigned char *>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, MAPPING_SIZE));

    ft_bool passed = FT_FALSE;
    if (view != ft_nullptr && mutex != ft_nullptr && sender != INVALID_SOCKET && receiver != INVALID_SOCKET)
        passed = exercise_cross_process_memory(sender, receiver, mutex, view, message);
    if (view != ft_nullptr)
        UnmapViewOfFile(view);
    if (mapping != ft_nullptr)
        CloseHandle(mapping);
    if (mutex != ft_nullptr)
        CloseHandle(mutex);
    if (sender != INVALID_SOCKET)
        closesocket(sender);
    if (receiver != INVALID_SOCKET)
        closesocket(receiver);
    WSACleanup();
    FT_ASSERT_EQ(FT_TRUE, passed);
    return (1);
}
#endif
