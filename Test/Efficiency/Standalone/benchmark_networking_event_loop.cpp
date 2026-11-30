#include "../../../Modules/Networking/networking.hpp"
#include "../../../Modules/Networking/socket_handle.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>

static int32_t measure_count(uint32_t socket_count, uint32_t interest_mask,
    uint32_t read_stride = 0U)
{
    constexpr uint32_t SOCKET_CAPACITY = 96U;
    ft_socket_handle sockets[SOCKET_CAPACITY];
    ft_socket_handle sender;
    if (read_stride != 0U && (sender.initialize() != FT_ERR_SUCCESS
        || !sender.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP))))
        return (1);
    event_loop loop;
    if (event_loop_initialize(&loop) != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0U;
    while (index < socket_count)
    {
        ft_socket_handle &socket = sockets[index];
        if (socket.initialize() != FT_ERR_SUCCESS
            || !socket.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) || !socket.is_valid()
            || event_loop_add_interest(&loop, socket.get(), interest_mask) != FT_ERR_SUCCESS)
        {
            event_loop_destroy(&loop);
            return (1);
        }
        if (read_stride != 0U && index % read_stride == 0U)
        {
            sockaddr_in address{};
            address.sin_family = AF_INET;
            address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            socklen_t address_size = sizeof(address);
            if (nw_bind(socket.get(), reinterpret_cast<sockaddr *>(&address), address_size) != 0
                || getsockname(socket.get(), reinterpret_cast<sockaddr *>(&address), &address_size) != 0
                || nw_sendto(sender.get(), "x", 1U, 0,
                    reinterpret_cast<const sockaddr *>(&address), address_size) != 1)
            {
                event_loop_destroy(&loop);
                return (1);
            }
        }
        ++index;
    }
    ft_size_t allocations_before = 0;
    ft_size_t allocations_after = 0;
    ft_size_t frees = 0;
    const int32_t before_result = cma_get_stats(&allocations_before, &frees);
    uint32_t expected_readable = 0U;
    if (read_stride != 0U)
        expected_readable = (socket_count + read_stride - 1U) / read_stride;
    uint32_t expected_ready = socket_count;
    if ((interest_mask & EVENT_LOOP_INTEREST_WRITE) == 0U)
        expected_ready = expected_readable;
    constexpr uint32_t ITERATIONS = 2000;
    uint32_t iteration = 0;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS
        && event_loop_run(&loop, 0) == static_cast<int32_t>(expected_ready))
        ++iteration;
    const double elapsed_us = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    const int32_t after_result = cma_get_stats(&allocations_after, &frees);
    uint32_t readable = 0U;
    index = 0U;
    while (iteration == ITERATIONS && index < expected_ready)
    {
        if ((loop.ready_events[index].ready_mask & EVENT_LOOP_READY_READ) != 0U)
            ++readable;
        ++index;
    }
    event_loop_destroy(&loop);
    if (iteration != ITERATIONS || before_result != FT_ERR_SUCCESS || after_result != FT_ERR_SUCCESS)
        return (1);
    if (readable != expected_readable)
        return (1);
    std::printf("%u watched sockets mask=%u readable=%u: %" FT_PRIu64
        " allocations, %.2f us per wait (%u waits)\n", socket_count, interest_mask, readable,
        allocations_after - allocations_before, elapsed_us / ITERATIONS, ITERATIONS);
    return (0);
}

static int32_t measure_interest_updates(uint32_t socket_count, uint32_t target)
{
    constexpr uint32_t SOCKET_CAPACITY = 96U;
    constexpr uint32_t ITERATIONS = 50000U;
    ft_socket_handle sockets[SOCKET_CAPACITY];
    event_loop loop;
    if (event_loop_initialize(&loop) != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0U;
    uint32_t target_rank = 0U;
    while (index < socket_count)
    {
        uint32_t mask = EVENT_LOOP_INTEREST_WRITE;
        if (index != target && (index % 3U) != 2U)
        {
            mask |= EVENT_LOOP_INTEREST_READ;
            if (index < target)
                ++target_rank;
        }
        if (sockets[index].initialize() != FT_ERR_SUCCESS
            || !sockets[index].reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP))
            || !sockets[index].is_valid()
            || event_loop_add_interest(&loop, sockets[index].get(), mask) != FT_ERR_SUCCESS)
        {
            event_loop_destroy(&loop);
            return (1);
        }
        ++index;
    }
    const int32_t descriptor = sockets[target].get();
    const int32_t read_count = loop.read_count;
    uint32_t completed = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (completed < ITERATIONS
        && event_loop_add_interest(&loop, descriptor, EVENT_LOOP_INTEREST_READ) == FT_ERR_SUCCESS
        && loop.read_count == read_count + 1
        && loop.read_file_descriptors[target_rank] == descriptor
        && event_loop_remove_interest(&loop, descriptor, EVENT_LOOP_INTEREST_READ) == FT_ERR_SUCCESS
        && loop.read_count == read_count)
        ++completed;
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    event_loop_destroy(&loop);
    if (completed != ITERATIONS)
        return (1);
    std::printf("update sockets=%u target=%u %.2f ns/pair rank=%u\n",
        socket_count, target, elapsed / ITERATIONS, target_rank);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--interest-updates") == 0)
    {
        if (measure_interest_updates(1U, 0U) != 0
            || measure_interest_updates(96U, 0U) != 0
            || measure_interest_updates(96U, 48U) != 0
            || measure_interest_updates(96U, 88U) != 0)
            return (1);
        return (measure_interest_updates(96U, 95U));
    }
    if (argument_count != 1)
        return (1);
    if (measure_count(1U, EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(48U, EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(48U, EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(48U, EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE, 4U) != 0
        || measure_count(64U, EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(64U, EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(64U, EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE, 4U) != 0
        || measure_count(96U, EVENT_LOOP_INTEREST_WRITE) != 0
        || measure_count(96U, EVENT_LOOP_INTEREST_READ, 32U) != 0
        || measure_count(96U, EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE, 4U) != 0)
        return (1);
    return (0);
}
