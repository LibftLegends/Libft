#include "../../Test/networking_test_support.hpp"
#include <chrono>
#include <cstdio>

static void count_event(const networking_message_event &, void *user_data) noexcept
{
    ++*static_cast<uint64_t *>(user_data);
    return ;
}

static int32_t measure_poll(uint32_t connection_count, ft_bool mixed, ft_bool with_callback,
    ft_bool report_callbacks = FT_FALSE)
{
    constexpr uint32_t MAX_CONNECTIONS = 512U;
    networking_test_idle_datagram_io io;
    networking_message_transport_config configuration;
    configuration.enable_encryption = FT_FALSE;
    configuration.enable_authenticated_handshake = FT_FALSE;
    configuration.enable_thread_safety = FT_TRUE;
    configuration.maximum_connections = MAX_CONNECTIONS;
    configuration.maximum_events = MAX_CONNECTIONS * 2U;
    networking_message_transport transport;
    networking_message_connection connections[MAX_CONNECTIONS];
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    if (transport.initialize(configuration, io) != FT_ERR_SUCCESS)
        return (1);
    uint64_t callbacks = 0U;
    if (with_callback && transport.set_event_callback(count_event, &callbacks) != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0U;
    while (index < connection_count)
    {
        if (transport.open_connection(endpoint, connections[index]) != FT_ERR_SUCCESS)
            return (2);
        if (mixed && index % 2U == 0U)
        {
            if (connections[index].close() != FT_ERR_SUCCESS
                || connections[index].get_state() != networking_message_connection_state::CLOSED)
                return (3);
        }
        ++index;
    }
    if (transport.poll() != FT_ERR_SUCCESS)
        return (4);
    const uint64_t sent_before = io.sent_datagrams;
    const uint64_t callbacks_before = callbacks;
    uint32_t iterations = 4096U;
    if (connection_count == 0U)
        iterations = 65536U;
    if (connection_count == MAX_CONNECTIONS)
        iterations = 1024U;
    uint32_t iteration = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < iterations)
    {
        if (transport.poll() != FT_ERR_SUCCESS)
            return (5);
        ++iteration;
    }
    const double elapsed_us = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (io.sent_datagrams != sent_before || callbacks != callbacks_before)
        return (6);
    if (report_callbacks)
    {
        std::printf("connections=%u mixed=%u callback=%u us=%.3f\n", connection_count,
            static_cast<uint32_t>(mixed), static_cast<uint32_t>(with_callback), elapsed_us / iterations);
    }
    else
        std::printf("connections=%u mixed=%u us=%.3f\n",
            connection_count, static_cast<uint32_t>(mixed), elapsed_us / iterations);
    return (0);
}

static int32_t measure_queued_callbacks()
{
    constexpr uint32_t RUNS = 512U;
    constexpr uint32_t CONNECTIONS = 8U;
    std::chrono::steady_clock::duration elapsed{};
    uint32_t run = 0U;
    while (run < RUNS)
    {
        networking_test_idle_datagram_io io;
        networking_message_transport_config configuration;
        configuration.enable_encryption = FT_FALSE;
        configuration.enable_authenticated_handshake = FT_FALSE;
        configuration.enable_thread_safety = FT_TRUE;
        networking_message_transport transport;
        networking_message_connection connections[CONNECTIONS];
        networking_message_endpoint endpoint;
        networking_test_prepare_endpoint(endpoint);
        uint64_t callbacks = 0U;
        if (transport.initialize(configuration, io) != FT_ERR_SUCCESS
            || transport.set_event_callback(count_event, &callbacks) != FT_ERR_SUCCESS)
            return (1);
        uint32_t index = 0U;
        while (index < CONNECTIONS)
        {
            if (transport.open_connection(endpoint, connections[index]) != FT_ERR_SUCCESS)
                return (2);
            ++index;
        }
        if (callbacks != 0U)
            return (3);
        const auto start = std::chrono::steady_clock::now();
        const int32_t result = transport.poll();
        elapsed += std::chrono::steady_clock::now() - start;
        if (result != FT_ERR_SUCCESS || callbacks != CONNECTIONS)
            return (4);
        ++run;
    }
    const double microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::printf("callbacks=queued count=%u us=%.3f\n", CONNECTIONS, microseconds / RUNS);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--callbacks") == 0)
    {
        if (measure_poll(0U, FT_FALSE, FT_FALSE, FT_TRUE) != 0
            || measure_poll(8U, FT_FALSE, FT_FALSE, FT_TRUE) != 0
            || measure_poll(0U, FT_FALSE, FT_TRUE, FT_TRUE) != 0
            || measure_poll(8U, FT_FALSE, FT_TRUE, FT_TRUE) != 0
            || measure_queued_callbacks() != 0)
            return (1);
        return (0);
    }
    if (argument_count != 1)
        return (1);
    if (measure_poll(0U, FT_FALSE, FT_FALSE) != 0 || measure_poll(8U, FT_FALSE, FT_FALSE) != 0
        || measure_poll(512U, FT_FALSE, FT_FALSE) != 0 || measure_poll(512U, FT_TRUE, FT_FALSE) != 0)
        return (1);
    return (0);
}
