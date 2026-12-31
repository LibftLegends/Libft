#include "../../Modules/AI/Perception/perception.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const ft_ai_sensor sensor = {{}, {3, 0, 0}, 16, 0.6};
    ft_ai_target target = {1U, {}};
    ft_ai_observation hit = {};
    int32_t horizontal = -20;
    while (horizontal <= 20)
    {
        int32_t depth = -20;
        while (depth <= 20)
        {
            target.position = {static_cast<double>(horizontal), 0, static_cast<double>(depth)};
            const int32_t squared = horizontal * horizontal + depth * depth;
            const ft_bool expected = horizontal >= 0 && squared <= 256
                && 25 * horizontal * horizontal >= 9 * squared;
            const int32_t status = ai_perceive(sensor, 1U, &target, 1U, nullptr, 0U, hit);
            if (expected && (status != FT_ERR_SUCCESS || std::abs(hit.distance * hit.distance - squared) > 1e-10))
                return (1);
            if (!expected && status != FT_ERR_NOT_FOUND)
                return (2);
            ++depth;
        }
        ++horizontal;
    }
    std::puts("1681 integer cone and range checks passed.");
    return (0);
}
