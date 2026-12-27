#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_cmp_socket_send_all_validates_length_and_reports_progress)
{
    const char payload = 'x';
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cmp_socket_send_all(-1, ft_nullptr, 0, 0, &sent));
    FT_ASSERT_EQ(0, sent);
    sent = 19;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_socket_send_all(-1, &payload, 0, 0, &sent));
    FT_ASSERT_EQ(0, sent);
    sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, cmp_socket_send_all(-1, &payload, 1, 0, &sent));
    FT_ASSERT_EQ(0, sent);
    sent = 19;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cmp_socket_send_all(-1, &payload, UINT64_MAX, 0, &sent));
    FT_ASSERT_EQ(0, sent);
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)
static int32_t send_loopback_datagram(SOCKET receiver, SOCKET sender)
{
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t address_length = sizeof(address);
    const DWORD receive_timeout = 2000U;
    if (setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO,
            reinterpret_cast<const char *>(&receive_timeout), sizeof(receive_timeout)) != 0
        || bind(receiver, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) != 0
        || getsockname(receiver, reinterpret_cast<sockaddr *>(&address), &address_length) != 0
        || connect(sender, reinterpret_cast<const sockaddr *>(&address), address_length) != 0)
        return (FT_ERR_IO);

    const char payload[] = {'a', '\0', 'z'};
    char received[sizeof(payload)];
    int64_t sent = 0;
    const int32_t status = cmp_socket_send_all(static_cast<intptr_t>(sender), payload,
        sizeof(payload), 0, &sent);
    if (status != FT_ERR_SUCCESS || sent != static_cast<int64_t>(sizeof(payload))
        || recv(receiver, received, sizeof(received), 0) != static_cast<int32_t>(sizeof(payload)))
        return (FT_ERR_IO);
    if (ft_memcmp(payload, received, sizeof(payload)) != 0)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_cmp_socket_send_all_transfers_windows_loopback_payload)
{
    WSADATA winsock_data;
    FT_ASSERT_EQ(0, WSAStartup(MAKEWORD(2, 2), &winsock_data));
    const SOCKET receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    const SOCKET sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    int32_t status = FT_ERR_IO;
    if (receiver != INVALID_SOCKET && sender != INVALID_SOCKET)
        status = send_loopback_datagram(receiver, sender);
    if (sender != INVALID_SOCKET)
        closesocket(sender);
    if (receiver != INVALID_SOCKET)
        closesocket(receiver);
    WSACleanup();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    return (1);
}
#endif
