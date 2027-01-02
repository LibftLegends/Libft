#include "../../Modules/Network/Networking/udp_socket.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"
#include "../../Modules/Multiplayer/Prediction/prediction.hpp"
#include "../../Modules/Multiplayer/Synchronisation/synchronisation.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <thread>

static constexpr uint64_t FINAL_TICK = 3601;

static int32_t simulate(void *, const ft_predicted_input &input, uint64_t (&fields)[64]) noexcept
{
    fields[0] += input.actions;
    fields[63] = input.tick;
    return (FT_ERR_SUCCESS);
}

static int32_t send_frames(udp_socket &sender, ft_bool acknowledge) noexcept
{
    ft_replica previous{};
    uint32_t replies = 0;
    double total = 0;
    double maximum = 0;
    uint64_t tick = 1;
    auto deadline = std::chrono::steady_clock::now();
    while (tick <= FINAL_TICK)
    {
        ft_replica next = previous;
        next.id = 42;
        next.tick = tick;
        simulate(nullptr, {tick, 1}, next.fields);
        const ft_replica *base = &previous;
        if (tick % 30 == 1)
            base = nullptr;
        uint8_t bytes[544]{};
        ft_size_t size = 0;
        if (replica_encode(base, next, bytes, sizeof(bytes), size))
            return (2);
        // Drop the 15th update in each block. Later deltas require the missing state.
        if (tick % 30 != 15)
        {
            auto sent = std::chrono::steady_clock::now();
            if (sender.send_to(bytes, size, 0, nullptr, 0) != static_cast<ssize_t>(size))
                return (3);
            if (acknowledge && !base)
            {
                uint8_t reply[9]{};
                sockaddr_storage peer{};
                socklen_t address_length = sizeof(peer);
                ssize_t received = sender.receive_from(reply, sizeof(reply), 0,
                    reinterpret_cast<sockaddr *>(&peer), &address_length);
                auto elapsed = std::chrono::steady_clock::now() - sent;
                if (received != 8 || std::memcmp(reply, bytes + 16, 8))
                {
                    std::fprintf(stderr, "Missing or incorrect reply at tick %u\n",
                        static_cast<uint32_t>(tick));
                    return (11);
                }
                double milliseconds = std::chrono::duration<double, std::milli>(elapsed).count();
                replies++;
                total += milliseconds;
                if (milliseconds > maximum)
                    maximum = milliseconds;
            }
        }
        previous = next;
        deadline += std::chrono::milliseconds(12 + (tick * 7) % 10);
        std::this_thread::sleep_until(deadline);
        tick++;
    }
    if (acknowledge)
    {
        if (replies != 121)
            return (12);
        std::printf("Baseline replies %u, mean RTT %.3f ms, maximum RTT %.3f ms\n",
            replies, total / replies, maximum);
    }
    std::puts("Sent 3481 updates with 120 intentional drops");
    return (0);
}

// Test fixture only. Echo the attempted tick and the state actually retained.
static int32_t reply_state(udp_socket &receiver, const sockaddr_storage &peer,
    socklen_t address_length, const uint8_t *packet, uint64_t retained, uint8_t accepted) noexcept
{
    uint8_t reply[17]{};
    std::memcpy(reply, packet + 16, 8);
    uint32_t index = 0;
    while (index < 8)
    {
        reply[8 + index] = static_cast<uint8_t>(retained >> (8U * index));
        ++index;
    }
    reply[16] = accepted;
    if (receiver.send_to(reply, sizeof(reply), 0, reinterpret_cast<const sockaddr *>(&peer),
            address_length) != static_cast<ssize_t>(sizeof(reply)))
        return (14);
    return (0);
}

