#include "../../../Modules/Networking/message_transport.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>

class networking_command_benchmark_io : public networking_datagram_io
{
    private:
        ft_bool _poll_only;
        std::atomic<uint32_t> _polls;

    public:
        networking_command_benchmark_io() noexcept;
        ~networking_command_benchmark_io() noexcept override;
        void set_poll_only() noexcept;
        uint32_t poll_count() const noexcept;
        int32_t send_datagram(const networking_message_endpoint &, const uint8_t *,
            ft_size_t) noexcept override;
        int32_t receive_datagram(networking_message_endpoint &, uint8_t *,
            ft_size_t, ft_size_t *received) noexcept override;
        uint64_t now_milliseconds() const noexcept override;
        int32_t wait_readable(int32_t) noexcept override;
};

networking_command_benchmark_io::networking_command_benchmark_io() noexcept
    : _poll_only(FT_FALSE), _polls(0U)
{
    return ;
}

networking_command_benchmark_io::~networking_command_benchmark_io() noexcept
{
    return ;
}

void networking_command_benchmark_io::set_poll_only() noexcept
{
    this->_poll_only = FT_TRUE;
    return ;
}

uint32_t networking_command_benchmark_io::poll_count() const noexcept
{
    return (this->_polls.load(std::memory_order_relaxed));
}

int32_t networking_command_benchmark_io::send_datagram(const networking_message_endpoint &,
    const uint8_t *, ft_size_t) noexcept
{
    return (FT_ERR_SUCCESS);
}

int32_t networking_command_benchmark_io::receive_datagram(networking_message_endpoint &,
    uint8_t *, ft_size_t, ft_size_t *received) noexcept
{
    *received = 0;
    return (FT_ERR_EMPTY);
}

uint64_t networking_command_benchmark_io::now_milliseconds() const noexcept
{
    return (0);
}

int32_t networking_command_benchmark_io::wait_readable(int32_t timeout_milliseconds) noexcept
{
    if (this->_poll_only)
    {
        this->_polls.fetch_add(1U, std::memory_order_relaxed);
        return (networking_datagram_io::wait_readable(timeout_milliseconds));
    }
    std::this_thread::yield();
    return (FT_ERR_TIMEOUT);
}

int main(int argument_count, char **arguments)
{
    constexpr uint32_t MAX_ITERATIONS = 512;
    networking_command_benchmark_io io;
    networking_udp_datagram_io udp_io;
    networking_datagram_io *adapter = &io;
    const ft_bool poll_only = argument_count == 2 && ft_strcmp(arguments[1], "--poll-only") == 0;
    const ft_bool udp = argument_count == 2 && ft_strcmp(arguments[1], "--udp") == 0;
    uint32_t iterations = MAX_ITERATIONS;
    if (udp)
    {
        SocketConfig socket_configuration;
        if (socket_configuration.initialize() != FT_ERR_SUCCESS)
            return (1);
        socket_configuration._type = SocketType::SERVER;
        socket_configuration._address_family = AF_INET;
        socket_configuration._protocol = IPPROTO_UDP;
        socket_configuration._port = 0U;
        ft_memcpy(socket_configuration._ip, "127.0.0.1", sizeof("127.0.0.1"));
        if (udp_io.initialize(socket_configuration) != FT_ERR_SUCCESS)
            return (1);
        adapter = &udp_io;
        iterations = 64U;
    }
    if (poll_only)
        io.set_poll_only();
    networking_message_transport_config config;
    config.enable_thread_safety = FT_TRUE;
    config.enable_encryption = FT_FALSE;
    networking_message_transport transport;
    if (transport.initialize(config, *adapter) != FT_ERR_SUCCESS
        || transport.start_worker() != FT_ERR_SUCCESS)
        return (1);
    if (poll_only)
    {
        const auto start = std::chrono::steady_clock::now();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        const uint32_t polls = io.poll_count();
        const auto elapsed = std::chrono::steady_clock::now() - start;
        std::printf("idle polls/ms %.3f\n",
            polls / std::chrono::duration<double, std::milli>(elapsed).count());
    }
    double elapsed[MAX_ITERATIONS];
    uint32_t iteration = 0;
    while (iteration < iterations)
    {
        const auto start = std::chrono::steady_clock::now();
        if (transport.set_event_callback(ft_nullptr, ft_nullptr) != FT_ERR_SUCCESS)
            return (2);
        elapsed[iteration] = std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start).count();
        ++iteration;
    }
    if (transport.stop_worker() != FT_ERR_SUCCESS || transport.destroy() != FT_ERR_SUCCESS)
        return (3);
    std::sort(elapsed, elapsed + iterations);
    std::printf("worker command round trip p50 %.3f us, p99 %.3f us, max %.3f us\n",
        elapsed[iterations / 2], elapsed[iterations * 99 / 100], elapsed[iterations - 1]);
    return (0);
}
