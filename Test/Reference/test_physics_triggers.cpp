#include "../../Modules/Physics/World/world.hpp"
#include "../../Modules/Physics/Trigger/trigger.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    ft_rigid_body bodies[8];
    ft_rigid_body workspace[8];
    ft_world_joint joints[8];
    ft_physics_world world = {bodies, 8U, nullptr, 0U, joints, 8U};
    ft_physics_body boxes[8];
    ft_spatial_node nodes[8];
    ft_spatial_partition scene;
    ft_size_t ids[8];
    ft_size_t members[8];
    ft_size_t scratch[8];
    ft_trigger_event events[8];
    ft_bool previous[8] = {};
    ft_physics_trigger trigger = {{{0, 0, 0}, {2, 20, 1}}, members, 8U};
    ft_size_t index = 0U;
    while (index < 8U)
    {
        const double lane = static_cast<double>(index) * 2.0;
        bodies[index].shape.center = {5.0 + lane, lane, 0};
        joints[index] = {index, SIZE_MAX, {FT_SPRING, 0, 1.0 + lane, 0}, {0, lane, 0}};
        ids[index] = 100U + index * 3U;
        ++index;
    }
    ft_size_t total = 0U;
    while (world.tick < 4096U)
    {
        if (physics_world_step(world, 1.0 / 60.0, workspace, 8U) != FT_ERR_SUCCESS)
            return (1);
        index = 0U;
        while (index < 8U)
        {
            boxes[index] = bodies[index].shape;
            ++index;
        }
        ft_size_t count = 0U;
        trigger.enabled = world.tick % 73U != 0U;
        if (physics_partition_build(boxes, 8U, nodes, 8U, scene) != FT_ERR_SUCCESS
            || physics_trigger_update(trigger, scene, ids, scratch, 8U, events, 8U, count) != FT_ERR_SUCCESS)
            return (2);
        ft_size_t expected = 0U;
        ft_size_t active = 0U;
        index = 0U;
        while (index < 8U)
        {
            const ft_bool inside = trigger.enabled && std::abs(boxes[index].center.x) <= 2.5;
            if (inside && (active >= trigger.count || members[active++] != ids[index]))
                return (3);
            if (inside != previous[index])
            {
                if (expected >= count || events[expected].id != ids[index]
                    || (events[expected].action == FT_TRIGGER_ENTER) != inside)
                    return (4);
                ++expected;
            }
            previous[index++] = inside;
        }
        if (count != expected || trigger.count != active)
            return (5);
        total += count;
    }
    if (total < 500U)
        return (6);
    std::printf("4096 ticks and %zu transitions passed.\n", total);
    return (0);
}
