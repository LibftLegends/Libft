#include "../../Modules/AI/Navigation/navigation.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const ft_physics_vector route[] = {{0, 0, 2}, {4, 0, 2}, {4, 0, 0}};
    geometry_aabb3 wall;
    ft_navigation actor = {{{}, {0.25, 0.5, 0.25}}};

    if (wall.minimum.initialize(1, -1, -1) != FT_ERR_SUCCESS
        || wall.maximum.initialize(3, 1, 1) != FT_ERR_SUCCESS)
        return (1);
    uint32_t tick = 0U;
    while (actor.next < 3U && tick < 64U)
    {
        if (ai_navigation_shortcut(actor, route, 3U, &wall, 1U) != FT_ERR_SUCCESS
            || actor.blocked || ai_navigation_step(actor, route, 3U, 0.125, &wall, 1U) != FT_ERR_SUCCESS
            || actor.blocked)
            return (2);
        ++tick;
    }
    if (actor.next != 3U || std::abs(actor.body.center.x - 4.0) > 1e-10
        || std::abs(actor.body.center.z) > 1e-10)
        return (3);
    std::puts("Reached the goal around the wall.");
    return (0);
}
