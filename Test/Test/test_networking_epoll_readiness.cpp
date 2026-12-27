#ifdef __linux__
# include "../test_internal.hpp"
# include "../../Modules/Networking/networking.hpp"
# include "../../Modules/System_utils/test_system_utils_runner.hpp"
# include <sys/socket.h>

FT_TEST(test_networking_epoll_leaves_empty_socket_read_interest_unready)
{
    int32_t sockets[2];
    FT_ASSERT_EQ(0, socketpair(AF_UNIX, SOCK_STREAM, 0, sockets));
    int32_t readable[] = {sockets[0], sockets[0]};
    int32_t writable[] = {sockets[0], sockets[0]};
    const int32_t ready = nw_poll(readable, 2, writable, 2, 0);
    nw_close(sockets[0]);
    nw_close(sockets[1]);
    FT_ASSERT_EQ(1, ready);
    FT_ASSERT_EQ(-1, readable[0]);
    FT_ASSERT_EQ(-1, readable[1]);
    FT_ASSERT_EQ(sockets[0], writable[0]);
    FT_ASSERT_EQ(sockets[0], writable[1]);
    return (1);
}
#endif

#ifdef __linux__

// NED-E16
FT_TEST(test_networking_loop_epoll_closed_fd)
{
    int32_t pair[2];
    FT_ASSERT_EQ(0, socketpair(AF_UNIX, SOCK_STREAM, 0, pair));
    int32_t descriptor = pair[0];
    nw_close(pair[0]);
    const auto result = nw_poll(&descriptor, 1, ft_nullptr, 0, 0);
    nw_close(pair[1]);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(pair[0], descriptor);
    return (1);
}
#endif
