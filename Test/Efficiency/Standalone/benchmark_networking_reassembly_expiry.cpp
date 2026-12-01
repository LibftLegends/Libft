#include "../../Test/networking_message_fragmentation_test_support.hpp"
#include <chrono>
#include <cstdio>

static int32_t measure(uint32_t records, ft_bool expire)
{
    constexpr uint32_t RUNS = 32U;
    constexpr uint64_t TIMEOUT_MILLISECONDS = 50U;
    constexpr uint8_t PAYLOAD[] = {1U, 2U, 3U, 4U};
    std::chrono::steady_clock::duration elapsed{};
    uint32_t run_count = RUNS;
    if (records == 0U)
        run_count = 512U;
    uint32_t run = 0U;
    while (run < run_count)
    {
        networking_fragmentation_test_io io;
        networking_message_transport_config configuration;
        networking_message_transport transport;
        networking_message_endpoint source;
        networking_message_statistics statistics;
        networking_test_prepare_endpoint(source);
        configuration.enable_encryption = FT_FALSE;
        configuration.enable_authenticated_handshake = FT_FALSE;
        configuration.idle_timeout_milliseconds = TIMEOUT_MILLISECONDS;
        configuration.maximum_message_size = 16U;
        if (records != 0U)
            configuration.maximum_reassembly_messages = records;
        configuration.maximum_events = records + 16U;
        if (transport.initialize(configuration, io) != FT_ERR_SUCCESS
            || transport.listen(source) != FT_ERR_SUCCESS)
            return (1);
        uint8_t packet[128];
        uint32_t index = 0U;
        while (index < records)
        {
            const ft_size_t packet_size = networking_fragmentation_make_packet(packet,
                index + 1U, index + 1U, 8U, 0U, 2U, PAYLOAD, sizeof(PAYLOAD));
            if (transport.process_datagram(source, packet, packet_size) != FT_ERR_SUCCESS)
                return (2);
            ++index;
        }
        io.advance(TIMEOUT_MILLISECONDS / 2U);
        const ft_size_t packet_size = networking_fragmentation_make_packet(packet,
            records + 1U, records + 1U, sizeof(PAYLOAD), 0U, 1U, PAYLOAD, sizeof(PAYLOAD));
        if (transport.process_datagram(source, packet, packet_size) != FT_ERR_SUCCESS)
            return (3);
        if (transport.poll() != FT_ERR_SUCCESS)
            return (4);
        if (expire)
            io.advance(TIMEOUT_MILLISECONDS / 2U);
        const auto start = std::chrono::steady_clock::now();
        const int32_t result = transport.poll();
        elapsed += std::chrono::steady_clock::now() - start;
        if (result != FT_ERR_SUCCESS || transport.get_statistics(77U, statistics) != FT_ERR_SUCCESS)
            return (5);
        if (expire && (statistics.reassembly_messages != 0U || statistics.fragments_dropped != records
                || statistics.reassembly_bytes != 0U))
            return (6);
        if (!expire && (statistics.reassembly_messages != records || statistics.fragments_dropped != 0U
                || statistics.reassembly_bytes != static_cast<uint64_t>(records) * 8U))
            return (7);
        ++run;
    }
    const double microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::printf("records=%u expire=%u us=%.3f\n",
        records, static_cast<uint32_t>(expire), microseconds / run_count);
    return (0);
}

int main()
{
    if (measure(0U, FT_FALSE) != 0 || measure(128U, FT_FALSE) != 0
        || measure(16U, FT_TRUE) != 0 || measure(128U, FT_TRUE) != 0
        || measure(512U, FT_TRUE) != 0)
        return (1);
    return (0);
}
