#include "../../Test/networking_message_fragmentation_test_support.hpp"
#include <chrono>
#include <cstdio>

static int32_t process_fragment(networking_message_transport &transport,
    const networking_message_endpoint &source, uint32_t message_id,
    uint64_t packet_number, uint32_t offset)
{
    uint8_t packet[128];
    const uint8_t payload[] = {static_cast<uint8_t>(message_id),
        static_cast<uint8_t>(message_id >> 8U), 3U, 4U};
    const ft_size_t packet_size = networking_fragmentation_make_packet(packet,
        message_id, packet_number, 8U, offset, 2U, payload, sizeof(payload));
    return (transport.process_datagram(source, packet, packet_size));
}

enum class fragment_completion_order : uint8_t
{
    FIFO,
    REVERSE,
    MIXED
};

static uint32_t completion_message_id(uint32_t records, uint32_t index,
    fragment_completion_order order)
{
    if (order == fragment_completion_order::REVERSE)
        return (records - index);
    if (order == fragment_completion_order::MIXED)
    {
        // An odd stride visits each ID once in the 128-record mixed fixture.
        return ((index * 73U) % records + 1U);
    }
    return (index + 1U);
}

static int32_t measure_completion(uint32_t records, fragment_completion_order order)
{
    uint32_t runs = 32U;
    if (records == 1U)
        runs = 512U;
    std::chrono::steady_clock::duration elapsed{};
    uint32_t run = 0U;
    while (run < runs)
    {
        networking_fragmentation_test_io io;
        networking_message_transport_config configuration;
        configuration.enable_encryption = FT_FALSE;
        configuration.enable_authenticated_handshake = FT_FALSE;
        configuration.maximum_message_size = 16U;
        configuration.maximum_reassembly_messages = records;
        configuration.maximum_events = records + 16U;
        networking_message_transport transport;
        networking_message_endpoint source;
        networking_test_prepare_endpoint(source);
        if (transport.initialize(configuration, io) != FT_ERR_SUCCESS
            || transport.listen(source) != FT_ERR_SUCCESS)
            return (1);
        uint32_t message_id = 1U;
        while (message_id <= records)
        {
            if (process_fragment(transport, source, message_id, message_id, 0U) != FT_ERR_SUCCESS)
                return (2);
            ++message_id;
        }
        uint32_t index = 0U;
        uint64_t packet_number = static_cast<uint64_t>(records) + 1U;
        const auto start = std::chrono::steady_clock::now();
        while (index < records)
        {
            message_id = completion_message_id(records, index, order);
            if (process_fragment(transport, source, message_id, packet_number, 4U) != FT_ERR_SUCCESS)
                return (3);
            ++index;
            ++packet_number;
        }
        elapsed += std::chrono::steady_clock::now() - start;
        networking_received_message received;
        index = 0U;
        while (index < records)
        {
            message_id = completion_message_id(records, index, order);
            const uint8_t first = static_cast<uint8_t>(message_id);
            const uint8_t second = static_cast<uint8_t>(message_id >> 8U);
            const uint8_t expected[] = {first, second, 3U, 4U, first, second, 3U, 4U};
            if (transport.receive_message(received) != FT_ERR_SUCCESS
                || received.payload.size() != sizeof(expected)
                || ft_memcmp(received.payload.begin(), expected, sizeof(expected)) != 0)
                return (4);
            ++index;
        }
        networking_message_statistics statistics;
        if (transport.receive_message(received) != FT_ERR_EMPTY
            || transport.get_statistics(77U, statistics) != FT_ERR_SUCCESS
            || statistics.reassembly_messages != 0U || statistics.reassembly_bytes != 0U)
            return (5);
        ++run;
    }
    const double microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::printf("records=%u order=%u us=%.3f\n",
        records, static_cast<uint32_t>(order), microseconds / runs);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--fifo") == 0)
    {
        if (measure_completion(1U, fragment_completion_order::FIFO) != 0)
            return (1);
        return (measure_completion(128U, fragment_completion_order::FIFO));
    }
    if (argument_count != 1)
        return (1);
    if (measure_completion(1U, fragment_completion_order::FIFO) != 0
        || measure_completion(16U, fragment_completion_order::REVERSE) != 0
        || measure_completion(128U, fragment_completion_order::FIFO) != 0
        || measure_completion(128U, fragment_completion_order::MIXED) != 0
        || measure_completion(128U, fragment_completion_order::REVERSE) != 0
        || measure_completion(512U, fragment_completion_order::REVERSE) != 0)
        return (1);
    return (0);
}
