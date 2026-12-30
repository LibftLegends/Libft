#include "world.hpp"
#include <algorithm>
#include <cmath>

struct world_event
{
    ft_size_t first;
    ft_size_t second;
    ft_physics_contact contact;
};

static int32_t apply_joints(const ft_physics_world &world, ft_rigid_body *bodies,
    ft_bool springs) noexcept
{
    ft_size_t index = 0U;
    while (index < world.joint_count)
    {
        const ft_world_joint &joint = world.joints[index++];
        if (joint.first >= world.count || (joint.second != SIZE_MAX && joint.second >= world.count))
            return (FT_ERR_OUT_OF_RANGE);
        if ((joint.constraint.kind == FT_SPRING) != springs)
            continue ;
        int32_t status;
        if (joint.second == SIZE_MAX)
            status = physics_constrain_anchor(bodies[joint.first], joint.anchor, joint.constraint);
        else
            status = physics_constrain_pair(bodies[joint.first], bodies[joint.second], joint.constraint);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    return (FT_ERR_SUCCESS);
}

static ft_physics_vector travel(const ft_rigid_body &body, double seconds) noexcept
{
    return (ft_physics_vector{body.velocity.x * seconds, body.velocity.y * seconds,
        body.velocity.z * seconds});
}

static void consider(world_event &event, ft_size_t first, ft_size_t second,
    const ft_physics_contact &hit) noexcept
{
    if ((std::abs(hit.normal.x) > 0.0 || std::abs(hit.normal.y) > 0.0 || std::abs(hit.normal.z) > 0.0)
        && (event.first == SIZE_MAX || hit.fraction < event.contact.fraction))
        event = {first, second, hit};
    return ;
}

static int32_t next_event(const ft_physics_world &world, const ft_rigid_body *bodies,
    double seconds, world_event &event) noexcept
{
    event = {SIZE_MAX, SIZE_MAX, {1.0, {}, {}}};
    ft_size_t first = 0U;
    while (first < world.count)
    {
        const ft_physics_vector delta = travel(bodies[first], seconds);
        ft_physics_contact hit;
        int32_t status = physics_sweep_box(bodies[first].shape, delta, world.walls, world.wall_count, hit);
        if (status != FT_ERR_SUCCESS)
            return (status);
        consider(event, first, SIZE_MAX, hit);
        ft_size_t second = first + 1U;
        while (second < world.count)
        {
            const ft_physics_vector other = travel(bodies[second], seconds);
            const ft_physics_vector relative = {delta.x - other.x, delta.y - other.y, delta.z - other.z};
            status = physics_sweep_pair(bodies[first].shape, relative, bodies[second].shape, hit);
            if (status != FT_ERR_SUCCESS)
                return (status);
            consider(event, first, second, hit);
            ++second;
        }
        ++first;
    }
    return (FT_ERR_SUCCESS);
}

static void wall_response(double normal, double &velocity, double restitution) noexcept
{
    if (std::abs(normal) > 0.0)
        velocity *= -restitution;
    return ;
}

static int32_t respond(ft_rigid_body *bodies, const world_event &event) noexcept
{
    ft_rigid_body &first = bodies[event.first];
    const ft_physics_vector normal = event.contact.normal;
    if (event.second == SIZE_MAX)
    {
        first.shape.center = event.contact.center;
        wall_response(normal.x, first.velocity.x, first.restitution);
        wall_response(normal.y, first.velocity.y, first.restitution);
        wall_response(normal.z, first.velocity.z, first.restitution);
        return (FT_ERR_SUCCESS);
    }
    ft_rigid_body &second = bodies[event.second];
    const ft_physics_vector center = second.shape.center;
    const ft_physics_vector left = first.shape.half_extent;
    const ft_physics_vector right = second.shape.half_extent;
    int32_t status = FT_ERR_SUCCESS;
    if (std::abs(normal.x) > 0.0)
    {
        first.shape.center.x = center.x + normal.x * (left.x + right.x);
        status = physics_resolve_contact(first, second, {-normal.x, 0, 0});
    }
    if (status == FT_ERR_SUCCESS && std::abs(normal.y) > 0.0)
    {
        first.shape.center.y = center.y + normal.y * (left.y + right.y);
        status = physics_resolve_contact(first, second, {0, -normal.y, 0});
    }
    if (status == FT_ERR_SUCCESS && std::abs(normal.z) > 0.0)
    {
        first.shape.center.z = center.z + normal.z * (left.z + right.z);
        status = physics_resolve_contact(first, second, {0, 0, -normal.z});
    }
    return (status);
}

static int32_t advance(const ft_physics_world &world, ft_rigid_body *bodies,
    double seconds) noexcept
{
    ft_size_t budget = world.count * 16U + 1U;
    const double probe = std::min(seconds, 1e-8);
    while (FT_TRUE)
    {
        if (!budget--)
            return (FT_ERR_OUT_OF_RANGE);
        world_event event;
        // Resolve other approaching contacts tied at the end of the tick
        // without advancing past the boundary.
        double interval = seconds;
        if (interval <= 0.0)
            interval = probe;
        int32_t status = next_event(world, bodies, interval, event);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (seconds <= 0.0 && event.contact.fraction > 0.0)
            break ;
        const double elapsed = seconds * event.contact.fraction;
        ft_size_t index = 0U;
        while (index < world.count)
        {
            ft_rigid_body &body = bodies[index++];
            ft_physics_vector &point = body.shape.center;
            point = {std::fma(elapsed, body.velocity.x, point.x),
                std::fma(elapsed, body.velocity.y, point.y), std::fma(elapsed, body.velocity.z, point.z)};
        }
        if (event.first == SIZE_MAX)
            break ;
        status = respond(bodies, event);
        if (status != FT_ERR_SUCCESS)
            return (status);
        seconds -= elapsed;
    }
    return (FT_ERR_SUCCESS);
}

int32_t physics_world_step(ft_physics_world &world, double seconds,
    ft_rigid_body *scratch, ft_size_t capacity) noexcept
{
    if (!std::isfinite(seconds) || seconds <= 0.0 || !std::isfinite(world.gravity.x)
        || !std::isfinite(world.gravity.y) || !std::isfinite(world.gravity.z)
        || (world.count && (!world.bodies || !scratch)) || (!world.walls && world.wall_count)
        || (!world.joints && world.joint_count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (world.tick == UINT64_MAX || world.count > PTRDIFF_MAX / sizeof(ft_rigid_body)
        || world.joint_count > PTRDIFF_MAX / sizeof(ft_world_joint)
        || world.wall_count > PTRDIFF_MAX / sizeof(geometry_aabb3))
        return (FT_ERR_OUT_OF_RANGE);
    if (capacity < world.count)
        return (FT_ERR_FULL);
    if (world.count)
    {
        const uintptr_t start = reinterpret_cast<uintptr_t>(world.bodies);
        const uintptr_t buffer = reinterpret_cast<uintptr_t>(scratch);
        if (std::max(start, buffer) - std::min(start, buffer) < world.count * sizeof(ft_rigid_body))
            return (FT_ERR_INVALID_ARGUMENT);
        std::copy_n(world.bodies, world.count, scratch);
    }
    int32_t status = apply_joints(world, scratch, FT_TRUE);
    ft_size_t index = 0U;
    while (status == FT_ERR_SUCCESS && index < world.count)
        status = physics_integrate_velocity(scratch[index++], seconds, world.gravity);
    if (status == FT_ERR_SUCCESS)
        status = advance(world, scratch, seconds);
    if (status == FT_ERR_SUCCESS && world.joint_count)
    {
        status = apply_joints(world, scratch, FT_FALSE);
        world_event check;
        if (status == FT_ERR_SUCCESS)
            status = next_event(world, scratch, 0.0, check);
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (world.count)
        std::copy_n(scratch, world.count, world.bodies);
    ++world.tick;
    return (FT_ERR_SUCCESS);
}
