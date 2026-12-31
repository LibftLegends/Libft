#ifndef FT_GRAPHICS_TILEMAP_HPP
# define FT_GRAPHICS_TILEMAP_HPP

#include "../Render2D/render2d.hpp"

struct ft_tile_definition
{
    ft_render_rect source;
    uint32_t frames = 1U;
    uint32_t ticks = 1U;
};

struct ft_tile_layer
{
    const uint32_t *cells;
    ft_size_t count;
    ft_render_size grid;
    ft_render_point origin = {};
};

struct ft_tilemap
{
    ft_render_size cell;
    const ft_tile_definition *tiles;
    ft_size_t tile_count;
    const ft_tile_layer *layers;
    ft_size_t layer_count;
};

int32_t tilemap_build(const ft_tilemap &map, ft_render_rect camera, uint64_t tick,
    ft_sprite_instance *sprites, ft_size_t capacity, ft_size_t &written) noexcept;

#endif
