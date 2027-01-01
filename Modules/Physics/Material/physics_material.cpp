#include "material.hpp"

#include <cmath>

int32_t material_response(ft_contact_material surface, double &normal, double &tangent) noexcept
{
    if (&normal == &tangent || !std::isfinite(normal) || !std::isfinite(tangent)
        || !std::isfinite(surface.conveyor) || !(surface.friction >= 0.0 && surface.friction <= 1.0)
        || !(surface.restitution >= 0.0 && surface.restitution <= 1.0))
        return (FT_ERR_INVALID_ARGUMENT);
    if (normal >= 0.0)
        return (FT_ERR_SUCCESS);
    double speed = tangent * (1.0 - surface.friction) + surface.conveyor * surface.friction;
    if (!std::isfinite(speed))
        return (FT_ERR_OUT_OF_RANGE);
    normal *= -surface.restitution;
    tangent = speed;
    return (FT_ERR_SUCCESS);
}
