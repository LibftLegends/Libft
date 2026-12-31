#ifndef FT_DEVELOPMENT_ASSET_PIPELINE_HPP
# define FT_DEVELOPMENT_ASSET_PIPELINE_HPP

#include "../../Graphics/Tilemap/tilemap.hpp"

struct ft_sheet_grid
{
    ft_render_size frame;
    ft_render_point margin = {};
    ft_render_point gap = {};
};

int32_t asset_slice(const ft_sprite_view &sheet, ft_sheet_grid grid,
    ft_render_rect *frames, ft_size_t capacity, ft_size_t &written) noexcept;
int32_t asset_import_csv(const char *text, ft_size_t length, uint32_t max_id,
    uint32_t *cells, ft_size_t capacity, ft_tile_layer &layer) noexcept;

#endif
