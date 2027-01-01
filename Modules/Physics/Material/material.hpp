#ifndef FT_PHYSICS_MATERIAL_HPP
# define FT_PHYSICS_MATERIAL_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_contact_material
{
    double friction;
    double restitution;
    double conveyor;
};

int32_t material_response(ft_contact_material surface, double &normal, double &tangent) noexcept;

#endif
