#include "../../Modules/Physics/Raycast/raycast.hpp"
#include "../../Modules/Physics/RigidBody/rigid_body.hpp"
#include <cmath>
#include <cstdio>

static ft_bool wall(geometry_aabb3 &box, double low, double high) noexcept
{
    return (box.minimum.initialize(low, -3.0, -3.0) == FT_ERR_SUCCESS
        && box.maximum.initialize(high, 3.0, 3.0) == FT_ERR_SUCCESS);
}

// All nonzero direction components divide twelve, so a first face crossing is
// represented exactly on this integer grid.
static ft_bool sample(int32_t x, int32_t y, int32_t z, const geometry_aabb3 *walls) noexcept
{
    int32_t tick = 0;
    while (tick <= 120)
    {
        const int32_t distance = std::abs(x * tick);
        if (distance >= 54 && distance <= 66 && std::abs(y * tick) <= 36
            && std::abs(z * tick) <= 36)
            break ;
        ++tick;
    }
    const ft_physics_vector direction = {static_cast<double>(x), static_cast<double>(y),
        static_cast<double>(z)};
    const ft_physics_vector target = {10 * direction.x, 10 * direction.y, 10 * direction.z};
    ft_bool visible = FT_FALSE;
    if (physics_visible({}, target, walls, 2U, visible) != FT_ERR_SUCCESS
        || visible != (tick > 120))
        return (FT_FALSE);
    const double length = std::sqrt(static_cast<double>(x * x + y * y + z * z));
    ft_physics_hit hit;
    const int32_t status = physics_raycast({}, direction, 10.0 * length, walls, 2U, hit);
    if (tick > 120)
        return (status == FT_ERR_NOT_FOUND);
    return (status == FT_ERR_SUCCESS && hit.index == static_cast<ft_size_t>(x < 0)
        && std::abs(hit.distance - tick * length / 12.0) < 1e-10
        && std::abs(hit.point.x - x * tick / 12.0) < 1e-10);
}

int main()
{
    geometry_aabb3 walls[2];

    if (!wall(walls[0], 4.5, 5.5) || !wall(walls[1], -5.5, -4.5))
        return (1);
    int32_t code = 0;
    while (code < 125)
    {
        const int32_t x = code % 5 - 2;
        const int32_t y = code / 5 % 5 - 2;
        const int32_t z = code / 25 - 2;

        if ((x || y || z) && !sample(x, y, z, walls))
            return (2);
        ++code;
    }
    ft_rigid_body body;
    body.restitution = 1.0;
    body.velocity.x = 13.0;
    uint32_t step = 0U;
    while (++step <= 10000U)
    {
        const double phase = static_cast<double>((32U + step * 13U) % 128U) / 8.0;
        const double expected = 4.0 - std::abs(phase - 8.0);
        if (physics_step_body(body, 0.125, {}, walls, 2U) != FT_ERR_SUCCESS
            || std::abs(body.shape.center.x - expected) > 1e-9
            || std::abs(std::abs(body.velocity.x) - 13.0) > 1e-9)
            return (3);
    }
    // Recycle a caller-owned obstacle and query again using the same array.
    ft_physics_hit hit = {};
    if (walls[0].minimum.destroy() != FT_ERR_SUCCESS || walls[0].maximum.destroy() != FT_ERR_SUCCESS
        || !wall(walls[0], 1.5, 2.5)
        || physics_raycast({}, {1, 0, 0}, 2.0, walls, 2U, hit) != FT_ERR_SUCCESS
        || hit.index != 0U || std::abs(hit.distance - 1.5) > 1e-10)
        return (4);
    body = {};
    if (physics_apply_impulse(body, {5, 0, 0}) != FT_ERR_SUCCESS
        || physics_step_body(body, 1.0, {}, walls, 2U) != FT_ERR_SUCCESS
        || std::abs(body.shape.center.x - 1.0) > 1e-10 || std::abs(body.velocity.x) > 1e-10)
        return (5);
    std::puts("124 directions, 10000 elastic steps and obstacle reuse passed.");
    return (0);
}
