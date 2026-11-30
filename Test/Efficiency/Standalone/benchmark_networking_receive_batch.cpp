#include "../../Test/networking_message_fragmentation_test_support.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>

static int32_t measure_acknowledgments(uint32_t packet_step)
{
    constexpr uint32_t ITERATIONS = 2048U;
    networking_test_memory_datagram_io incoming;
    networking_test_memory_datagram_io outgoing;
    incoming.connect(outgoing);
    networking_message_transport_config configuration;
    configuration.enable_encryption = FT_FALSE;
    networking_message_transport transport;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    if (transport.initialize(configuration, incoming) != FT_ERR_SUCCESS
        || transport.listen(endpoint) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    double elapsed_us = 0.0;
    ft_size_t allocations = 0U;
    uint32_t index = 0U;
    while (index < ITERATIONS)
    {
        const uint8_t payload = static_cast<uint8_t>(index);
        uint8_t datagram[128];
        const ft_size_t size = networking_fragmentation_make_packet(datagram, index + 1U,
            index * packet_step + 1U, 1U, 0U, 1U, &payload, 1U);
        if (transport.process_datagram(endpoint, datagram, size) != FT_ERR_SUCCESS)
            return (1);
        ft_size_t before = 0U;
        ft_size_t after = 0U;
        if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
            return (1);
        const auto start = std::chrono::steady_clock::now();
        const int32_t status = transport.poll();
        elapsed_us += std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start).count();
        if (status != FT_ERR_SUCCESS || cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
            return (1);
        allocations += after - before;
        networking_message_endpoint source;
        ft_size_t received = 0U;
        int32_t outgoing_result = outgoing.receive_datagram(source, datagram, sizeof(datagram), &received);
        if (outgoing_result == FT_ERR_SUCCESS && received == 36U && datagram[2] == 9U)
            outgoing_result = outgoing.receive_datagram(source, datagram, sizeof(datagram), &received);
        if (outgoing_result != FT_ERR_SUCCESS || received != 53U || datagram[2] != 2U)
        {
            std::fprintf(stderr, "packet %u ACK status %d, size %" FT_PRIu64 ", type %u\n",
                index, outgoing_result, received, static_cast<uint32_t>(datagram[2]));
            return (1);
        }
        ft_size_t offset = 0U;
        while (offset < received)
            checksum = checksum * 31U + datagram[offset++];
        networking_received_message message;
        if (transport.receive_message(message) != FT_ERR_SUCCESS || message.payload.size() != 1U
            || message.payload[0] != payload)
            return (1);
        ++index;
    }
    std::printf("ack stride=%u time=%.3f us allocations=%.3f checksum=%" FT_PRIu64 "\n",
        packet_step, elapsed_us / ITERATIONS, static_cast<double>(allocations) / ITERATIONS,
        checksum);
    return (0);
}

static int32_t measure_close_packets(const char *debug_text)
{
    constexpr uint32_t ITERATIONS = 512U;
    const ft_size_t text_length = ft_strlen_size_t(debug_text);
    uint64_t checksum = 0U;
    double elapsed_us = 0.0;
    uint32_t index = 0U;
    while (index < ITERATIONS)
    {
        networking_test_memory_datagram_io incoming;
        networking_test_memory_datagram_io outgoing;
        incoming.connect(outgoing);
        networking_message_transport_config configuration;
        configuration.enable_encryption = FT_FALSE;
        configuration.enable_authenticated_handshake = FT_FALSE;
        networking_message_transport transport;
        networking_message_endpoint endpoint;
        networking_message_connection connection;
        networking_test_prepare_endpoint(endpoint);
        if (transport.initialize(configuration, incoming) != FT_ERR_SUCCESS
            || transport.open_connection(endpoint, connection) != FT_ERR_SUCCESS)
            return (1);
        const auto start = std::chrono::steady_clock::now();
        const int32_t status = connection.close(networking_message_close_reason::APPLICATION,
            debug_text);
        elapsed_us += std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start).count();
        if (status != FT_ERR_SUCCESS)
            return (1);
        uint8_t datagram[128];
        ft_size_t received = 0U;
        if (outgoing.receive_datagram(endpoint, datagram, sizeof(datagram), &received)
                != FT_ERR_SUCCESS || received != 31U + text_length || datagram[2] != 3U
            || datagram[30] != text_length || ft_memcmp(datagram + 31U, debug_text, text_length) != 0)
            return (1);
        ft_size_t offset = 0U;
        while (offset < received)
            checksum = checksum * 31U + datagram[offset++];
        ++index;
    }
    std::printf("close bytes=%" FT_PRIu64 " time=%.3f us checksum=%" FT_PRIu64 "\n",
        text_length, elapsed_us / ITERATIONS, checksum);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--ack") == 0)
    {
        if (measure_acknowledgments(1U) != 0)
            return (1);
        return (measure_acknowledgments(2U));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--close") == 0)
    {
        if (measure_close_packets("") != 0)
            return (1);
        return (measure_close_packets("Client closed the session after flushing the application queue."));
    }
    constexpr ft_size_t BATCH_SIZE = 128U;
    constexpr uint32_t BATCH_COUNT = 100U;
    const ft_bool poll_input = argument_count == 2 && ft_strcmp(arguments[1], "--poll") == 0;
    if (argument_count != 1 && !poll_input)
        return (1);
    networking_fragmentation_test_io io;
    networking_test_memory_datagram_io incoming;
    networking_test_memory_datagram_io outgoing;
    networking_datagram_io *transport_io = &io;
    if (poll_input)
    {
        incoming.connect(outgoing);
        transport_io = &incoming;
    }
    networking_message_transport_config configuration;
    configuration.enable_thread_safety = FT_TRUE;
    configuration.enable_encryption = FT_FALSE;
    networking_message_transport transport;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    if (transport.initialize(configuration, *transport_io) != FT_ERR_SUCCESS
        || transport.listen(endpoint) != FT_ERR_SUCCESS)
        return (1);
    networking_received_message messages[BATCH_SIZE];
    uint64_t packet_number = 1U;
    uint32_t batch = 0U;
    double elapsed_us = 0.0;
    while (batch < BATCH_COUNT)
    {
        ft_size_t index = 0U;
        while (index < BATCH_SIZE)
        {
            const uint8_t payload = static_cast<uint8_t>(index);
            uint8_t packet[128];
            const ft_size_t size = networking_fragmentation_make_packet(packet, packet_number,
                packet_number, 1U, 0U, 1U, &payload, 1U);
            int32_t enqueue_result;
            if (poll_input)
                enqueue_result = incoming.inject_datagram(endpoint, packet, size);
            else
                enqueue_result = transport.process_datagram(endpoint, packet, size);
            if (enqueue_result != FT_ERR_SUCCESS)
                return (1);
            ++index;
            ++packet_number;
        }
        ft_size_t received_count = 0U;
        const auto start = std::chrono::steady_clock::now();
        if (poll_input)
        {
            if (transport.poll() != FT_ERR_SUCCESS)
                return (1);
            elapsed_us += std::chrono::duration<double, std::micro>(
                std::chrono::steady_clock::now() - start).count();
            networking_message_endpoint outgoing_endpoint;
            uint8_t outgoing_packet[128];
            ft_size_t outgoing_size;
            int32_t outgoing_result;
            do
            {
                outgoing_result = outgoing.receive_datagram(outgoing_endpoint,
                    outgoing_packet, sizeof(outgoing_packet), &outgoing_size);
            }
            while (outgoing_result == FT_ERR_SUCCESS);
            if (outgoing_result != FT_ERR_EMPTY)
                return (1);
        }
        const int32_t result = transport.receive_messages(messages, BATCH_SIZE, received_count);
        if (!poll_input)
            elapsed_us += std::chrono::duration<double, std::micro>(
                std::chrono::steady_clock::now() - start).count();
        if (result != FT_ERR_SUCCESS || received_count != BATCH_SIZE)
            return (1);
        index = 0U;
        while (index < BATCH_SIZE)
        {
            if (messages[index].payload.size() != 1U || messages[index].payload[0] != index)
                return (1);
            ++index;
        }
        ++batch;
    }
    std::printf("%.3f us per batch, %.3f us per message (%u batches of %" FT_PRIu64 " messages)\n",
        elapsed_us / BATCH_COUNT, elapsed_us / (BATCH_COUNT * BATCH_SIZE), BATCH_COUNT, BATCH_SIZE);
    return (0);
}
