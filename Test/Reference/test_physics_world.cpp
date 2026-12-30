#include "../../Modules/Physics/World/world.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    int32_t sample = 0;
    while (++sample <= 4096)
    {
        ft_rigid_body bodies[2];
        ft_rigid_body scratch[2];
        ft_physics_world world = {bodies, 2U};
        const double left = 1 + sample % 17;
        const double right = 1 + sample % 11;
        const double speed = 5 + sample % 31;
        const double bounce = (sample % 5) * 0.25;
        bodies[0].mass = left;
        bodies[1].mass = right;
        bodies[0].velocity.x = speed;
        bodies[1].shape.center.x = 5;
        bodies[0].restitution = bounce;
        bodies[1].restitution = 1.0;
        if (physics_world_step(world, 1.0, scratch, 2U) != FT_ERR_SUCCESS)
        {
            std::printf("Step failed at sample %d\n", sample);
            return (1);
        }
        const double momentum = left * speed;
        const double first = (momentum - bounce * right * speed) / (left + right);
        const double second = (momentum + bounce * left * speed) / (left + right);
        const double remaining = 1.0 - 4.0 / speed;
        if (std::abs(bodies[0].velocity.x - first) > 1e-10
            || std::abs(bodies[1].velocity.x - second) > 1e-10
            || std::abs(bodies[0].shape.center.x - 4.0 - remaining * first) > 1e-10
            || std::abs(bodies[1].shape.center.x - 5.0 - remaining * second) > 1e-10)
            return (2);
    }
    std::puts("4096 two-body time-of-impact comparisons passed.");
    return (0);
}
