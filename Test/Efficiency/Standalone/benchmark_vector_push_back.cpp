#include "../../../Modules/Template/vector.hpp"
#include <chrono>
#include <cstdio>

template <ft_bool MOVE_ELEMENT>
static int32_t measure_push(const char *fixture, ft_bool reserve_capacity)
{
    constexpr uint32_t PASSES = 160U;
    constexpr uint32_t COUNT = 4096U;
    uint64_t input[COUNT];
    uint32_t index = 0U;
    while (index < COUNT)
    {
        input[index] = index + 1U;
        ++index;
    }
    std::chrono::steady_clock::duration elapsed{};
    uint32_t pass = 0U;
    while (pass < PASSES)
    {
        ft_vector<uint64_t> values;
        if (values.initialize() != FT_ERR_SUCCESS)
            return (1);
        if (reserve_capacity)
        {
            values.reserve(COUNT);
            if (values.get_error() != FT_ERR_SUCCESS)
                return (1);
        }
        const auto started = std::chrono::steady_clock::now();
        index = 0U;
        while (index < COUNT)
        {
            int32_t status;
            if constexpr (MOVE_ELEMENT)
                status = values.push_back(ft_move(input[index]));
            else
                status = values.push_back(input[index]);
            if (status != FT_ERR_SUCCESS)
                return (1);
            ++index;
        }
        elapsed += std::chrono::steady_clock::now() - started;
        if (values.size() != COUNT || ft_memcmp(values.begin(), input, sizeof(input)) != 0)
            return (1);
        ++pass;
    }
    const double time = std::chrono::duration<double, std::nano>(elapsed).count();
    std::printf("%s ns=%.3f\n", fixture, time / (PASSES * COUNT));
    return (0);
}

int main()
{
    if (measure_push<FT_FALSE>("copy-reserved", FT_TRUE) != 0
        || measure_push<FT_TRUE>("move-reserved", FT_TRUE) != 0
        || measure_push<FT_FALSE>("copy-growing", FT_FALSE) != 0)
        return (1);
    return (measure_push<FT_TRUE>("move-growing", FT_FALSE));
}
