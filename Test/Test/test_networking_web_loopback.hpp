#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Networking/websocket_client.hpp"
#include "../../Modules/Networking/websocket_server.hpp"
#include "../../Modules/Networking/http_server.hpp"
#include "../../Modules/Networking/http_client.hpp"
#include "../../Modules/Template/move.hpp"

namespace
{
struct web_loopback
{
    int32_t runtime = ft_socket_runtime_acquire();
    int32_t listener = -1;
    int32_t local = -1;
    int32_t peer = -1;
    uint16_t port = 0;

    static ft_bool bound(int32_t fd, uint16_t &value)
    {
        sockaddr_in address{};
        socklen_t length = sizeof(address);
        if (fd < 0 || getsockname(fd, reinterpret_cast<sockaddr *>(&address), &length) != 0)
            return (FT_FALSE);
        value = ntohs(address.sin_port);
        return (value != 0U);
    }

    int32_t open_pair()
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, runtime);
        listener = nw_socket(AF_INET, SOCK_STREAM, 0);
        FT_ASSERT(listener >= 0);
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        FT_ASSERT_EQ(0, nw_bind(listener, reinterpret_cast<sockaddr *>(&address), sizeof(address)));
        FT_ASSERT_EQ(0, nw_listen(listener, 2));
        FT_ASSERT(bound(listener, port));
        address.sin_port = htons(port);
        local = nw_socket(AF_INET, SOCK_STREAM, 0);
        FT_ASSERT(local >= 0);
        FT_ASSERT_EQ(0, nw_connect(local, reinterpret_cast<sockaddr *>(&address), sizeof(address)));
        socklen_t length = sizeof(address);
        peer = nw_accept(listener, reinterpret_cast<sockaddr *>(&address), &length);
        FT_ASSERT(peer >= 0);
        return (1);
    }

    int32_t attach(ft_websocket_client &owner)
    {
        FT_ASSERT(open_pair());
        FT_ASSERT(owner._socket.reset(local));
        local = -1;
        return (1);
    }

    ~web_loopback()
    {
        if (peer >= 0)
            (void)nw_close(peer);
        if (local >= 0)
            (void)nw_close(local);
        if (listener >= 0)
            (void)nw_close(listener);
        if (runtime == FT_ERR_SUCCESS)
            ft_socket_runtime_release();
    }
};
}
