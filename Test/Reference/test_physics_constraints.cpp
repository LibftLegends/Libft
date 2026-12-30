#include "../../Modules/Physics/Constraint/constraint.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    int32_t sample = 0;
    while (++sample <= 4096)
    {
        ft_rigid_body first;
        ft_rigid_body second;
        first.mass = 1 + sample % 13;
        second.mass = 1 + sample % 23;
        first.velocity = {2, -3, 5};
        second.velocity = {-8, 1, 0};
        second.shape.center = {static_cast<double>(sample % 7), 3, static_cast<double>(sample % 11)};
        const double center = second.shape.center.x * second.mass;
        const double momentum = 2 * first.mass - 8 * second.mass;
        if (physics_constrain_pair(first, second, {FT_DISTANCE_JOINT, 6}) != FT_ERR_SUCCESS)
            return (1);
        const double horizontal = second.shape.center.x - first.shape.center.x;
        const double vertical = second.shape.center.y - first.shape.center.y;
        const double depth = second.shape.center.z - first.shape.center.z;
        const double radial = horizontal * (second.velocity.x - first.velocity.x)
            + vertical * (second.velocity.y - first.velocity.y)
            + depth * (second.velocity.z - first.velocity.z);
        if (std::abs(horizontal * horizontal + vertical * vertical + depth * depth - 36) > 1e-10
            || std::abs(first.shape.center.x * first.mass + second.shape.center.x * second.mass - center) > 1e-10
            || std::abs(first.velocity.x * first.mass + second.velocity.x * second.mass - momentum) > 1e-10
            || std::abs(radial) > 1e-10)
            return (2);
    }
    std::puts("4096 distance, momentum and radial velocity checks passed.");
    return (0);
}
