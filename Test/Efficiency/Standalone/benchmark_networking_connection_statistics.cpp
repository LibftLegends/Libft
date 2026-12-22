#include "../../Test/networking_test_support.hpp"
#include <chrono>
#include <cstdio>

class statistics_datagram_io : public networking_test_memory_datagram_io
{
    private:
        ft_bool _use_real_clock;

    public:
        statistics_datagram_io() noexcept;
        ~statistics_datagram_io() noexcept override;
        void enable_real_clock() noexcept;
        uint64_t now_milliseconds() const noexcept override;
};

statistics_datagram_io::statistics_datagram_io() noexcept : _use_real_clock(FT_FALSE)
{
    return ;
}

statistics_datagram_io::~statistics_datagram_io() noexcept
{
    return ;
}

void statistics_datagram_io::enable_real_clock() noexcept
{
    this->_use_real_clock = FT_TRUE;
    return ;
}

uint64_t statistics_datagram_io::now_milliseconds() const noexcept
{
    uint64_t milliseconds = networking_test_memory_datagram_io::now_milliseconds();

    if (this->_use_real_clock)
        milliseconds += static_cast<uint64_t>(std::chrono::duration_cast<
            std::chrono::milliseconds>(std::chrono::steady_clock::now()
                .time_since_epoch()).count());
    return (milliseconds);
}

static int32_t measure_statistics(uint32_t active_lanes, ft_bool real_clock)
{
    constexpr uint32_t ITERATIONS = 262144U;
    constexpr uint64_t ELAPSED_MILLISECONDS = 25U;
    statistics_datagram_io sender_io;
    networking_test_memory_datagram_io receiver_io;
    networking_message_transport_config configuration;
    networking_message_transport transport;
    networking_message_connection connection;
    networking_message_endpoint endpoint;
    networking_message_statistics statistics;
    uint64_t expected_rate = 0U;
    uint64_t rate_total = 0U;

    sender_io.connect(receiver_io);
    sender_io.advance(100U);
    if (real_clock)
        sender_io.enable_real_clock();
    configuration.enable_encryption = FT_FALSE;
    configuration.enable_authenticated_handshake = FT_FALSE;
    configuration.enable_thread_safety = FT_TRUE;
    networking_test_prepare_endpoint(endpoint);
    if (transport.initialize(configuration, sender_io) != FT_ERR_SUCCESS
        || transport.open_connection(endpoint, connection) != FT_ERR_SUCCESS)
        return (1);
    uint32_t lane = 1U;
    while (lane <= active_lanes)
    {
        uint8_t payload[64] = {0U};
        networking_message_send_options options;

        options.delivery = networking_message_delivery::UNRELIABLE;
        options.lane = static_cast<uint8_t>(lane);
        if (connection.send_message(payload, sizeof(payload), options) != FT_ERR_SUCCESS)
            return (2);
        if (transport.poll() != FT_ERR_SUCCESS)
            return (3);
        ++lane;
    }
    if (active_lanes != 0U)
        sender_io.advance(ELAPSED_MILLISECONDS);
    if (connection.get_statistics(statistics) != FT_ERR_SUCCESS)
        return (4);
    lane = 1U;
    while (lane < 4U)
    {
        const uint64_t sent_bytes = statistics.lane_sent_bytes_window[lane];
        if ((lane <= active_lanes && sent_bytes < 64U)
            || (lane > active_lanes && sent_bytes != 0U))
            return (5);
        expected_rate += sent_bytes * 1000U / ELAPSED_MILLISECONDS;
        ++lane;
    }
    uint32_t iteration = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        if (connection.get_statistics(statistics) != FT_ERR_SUCCESS
            || statistics.queue_depth != 0U)
            return (6);
        rate_total += statistics.lane_rate_bytes_per_second[1]
            + statistics.lane_rate_bytes_per_second[2]
            + statistics.lane_rate_bytes_per_second[3];
        ++iteration;
    }
    const double elapsed_ns = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    if ((!real_clock && rate_total != expected_rate * ITERATIONS)
        || (active_lanes != 0U && rate_total == 0U)
        || rate_total > expected_rate * ITERATIONS)
        return (7);
    std::printf("active_lanes=%u real_clock=%u ns=%.3f\n", active_lanes,
        static_cast<uint32_t>(real_clock), elapsed_ns / ITERATIONS);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--active") == 0)
        return (measure_statistics(3U, FT_TRUE));
    if (argument_count != 1 || measure_statistics(0U, FT_TRUE) != 0
        || measure_statistics(1U, FT_FALSE) != 0
        || measure_statistics(1U, FT_TRUE) != 0
        || measure_statistics(3U, FT_TRUE) != 0)
        return (1);
    return (0);
}
