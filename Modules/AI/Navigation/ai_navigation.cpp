#include "navigation.hpp"
#include <cmath>

static int32_t validate_route(const ft_navigation &agent, const ft_physics_vector *route,
    ft_size_t count, const geometry_aabb3 *walls, ft_size_t wall_count) noexcept
{
    if (!route && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_physics_vector) || agent.next > count)
        return (FT_ERR_OUT_OF_RANGE);
    ft_physics_contact contact;
    return (physics_sweep_box(agent.body, {}, walls, wall_count, contact));
}

static int32_t segment(ft_physics_vector start, ft_physics_vector end,
    ft_physics_vector &delta, double &length) noexcept
{
    if (!std::isfinite(end.x) || !std::isfinite(end.y) || !std::isfinite(end.z))
        return (FT_ERR_INVALID_ARGUMENT);
    delta = {end.x - start.x, end.y - start.y, end.z - start.z};
    length = std::hypot(delta.x, delta.y, delta.z);
    if (!std::isfinite(length))
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

int32_t ai_navigation_step(ft_navigation &agent, const ft_physics_vector *route,
    ft_size_t count, double distance, const geometry_aabb3 *walls, ft_size_t wall_count) noexcept
{
    if (!std::isfinite(distance) || distance < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = validate_route(agent, route, count, walls, wall_count);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_navigation moving = agent;
    moving.blocked = FT_FALSE;
    while (moving.next < count)
    {
        ft_physics_vector delta;
        double length;
        status = segment(moving.body.center, route[moving.next], delta, length);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (length <= 0.0)
        {
            ++moving.next;
            continue ;
        }
        if (distance <= 0.0)
            break ;
        if (length > distance)
            delta = {delta.x / length * distance, delta.y / length * distance,
                delta.z / length * distance};
        ft_physics_contact hit;
        status = physics_sweep_box(moving.body, delta, walls, wall_count, hit);
        if (status != FT_ERR_SUCCESS)
            return (status);
        moving.body.center = hit.center;
        if (hit.fraction < 1.0)
        {
            moving.blocked = FT_TRUE;
            break ;
        }
        if (length > distance)
            break ;
        moving.body.center = route[moving.next++];
        distance -= length;
    }
    agent = moving;
    return (FT_ERR_SUCCESS);
}

int32_t ai_navigation_shortcut(ft_navigation &agent, const ft_physics_vector *route,
    ft_size_t count, const geometry_aabb3 *walls, ft_size_t wall_count) noexcept
{
    int32_t status = validate_route(agent, route, count, walls, wall_count);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = count;
    while (index > agent.next)
    {
        ft_physics_vector delta;
        double length;
        status = segment(agent.body.center, route[--index], delta, length);
        if (status != FT_ERR_SUCCESS)
            return (status);
        ft_physics_contact hit;
        status = physics_sweep_box(agent.body, delta, walls, wall_count, hit);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (hit.fraction >= 1.0)
        {
            agent.next = index;
            agent.blocked = FT_FALSE;
            return (FT_ERR_SUCCESS);
        }
    }
    agent.blocked = agent.next < count;
    return (FT_ERR_SUCCESS);
}
