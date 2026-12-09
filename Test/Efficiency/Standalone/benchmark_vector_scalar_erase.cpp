#include "../../../Modules/Template/vector.hpp"
#include <chrono>
#include <cstdio>

static int32_t measure_erase(uint32_t count, uint32_t index)
{
    constexpr uint32_t RUNS = 4096U;
    uint64_t numbers[512];
    uint32_t value = 0U;
    while (value < count)
    {
        numbers[value] = value;
        ++value;
    }
    ft_vector<uint64_t> elements;
    if (elements.initialize() != FT_ERR_SUCCESS)
        return (1);
    std::chrono::steady_clock::duration elapsed{};
    uint32_t run = 0U;
    while (run < RUNS)
    {
        elements.clear();
        if (elements.append(numbers, count) != FT_ERR_SUCCESS)
            return (2);
        const auto start = std::chrono::steady_clock::now();
        const int32_t result = elements.erase_at(index);
        elapsed += std::chrono::steady_clock::now() - start;
        if (result != FT_ERR_SUCCESS || elements.size() != count - 1U)
            return (3);
        uint32_t check = 0U;
        while (check < count - 1U)
        {
            uint64_t expected = check;
            if (check >= index)
                ++expected;
            if (elements[check] != expected)
                return (4);
            ++check;
        }
        ++run;
    }
    const double nanoseconds = std::chrono::duration<double, std::nano>(elapsed).count();
    std::printf("count=%u index=%u ns=%.3f\n", count, index, nanoseconds / RUNS);
    return (0);
}

int main()
{
    if (measure_erase(8U, 0U) != 0 || measure_erase(8U, 7U) != 0
        || measure_erase(128U, 0U) != 0 || measure_erase(128U, 64U) != 0
        || measure_erase(512U, 0U) != 0 || measure_erase(512U, 255U) != 0
        || measure_erase(512U, 511U) != 0)
        return (1);
    return (0);
}
