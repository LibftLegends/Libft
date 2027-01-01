#ifndef FT_PHYSICS_ROPE_HPP
# define FT_PHYSICS_ROPE_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_rope_node
{
    double x;
    double y;
    double previous_x;
    double previous_y;
    ft_bool fixed;
};

int32_t rope_step(ft_rope_node *nodes, ft_size_t count, double length,
    double gravity, double damping, uint32_t iterations) noexcept;

#endif
