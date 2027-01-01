#include "culling.hpp"

static ft_bool overlaps_axis(int32_t first, int32_t width, int32_t second, int32_t length) noexcept
{
    return (static_cast<int64_t>(first) + width > second
        && static_cast<int64_t>(second) + length > first);
}

int32_t cull_visible(ft_render_rect view, ft_render_rect object, ft_bool &visible) noexcept
{
    if (view.width <= 0 || view.height <= 0 || object.width < 0 || object.height < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    visible = object.width && object.height
        && overlaps_axis(view.x, view.width, object.x, object.width)
        && overlaps_axis(view.y, view.height, object.y, object.height);
    return (FT_ERR_SUCCESS);
}
