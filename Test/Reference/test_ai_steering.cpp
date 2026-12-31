#include "../../Modules/AI/Steering/steering.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const ft_steering limits = {10, 4, 10};
    ft_physics_vector velocity;
    int32_t sample = 0;
    while (++sample <= 4096)
    {
        const double angle = sample * 0.03125;
        const double horizontal = std::cos(angle);
        const double vertical = std::sin(angle);
        const ft_physics_vector target = {horizontal * 20, vertical * 20, 0};
        if (ai_steer(limits, FT_STEER_SEEK, {}, {}, target, 0.5, velocity) != FT_ERR_SUCCESS
            || std::abs(velocity.x - 2 * horizontal) > 1e-10
            || std::abs(velocity.y - 2 * vertical) > 1e-10)
            return (1);
        if (ai_steer(limits, FT_STEER_FLEE, {}, velocity, target, 1, velocity) != FT_ERR_SUCCESS
            || std::abs(velocity.x + 2 * horizontal) > 1e-10
            || std::abs(velocity.y + 2 * vertical) > 1e-10)
            return (2);
    }
    std::puts("4096 seek and flee directions passed.");
    return (0);
}
