#include "rigid_body.hpp"
#include <algorithm>
#include <cmath>

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

ft_bool physics_body_valid(const ft_rigid_body &body) noexcept
{
    const ft_physics_vector size = body.shape.half_extent;

    return (finite_vector(body.shape.center) && finite_vector(size)
        && size.x > 0.0 && size.y > 0.0 && size.z > 0.0
        && finite_vector(body.velocity) && finite_vector(body.force)
        && std::isfinite(body.mass) && body.mass > 0.0
        && body.restitution >= 0.0 && body.restitution <= 1.0);
}

int32_t physics_apply_force(ft_rigid_body &body, ft_physics_vector force) noexcept
{
    if (!physics_body_valid(body) || !finite_vector(force))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector sum = {body.force.x + force.x, body.force.y + force.y,
        body.force.z + force.z};

    if (!finite_vector(sum))
        return (FT_ERR_OUT_OF_RANGE);
    body.force = sum;
    return (FT_ERR_SUCCESS);
}

int32_t physics_apply_impulse(ft_rigid_body &body, ft_physics_vector impulse) noexcept
{
    if (!physics_body_valid(body) || !finite_vector(impulse))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector velocity = {body.velocity.x + impulse.x / body.mass,
        body.velocity.y + impulse.y / body.mass, body.velocity.z + impulse.z / body.mass};

    if (!finite_vector(velocity))
        return (FT_ERR_OUT_OF_RANGE);
    body.velocity = velocity;
    return (FT_ERR_SUCCESS);
}

static void reflect(double normal, double restitution, double &speed) noexcept
{
    if (std::abs(normal) > 0.0)
        speed *= -restitution;
    return ;
}

int32_t physics_integrate_velocity(ft_rigid_body &body, double seconds,
    ft_physics_vector gravity) noexcept
{
    if (!physics_body_valid(body) || !std::isfinite(seconds) || seconds <= 0.0 || !finite_vector(gravity))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_physics_vector velocity = {
        std::fma(gravity.x + body.force.x / body.mass, seconds, body.velocity.x),
        std::fma(gravity.y + body.force.y / body.mass, seconds, body.velocity.y),
        std::fma(gravity.z + body.force.z / body.mass, seconds, body.velocity.z)};

    if (!finite_vector(velocity))
        return (FT_ERR_OUT_OF_RANGE);
    body.velocity = velocity;
    body.force = {};
    return (FT_ERR_SUCCESS);
}

int32_t physics_step_body(ft_rigid_body &body, double seconds, ft_physics_vector gravity,
    const geometry_aabb3 *obstacles, ft_size_t count) noexcept
{
    ft_rigid_body next = body;
    const int32_t result = physics_integrate_velocity(next, seconds, gravity);
    if (result != FT_ERR_SUCCESS)
        return (result);
    ft_physics_body shape = body.shape;
    ft_physics_vector velocity = next.velocity;
    uint32_t sweeps = 0U;
    while (seconds > 0.0)
    {
        if (++sweeps > 16U)
            return (FT_ERR_OUT_OF_RANGE);
        const ft_physics_vector delta = {velocity.x * seconds, velocity.y * seconds, velocity.z * seconds};
        if (!finite_vector(delta))
            return (FT_ERR_OUT_OF_RANGE);
        ft_physics_contact hit;
        const int32_t status = physics_sweep_box(shape, delta, obstacles, count, hit);

        if (status != FT_ERR_SUCCESS)
            return (status);
        shape.center = hit.center;
        reflect(hit.normal.x, body.restitution, velocity.x);
        reflect(hit.normal.y, body.restitution, velocity.y);
        reflect(hit.normal.z, body.restitution, velocity.z);
        seconds *= 1.0 - hit.fraction;
    }
    body.shape = shape;
    body.velocity = velocity;
    body.force = {};
    return (FT_ERR_SUCCESS);
}

// The caller supplies a contact normal pointing from first to second.
// Scale masses before summing to avoid overflow for two heavy bodies.
int32_t physics_resolve_contact(ft_rigid_body &first, ft_rigid_body &second,
    ft_physics_vector normal) noexcept
{
    if (&first == &second || !physics_body_valid(first) || !physics_body_valid(second) || !finite_vector(normal))
        return (FT_ERR_INVALID_ARGUMENT);
    const double length = std::hypot(normal.x, normal.y, normal.z);
    if (length <= 0.0 || !std::isfinite(length))
        return (FT_ERR_INVALID_ARGUMENT);
    normal = {normal.x / length, normal.y / length, normal.z / length};
    const ft_physics_vector a = first.velocity;
    const ft_physics_vector b = second.velocity;
    const double speed = (a.x - b.x) * normal.x + (a.y - b.y) * normal.y + (a.z - b.z) * normal.z;

    if (!std::isfinite(speed))
        return (FT_ERR_OUT_OF_RANGE);
    if (speed <= 0.0)
        return (FT_ERR_SUCCESS);
    const double scale = std::max(first.mass, second.mass);
    const double left = first.mass / scale;
    const double right = second.mass / scale;
    const double change = speed * (1.0 + std::min(first.restitution, second.restitution)) / (left + right);
    const double da = change * right;
    const double db = change * left;
    const ft_physics_vector next_a = {a.x - da * normal.x, a.y - da * normal.y, a.z - da * normal.z};
    const ft_physics_vector next_b = {b.x + db * normal.x, b.y + db * normal.y, b.z + db * normal.z};

    if (!finite_vector(next_a) || !finite_vector(next_b))
        return (FT_ERR_OUT_OF_RANGE);
    first.velocity = next_a;
    second.velocity = next_b;
    return (FT_ERR_SUCCESS);
}
