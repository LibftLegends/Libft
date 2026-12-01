#ifdef _WIN32
# include "../test_internal.hpp"
# include "../../Modules/CMA/CMA.hpp"
# include "../../Modules/Networking/networking.hpp"
# include "../../Modules/Networking/socket_handle.hpp"
# include "../../Modules/System_utils/test_system_utils_runner.hpp"
# include <io.h>
# include <fcntl.h>

FT_TEST(test_networking_poll_reports_ready_pipe_and_socket_together)
{
    ft_socket_handle socket;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, socket.initialize());
    FT_ASSERT(socket.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)));
    FT_ASSERT(socket.is_valid());

    int32_t pipe_descriptors[2];
    FT_ASSERT_EQ(0, _pipe(pipe_descriptors, 4096, _O_BINARY));
    cma_set_alloc_limit(1U);
    int32_t readable = pipe_descriptors[0];
    int32_t writable = socket.get();
    const int32_t idle_ready = nw_poll(&readable, 1, &writable, 1, 0);
    const int32_t idle_readable = readable;
    const int32_t idle_writable = writable;
    int32_t idle_pipe = pipe_descriptors[0];
    const int32_t timed_ready = nw_poll(&idle_pipe, 1, ft_nullptr, 0, 5);

    const int32_t write_result = _write(pipe_descriptors[1], "x", 1);
    readable = pipe_descriptors[0];
    writable = socket.get();
    const int32_t ready = nw_poll(&readable, 1, &writable, 1, 0);
    char read_byte = '\0';
    int32_t read_result = -1;
    if (write_result == 1)
        read_result = _read(pipe_descriptors[0], &read_byte, 1);
    _close(pipe_descriptors[1]);
    int32_t end_readable = pipe_descriptors[0];
    const int32_t end_ready = nw_poll(&end_readable, 1, ft_nullptr, 0, 0);
    cma_set_alloc_limit(0U);
    char end_byte;
    const int32_t end_result = _read(pipe_descriptors[0], &end_byte, 1);
    _close(pipe_descriptors[0]);

    FT_ASSERT_EQ(1, idle_ready);
    FT_ASSERT_EQ(-1, idle_readable);
    FT_ASSERT_EQ(socket.get(), idle_writable);
    FT_ASSERT_EQ(0, timed_ready);
    FT_ASSERT_EQ(-1, idle_pipe);
    FT_ASSERT_EQ(1, write_result);
    FT_ASSERT_EQ(2, ready);
    FT_ASSERT_EQ(pipe_descriptors[0], readable);
    FT_ASSERT_EQ(socket.get(), writable);
    FT_ASSERT_EQ(1, read_result);
    FT_ASSERT_EQ('x', read_byte);
    FT_ASSERT_EQ(1, end_ready);
    FT_ASSERT_EQ(pipe_descriptors[0], end_readable);
    FT_ASSERT_EQ(0, end_result);
    return (1);
}
FT_TEST(test_networking_poll_preserves_order_and_merges_ready_directions)
{
    ft_socket_handle sender;
    ft_socket_handle receiver;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sender.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.initialize());
    FT_ASSERT(sender.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)));
    FT_ASSERT(receiver.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t address_size = sizeof(address);
    FT_ASSERT_EQ(0, nw_bind(receiver.get(), reinterpret_cast<sockaddr *>(&address),
        address_size));
    FT_ASSERT_EQ(0, getsockname(receiver.get(), reinterpret_cast<sockaddr *>(&address),
        &address_size));
    FT_ASSERT_EQ(1, nw_sendto(sender.get(), "x", 1U, 0,
        reinterpret_cast<const sockaddr *>(&address), address_size));
    int32_t read_descriptors[] = {receiver.get(), -7};
    int32_t write_descriptors[] = {sender.get(), -9, receiver.get()};
    FT_ASSERT_EQ(2, nw_poll(read_descriptors, 2, write_descriptors, 3, 0));
    FT_ASSERT_EQ(receiver.get(), read_descriptors[0]);
    FT_ASSERT_EQ(-1, read_descriptors[1]);
    FT_ASSERT_EQ(sender.get(), write_descriptors[0]);
    FT_ASSERT_EQ(-1, write_descriptors[1]);
    FT_ASSERT_EQ(receiver.get(), write_descriptors[2]);

    read_descriptors[0] = sender.get();
    read_descriptors[1] = receiver.get();
    FT_ASSERT_EQ(2, nw_poll(read_descriptors, 2, write_descriptors, 3, 0));
    FT_ASSERT_EQ(-1, read_descriptors[0]);
    FT_ASSERT_EQ(receiver.get(), read_descriptors[1]);

    constexpr int32_t WIDE_COUNT = FD_SETSIZE + 1;
    int32_t wide_reads[WIDE_COUNT];
    int32_t index = 0;
    while (index < WIDE_COUNT)
        wide_reads[index++] = -7;
    wide_reads[0] = sender.get();
    wide_reads[WIDE_COUNT - 2] = receiver.get();
    wide_reads[WIDE_COUNT - 1] = receiver.get();
    FT_ASSERT_EQ(2, nw_poll(wide_reads, WIDE_COUNT, write_descriptors, 3, 0));
    FT_ASSERT_EQ(-1, wide_reads[0]);
    FT_ASSERT_EQ(-1, wide_reads[1]);
    FT_ASSERT_EQ(receiver.get(), wide_reads[WIDE_COUNT - 2]);
    FT_ASSERT_EQ(receiver.get(), wide_reads[WIDE_COUNT - 1]);
    FT_ASSERT_EQ(sender.get(), write_descriptors[0]);
    FT_ASSERT_EQ(-1, write_descriptors[1]);
    FT_ASSERT_EQ(receiver.get(), write_descriptors[2]);
    return (1);
}
#endif
