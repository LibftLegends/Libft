#include "../../Modules/Network/Networking/udp_socket.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"
#include "../../Modules/Multiplayer/Replication/replication.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <thread>

struct replica_packet
{
    uint8_t bytes[544] = {};
    ft_size_t size = 0U;
};

static bool exchange_packet(udp_socket &sender, udp_socket &receiver,
    const ft_replica *previous, const ft_replica &snapshot, replica_packet &packet)
{
    uint8_t wire[544] = {};
    ft_size_t size = 0U;
    sockaddr_storage peer = {};
    socklen_t length = sizeof(peer);
    if (replica_encode(previous, snapshot, wire, sizeof(wire), size)
        || sender.send_to(wire, size, 0, nullptr, 0) != static_cast<ssize_t>(size)
        || receiver.receive_from(packet.bytes, sizeof(packet.bytes), 0,
            reinterpret_cast<sockaddr *>(&peer), &length) != static_cast<ssize_t>(size))
        return (false);
    packet.size = size;
    return (std::memcmp(packet.bytes, wire, size) == 0);
}

static bool matches(const ft_replica &actual, const ft_replica &expected)
{
    return (actual.id == expected.id && actual.tick == expected.tick
        && std::memcmp(actual.fields, expected.fields, sizeof(actual.fields)) == 0);
}

static int32_t run_transport()
{
    SocketConfig config;
    udp_socket receiver;
    udp_socket sender;
    sockaddr_in local = {};
    socklen_t length = sizeof(local);
    if (config.initialize())
        return (1);
    std::strcpy(config._ip, "127.0.0.1");
    config._type = SocketType::SERVER;
    config._protocol = IPPROTO_UDP;
    config._port = 0;
    config._recv_timeout = 1500;
    if (receiver.initialize() || receiver.initialize(config)
        || getsockname(receiver.get_fd(), reinterpret_cast<sockaddr *>(&local), &length)
        || local.sin_addr.s_addr != htonl(INADDR_LOOPBACK))
        return (2);
    config._type = SocketType::CLIENT;
    config._port = ntohs(local.sin_port);
    ft_multiplayer_session session;
    ft_entity_handle player = {};
    if (sender.initialize() || sender.initialize(config)
        || session.initialize(1U) || session.join(42U, player))
        return (3);
    ft_replica client = {};
    const ft_replica first = {1U, 1U, {10U}};
    replica_packet packet;
    if (!exchange_packet(sender, receiver, nullptr, first, packet) || packet.size != 544U
        || replica_apply(client, packet.bytes, packet.size) || !matches(client, first))
        return (4);
    ft_replica second = first;
    second.tick = 2U;
    second.fields[63] = 100U;
    // Discard the second tick at the receive boundary.
    if (!exchange_packet(sender, receiver, &first, second, packet) || packet.size != 40U)
        return (5);
    ft_replica third = second;
    third.tick = 3U;
    third.fields[0] = 20U;
    replica_packet delayed;
    if (!exchange_packet(sender, receiver, &second, third, delayed)
        || replica_apply(client, delayed.bytes, delayed.size) != FT_ERR_INVALID_STATE
        || !matches(client, first))
        return (6);
    ft_replica fourth = third;
    fourth.tick = 4U;
    fourth.fields[32] = 50U;
    if (!exchange_packet(sender, receiver, nullptr, fourth, packet)
        || replica_apply(client, packet.bytes, packet.size) || !matches(client, fourth))
        return (7);
    std::this_thread::sleep_for(std::chrono::milliseconds(15));
    if (replica_apply(client, delayed.bytes, delayed.size) != FT_ERR_INVALID_STATE
        || !matches(client, fourth)
        || replica_apply(client, packet.bytes, packet.size) != FT_ERR_INVALID_STATE
        || !matches(client, fourth))
        return (8);
    const ft_entity_handle old = player;
    uint64_t id = 0U;
    if (sender.destroy() || session.leave(player)
        || sender.initialize() || sender.initialize(config) || session.join(42U, player)
        || session.identify(old, id) == FT_ERR_SUCCESS || session.identify(player, id) || id != 42U)
        return (9);
    // Start the new stream with a distinct ID before accepting packets.
    const ft_replica restart = {2U, 1U, {7U}};
    client = {};
    client.id = restart.id;
    const ft_replica empty = client;
    if (replica_apply(client, packet.bytes, packet.size) != FT_ERR_INVALID_STATE
        || !matches(client, empty) || !exchange_packet(sender, receiver, nullptr, restart, packet)
        || replica_apply(client, packet.bytes, packet.size) || !matches(client, restart))
        return (10);
    ft_replica next = restart;
    ++next.tick;
    ++next.fields[0];
    if (!exchange_packet(sender, receiver, &restart, next, packet)
        || replica_apply(client, packet.bytes, packet.size) || !matches(client, next))
        return (11);
    if (sender.destroy() || receiver.destroy() || session.destroy() || config.destroy())
        return (12);
    return (0);
}

int main()
{
#ifdef _WIN32
    WSADATA data = {};
    if (WSAStartup(MAKEWORD(2, 2), &data))
        return (13);
#endif
    const int32_t status = run_transport();
#ifdef _WIN32
    WSACleanup();
#endif
    std::printf("UDP replication loss, delay and reconnect status %d\n", status);
    return (status);
}
