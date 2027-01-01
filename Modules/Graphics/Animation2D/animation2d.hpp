#ifndef FT_GRAPHICS_ANIMATION2D_HPP
# define FT_GRAPHICS_ANIMATION2D_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_bone_pose
{
    double x;
    double y;
    double radians;
};

int32_t blend_skeleton(const ft_size_t *parents, const ft_bone_pose *from,
    const ft_bone_pose *to, ft_size_t count, double weight, ft_bone_pose *scratch,
    ft_bone_pose *output) noexcept;

#endif
