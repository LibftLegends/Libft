#ifndef SPRITE_CROWD_HPP
# define SPRITE_CROWD_HPP

#include "population.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

constexpr ft_render_size CROWD_CANVAS = {1920, 1080};

constexpr int32_t CROWD_MAX_EXTENT = 128;

struct crowd_view
{
    int32_t extent;
    ft_sprite_instance sprites[CROWD_LIMIT];
    uint32_t atlas[2 * CROWD_MAX_EXTENT * CROWD_MAX_EXTENT];
};

int32_t crowd_prepare(crowd_view &view, int32_t extent) noexcept;
int32_t crowd_draw(const population &world, crowd_view &view, ft_renderer &renderer) noexcept;

#endif
