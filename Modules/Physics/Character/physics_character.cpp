#include "character.hpp"
#include <cmath>

static double slide_axis(double sign, double &normal, double &target, double center) noexcept
{
    if (std::abs(sign) > 0.0)
    {
        normal = sign;
        target = center;
    }
    return (target - center);
}

int32_t physics_move_character(const ft_physics_body &body, ft_physics_vector displacement,
    const geometry_aabb3 *obstacles, ft_size_t count, ft_character_motion &output) noexcept
{
    ft_physics_vector target = {body.center.x + displacement.x,
        body.center.y + displacement.y, body.center.z + displacement.z};
    ft_physics_body moving = body;
    ft_physics_vector normal = {};
    uint32_t pass = 0U;

    // Each blocking sweep removes at least one remaining axis.
    while (pass < 3U)
    {
        ft_physics_contact hit;
        const int32_t status = physics_sweep_box(moving, displacement, obstacles, count, hit);

        if (status != FT_ERR_SUCCESS)
            return (status);
        moving.center = hit.center;
        displacement.x = slide_axis(hit.normal.x, normal.x, target.x, moving.center.x);
        displacement.y = slide_axis(hit.normal.y, normal.y, target.y, moving.center.y);
        displacement.z = slide_axis(hit.normal.z, normal.z, target.z, moving.center.z);
        if (hit.fraction >= 1.0 || (std::abs(displacement.x) <= 0.0
                && std::abs(displacement.y) <= 0.0 && std::abs(displacement.z) <= 0.0))
            break ;
        ++pass;
    }
    output = {target, normal};
    return (FT_ERR_SUCCESS);
}
