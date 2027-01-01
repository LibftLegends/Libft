#include "fluid.hpp"

#include <algorithm>
#include <cmath>

int32_t fluid_step(ft_box2d body, ft_fluid fluid, double &vx, double &vy) noexcept
{
    if (!box2d_valid(body) || !box2d_valid(fluid.bounds) || &vx == &vy
        || !(fluid.drag >= 0.0 && fluid.drag <= 1.0) || !std::isfinite(fluid.lift)
        || !std::isfinite(vx) || !std::isfinite(vy)
        || !std::isfinite(fluid.current_x) || !std::isfinite(fluid.current_y))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_box2d water = fluid.bounds;
    if (!box2d_overlap(body, water))
        return (FT_ERR_SUCCESS);
    double width = std::min(body.x + body.width, water.x + water.width) - std::max(body.x, water.x);
    double height = std::min(body.y + body.height, water.y + water.height) - std::max(body.y, water.y);
    double fraction = std::min(1.0, (width / body.width) * (height / body.height));
    double weight = fraction * fluid.drag;
    double horizontal = vx * (1.0 - weight) + fluid.current_x * weight;
    double vertical = vy * (1.0 - weight) + fluid.current_y * weight - fluid.lift * fraction;
    if (!std::isfinite(horizontal) || !std::isfinite(vertical))
        return (FT_ERR_OUT_OF_RANGE);
    vx = horizontal;
    vy = vertical;
    return (FT_ERR_SUCCESS);
}
