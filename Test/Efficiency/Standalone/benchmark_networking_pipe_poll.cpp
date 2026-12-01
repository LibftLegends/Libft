#include "../../../Modules/Networking/networking.hpp"

#ifdef _WIN32
# include "../../../Modules/Networking/socket_handle.hpp"
# include <chrono>
# include <cstdio>
# include <fcntl.h>
# include <io.h>
#endif

int main()
{
#ifdef _WIN32
    ft_socket_handle socket;
    if (socket.initialize() != FT_ERR_SUCCESS
        || !socket.reset(nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)))
        return (1);
    int32_t pipe_descriptors[2];
    if (_pipe(pipe_descriptors, 4096, _O_BINARY) != 0)
        return (1);
    ft_bool verified = _write(pipe_descriptors[1], "x", 1) == 1;
    constexpr uint32_t ITERATIONS = 20000;
    uint32_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (verified && index < ITERATIONS)
    {
        int32_t readable = pipe_descriptors[0];
        int32_t writable = socket.get();
        verified = nw_poll(&readable, 1, &writable, 1, 0) == 2
            && readable == pipe_descriptors[0] && writable == socket.get();
        ++index;
    }
    const double elapsed_us = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    _close(pipe_descriptors[0]);
    _close(pipe_descriptors[1]);
    if (!verified)
        return (1);
    std::printf("%.3f us per mixed pipe and socket poll\n", elapsed_us / ITERATIONS);
    return (0);
#else
    return (1);
#endif
}
