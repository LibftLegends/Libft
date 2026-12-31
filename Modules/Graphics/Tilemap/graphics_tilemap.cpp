#include "tilemap.hpp"
#include <algorithm>

static int32_t emit_layer(const ft_tilemap &map, const ft_tile_layer &layer,
    ft_render_rect camera, uint64_t tick, ft_sprite_instance *output,
    ft_size_t capacity, ft_size_t &used) noexcept
{
    if (!layer.cells || layer.grid.width <= 0 || layer.grid.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (layer.count > PTRDIFF_MAX / sizeof(uint32_t)
        || layer.count / static_cast<ft_size_t>(layer.grid.width) < static_cast<ft_size_t>(layer.grid.height))
        return (FT_ERR_OUT_OF_RANGE);
    const int64_t left = static_cast<int64_t>(camera.x) - layer.origin.x;
    const int64_t top = static_cast<int64_t>(camera.y) - layer.origin.y;
    const int64_t first = (std::max<int64_t>)(0, left / map.cell.width);
    if (first >= layer.grid.width || left + camera.width <= 0)
        return (FT_ERR_SUCCESS);
    int64_t row = (std::max<int64_t>)(0, top / map.cell.height);
    while (row < layer.grid.height && row * map.cell.height < top + camera.height)
    {
        int64_t column = first;
        while (column < layer.grid.width && column * map.cell.width < left + camera.width)
        {
            const uint32_t id = layer.cells[row * layer.grid.width + column];
            if (id)
            {
                if (id > map.tile_count || used >= capacity)
                    return (FT_ERR_OUT_OF_RANGE);
                const ft_tile_definition &tile = map.tiles[id - 1U];
                ft_render_rect source = tile.source;
                if (!tile.frames || !tile.ticks || source.x < 0 || source.y < 0
                    || source.width <= 0 || source.height <= 0)
                    return (FT_ERR_INVALID_ARGUMENT);
                if (tile.frames > static_cast<uint32_t>((INT32_MAX - source.x) / source.width))
                    return (FT_ERR_OUT_OF_RANGE);
                source.x += static_cast<int32_t>((tick / tile.ticks) % tile.frames) * source.width;
                if (output)
                    output[used] = {source, {static_cast<int32_t>(column * map.cell.width - left),
                        static_cast<int32_t>(row * map.cell.height - top), map.cell.width, map.cell.height}};
                ++used;
            }
            ++column;
        }
        ++row;
    }
    return (FT_ERR_SUCCESS);
}

int32_t tilemap_build(const ft_tilemap &map, ft_render_rect camera, uint64_t tick,
    ft_sprite_instance *sprites, ft_size_t capacity, ft_size_t &written) noexcept
{
    if (camera.width <= 0 || camera.height <= 0 || map.cell.width <= 0 || map.cell.height <= 0
        || (!map.layers && map.layer_count) || (!map.tiles && map.tile_count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (map.layer_count > PTRDIFF_MAX / sizeof(ft_tile_layer)
        || map.tile_count > PTRDIFF_MAX / sizeof(ft_tile_definition)
        || capacity > PTRDIFF_MAX / sizeof(ft_sprite_instance))
        return (FT_ERR_OUT_OF_RANGE);
    ft_sprite_instance *output = nullptr;
    while (true)
    {
        ft_size_t used = 0U;
        ft_size_t index = 0U;
        while (index < map.layer_count)
        {
            const int32_t status = emit_layer(map, map.layers[index++], camera, tick,
                output, capacity, used);
            if (status)
                return (status);
        }
        if (output || !used)
        {
            written = used;
            return (FT_ERR_SUCCESS);
        }
        if (!sprites)
            return (FT_ERR_INVALID_ARGUMENT);
        output = sprites;
    }
}