static int32_t receive_frames(udp_socket &receiver, ft_bool acknowledge, ft_bool audit) noexcept
{
    ft_multiplayer_session session;
    ft_entity_handle player{};
    if (session.initialize(1) || session.join(42, player)
        || session.set_ready(player, FT_TRUE) || session.start(1))
        return (4);
    ft_replica state{};
    ft_tick_sync clock{};
    uint32_t rejected = 0;
    uint32_t accepted = 0;
    uint32_t recoveries = 0;
    double longest = 0;
    if (audit)
    {
        std::puts("Ready");
        std::fflush(stdout);
    }
    auto last = std::chrono::steady_clock::now();
    while (state.tick < FINAL_TICK)
    {
        uint8_t bytes[545]{};
        sockaddr_storage peer{};
        socklen_t address_length = sizeof(peer);
        ssize_t size = receiver.receive_from(bytes, sizeof(bytes), 0,
            reinterpret_cast<sockaddr *>(&peer), &address_length);
        if (size <= 0)
            return (5);
        auto now = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(now - last).count();
        if (accepted && elapsed > longest)
            longest = elapsed;
        last = now;
        ft_replica previous = state;
        int32_t status = replica_apply(state, bytes, static_cast<ft_size_t>(size));
        if (status == FT_ERR_INVALID_STATE)
        {
            if (previous.tick != state.tick || previous.id != state.id
                || std::memcmp(previous.fields, state.fields, sizeof(state.fields)))
                return (6);
            if (audit && reply_state(receiver, peer, address_length, bytes, state.tick, 0))
                return (14);
            rejected++;
            continue;
        }
        uint64_t id = 0;
        if (status || session.identify(player, id) || state.id != id || state.tick > FINAL_TICK
            || state.fields[0] != state.tick || state.fields[63] != state.tick)
            return (7);
        if (audit)
        {
            uint32_t field = 1;
            while (field < 63)
            {
                if (state.fields[field] != 0)
                    return (15);
                ++field;
            }
        }
        if (state.tick > previous.tick + 1)
            recoveries++;
        ft_predicted_input inputs[2] = {{state.tick + 1, 1}, {state.tick + 2, 1}};
        ft_replica predicted{};
        if (prediction_reconcile(state, inputs, 2, simulate, nullptr, predicted)
            || predicted.tick != state.tick + 2 || predicted.fields[0] != predicted.tick)
            return (8);
        // A synthetic two-tick round trip keeps the interpolation oracle deterministic.
        uint64_t ticks[2] = {state.tick, predicted.tick};
        ft_tick_pair pair{};
        if (sync_observe(clock, state.tick, state.tick + 2, state.tick)
            || sync_playback(clock, state.tick + 2, 0, ticks, 2, pair)
            || pair.first != 0 || pair.second != 1 || pair.fraction < 0.499 || pair.fraction > 0.501)
            return (9);
        if (acknowledge && state.tick % 30 == 1
            && receiver.send_to(bytes + 16, 8, 0, reinterpret_cast<sockaddr *>(&peer),
                address_length) != 8)
            return (13);
        if (audit && reply_state(receiver, peer, address_length, bytes, state.tick, 1))
            return (14);
        accepted++;
    }
    std::printf("Accepted %u, rejected %u, recovered %u, longest arrival gap %.2f ms\n",
        accepted, rejected, recoveries, longest);
    if (!recoveries || !rejected || !accepted || session.finish() || session.leave(player)
        || session.destroy())
        return (10);
    return (0);
}

static int32_t run_peer(const char *role, const char *address, ft_bool acknowledge, ft_bool audit) noexcept
{
    SocketConfig config;
    udp_socket socket;
    ft_bool receive = std::strcmp(role, "receive") == 0;
    in_addr parsed{};
    if ((!receive && std::strcmp(role, "send")) || std::strlen(address) >= sizeof(config._ip)
        || inet_pton(AF_INET, address, &parsed) != 1 || config.initialize())
        return (1);
    std::memcpy(config._ip, address, std::strlen(address) + 1);
    config._type = SocketType::CLIENT;
    if (receive)
        config._type = SocketType::SERVER;
    config._port = 39461;
    config._protocol = IPPROTO_UDP;
    config._recv_timeout = 15000;
    if (socket.initialize() || socket.initialize(config))
        return (1);
    if (receive)
        return (receive_frames(socket, acknowledge, audit));
    return (send_frames(socket, acknowledge));
}

int main(int argc, char **argv)
{
    const ft_bool audit = argc == 4 && !std::strcmp(argv[3], "--audit")
        && !std::strcmp(argv[1], "receive");
    const ft_bool acknowledge = argc == 4 && !std::strcmp(argv[3], "--ack");
    if (argc != 3 && !acknowledge && !audit)
        return (1);
#ifdef _WIN32
    WSADATA data{};
    if (WSAStartup(MAKEWORD(2, 2), &data))
        return (1);
#endif
    int32_t result = run_peer(argv[1], argv[2], acknowledge, audit);
#ifdef _WIN32
    WSACleanup();
#endif
    return (result);
}
