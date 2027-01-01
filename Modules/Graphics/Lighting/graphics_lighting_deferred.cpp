#include "deferred.hpp"
#include <cmath>

int32_t lighting_validate_pass(const ft_deferred_light &light) noexcept
{
    const ft_render_position &direction = light.light.toward_light;
    double length = std::hypot(direction.x, direction.y, direction.z);
    if (!(length >= 1e-12 && length <= 1e12 && light.ambient >= 0 && light.ambient <= 1
        && light.bias >= 0 && std::isfinite(light.bias)
        && light.light.intensity >= 0 && light.light.intensity <= 1e6))
        return (FT_ERR_INVALID_ARGUMENT);
    if (light.radius > 8)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}
