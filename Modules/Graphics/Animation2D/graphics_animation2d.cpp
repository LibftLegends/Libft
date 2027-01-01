#include "animation2d.hpp"

#include <cmath>

static ft_bool valid_bone(const ft_bone_pose &pose) noexcept
{
    return (std::isfinite(pose.x) && std::isfinite(pose.y) && std::isfinite(pose.radians));
}

int32_t blend_skeleton(const ft_size_t *parents, const ft_bone_pose *from,
    const ft_bone_pose *to, ft_size_t count, double weight, ft_bone_pose *scratch,
    ft_bone_pose *output) noexcept
{
    if (!parents || !from || !to || !scratch || !output || !count || scratch == output
        || scratch == from || scratch == to || !(weight >= 0.0 && weight <= 1.0))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        if (!valid_bone(from[index]) || !valid_bone(to[index])
            || (parents[index] != SIZE_MAX && parents[index] >= index))
            return (FT_ERR_INVALID_ARGUMENT);
        double turn = std::remainder(to[index].radians - from[index].radians, 6.283185307179586);
        ft_bone_pose pose{from[index].x * (1.0 - weight) + to[index].x * weight,
            from[index].y * (1.0 - weight) + to[index].y * weight,
            from[index].radians + weight * turn};
        if (parents[index] != SIZE_MAX)
        {
            const ft_bone_pose &parent = scratch[parents[index]];
            double cosine = std::cos(parent.radians);
            double sine = std::sin(parent.radians);
            pose = {parent.x + pose.x * cosine - pose.y * sine,
                parent.y + pose.x * sine + pose.y * cosine, parent.radians + pose.radians};
        }
        if (!valid_bone(pose))
            return (FT_ERR_OUT_OF_RANGE);
        scratch[index++] = pose;
    }
    index = 0;
    while (index < count)
    {
        output[index] = scratch[index];
        index++;
    }
    return (FT_ERR_SUCCESS);
}
