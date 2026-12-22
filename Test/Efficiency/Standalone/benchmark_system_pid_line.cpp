#include "../../../Modules/Compatebility/compatebility_internal.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    constexpr ft_size_t ITERATIONS = 500000U;
    ft_size_t index = 0;
    ft_size_t length = 0;
    ft_size_t checksum = 0;
    char buffer[32];
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (cmp_service_format_pid_line(buffer, sizeof(buffer), &length) != FT_ERR_SUCCESS
            || length < 2U || buffer[length - 1U] != '\n' || buffer[length] != '\0')
            return (1);
        checksum += static_cast<unsigned char>(buffer[index % (length - 1U)]);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (checksum == 0)
        return (1);
    std::printf("pid=%.3f ns\n", std::chrono::duration<double, std::nano>(elapsed).count() / ITERATIONS);
    return (0);
}
