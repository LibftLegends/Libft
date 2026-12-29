#include "../../Modules/Engine/Transform/transform.hpp"
#include <cmath>
#include <cstdio>

constexpr uint32_t DEPTH = 64U;

// Apply each local operation to a point, without constructing a matrix.
static int32_t check_point(const ft_transform_local *locals, uint32_t depth,
    const ft_transform_world &world, double input_x, double input_y, double input_z)
{
    double point_x = input_x;
    double point_y = input_y;
    double point_z = input_z;

    while (depth > 0U)
    {
        const ft_transform_local &local = locals[--depth];
        const double scaled_x = point_x * local.scale_x;
        const double scaled_y = point_y * local.scale_y;

        const double scaled_z = point_z * local.scale_z;
        const double rotated_y = std::cos(local.radians_x) * scaled_y
            - std::sin(local.radians_x) * scaled_z;
        const double rotated_z = std::sin(local.radians_x) * scaled_y
            + std::cos(local.radians_x) * scaled_z;
        const double rotated_x = std::cos(local.radians_y) * scaled_x
            + std::sin(local.radians_y) * rotated_z;

        point_z = -std::sin(local.radians_y) * scaled_x
            + std::cos(local.radians_y) * rotated_z + local.position_z;
        point_x = std::cos(local.radians) * rotated_x
            - std::sin(local.radians) * rotated_y + local.position_x;
        point_y = std::sin(local.radians) * rotated_x
            + std::cos(local.radians) * rotated_y + local.position_y;
    }
    const double actual_x = world.xx * input_x + world.xy * input_y
        + world.xz * input_z + world.position_x;
    const double actual_y = world.yx * input_x + world.yy * input_y
        + world.yz * input_z + world.position_y;
    const double actual_z = world.zx * input_x + world.zy * input_y
        + world.zz * input_z + world.position_z;

    if (std::abs(point_x - actual_x) <= 1e-9 && std::abs(point_y - actual_y) <= 1e-9
        && std::abs(point_z - actual_z) <= 1e-9)
        return (0);
    return (1);
}

int main()
{
    ft_transform_tree tree;
    ft_transform_handle handles[DEPTH] = {};
    ft_transform_local locals[DEPTH];
    uint32_t index = 0U;

    if (tree.initialize(DEPTH) != FT_ERR_SUCCESS)
        return (1);
    while (index < DEPTH)
    {
        if (tree.create(index + 1U, handles[index]) != FT_ERR_SUCCESS)
            return (1);
        if (index != 0U && tree.set_parent(handles[index], handles[index - 1U]) != FT_ERR_SUCCESS)
            return (1);
        index++;
    }
    uint32_t frame = 0U;
    while (frame < 128U)
    {
        index = 0U;
        while (index < DEPTH)
        {
            const double phase = static_cast<double>(frame + index) * 0.125;
            ft_transform_world world = {};

            locals[index] = {phase, -phase * 0.25, phase - 4.0, -0.95, 1.03};
            if (frame >= 64U && (index + frame) % 4U != 0U)
            {
                locals[index].position_z = phase * 0.75;
                locals[index].radians_x = phase * 0.375;
                locals[index].radians_y = -phase * 0.625;
                locals[index].scale_z = -1.01;
            }
            if (tree.set_local(handles[index], locals[index]) != FT_ERR_SUCCESS
                || tree.get_world(handles[index], world) != FT_ERR_SUCCESS
                || check_point(locals, index + 1U, world, 0.0, 0.0, 0.0) != 0
                || check_point(locals, index + 1U, world, 1.0, 0.0, 0.0) != 0
                || check_point(locals, index + 1U, world, 0.0, 1.0, 0.0) != 0
                || check_point(locals, index + 1U, world, 0.0, 0.0, 1.0) != 0
                || check_point(locals, index + 1U, world, -2.0, 3.5, 1.25) != 0)
            {
                std::fprintf(stderr, "Transform mismatch at frame %u, node %u\n", frame, index);
                return (1);
            }
            index++;
        }
        frame++;
    }
    return (tree.destroy());
}
