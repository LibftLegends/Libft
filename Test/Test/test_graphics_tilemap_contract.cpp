#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Tilemap/tilemap.hpp"

FT_TEST(test_graphics_tilemap_layers)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tilemap_build(map, camera, 5U, output, 5U, used));
    FT_ASSERT_EQ(5U, used);
    FT_ASSERT_EQ(24, output[0].source.x);
    FT_ASSERT_EQ(-1, output[0].destination.x);
    FT_ASSERT_EQ(8, output[1].destination.y);
    FT_ASSERT_EQ(7, output[2].destination.x);
    FT_ASSERT_EQ(0, output[3].destination.y);
    FT_ASSERT_EQ(7, output[4].destination.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_culled)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    camera.x = INT32_MIN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tilemap_build(map, camera, 0U, output, 0U, used));
    FT_ASSERT_EQ(0U, used);
    return (1);
}

FT_TEST(test_graphics_tilemap_wrap)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tilemap_build(map, camera, 6U, output, 6U, used));
    FT_ASSERT_EQ(8, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_short)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};

    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 4U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_late_id)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    cells[5] = 2U;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_short_cells)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    layers[1].count = 1U;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_empty_frame)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    tile.frames = 0U;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_bad_ticks)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    tile.ticks = 0U;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_null_tiles)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    map.tiles = nullptr;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_bounds)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    tile.frames = UINT32_MAX;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_bad_camera)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    camera.width = 0;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}

FT_TEST(test_graphics_tilemap_bad_grid)
{
    uint32_t cells[] = {99, 1, 0, 1, 1, 1};
    ft_tile_definition tile = {{8, 0, 8, 8}, 3U, 2U};
    ft_tile_layer layers[] = {{cells, 6U, {3, 2}}, {cells + 4, 2U, {2, 1}, {8, 0}}};
    ft_tilemap map = {{8, 8}, &tile, 1U, layers, 2U};
    ft_sprite_instance output[6] = {};
    ft_size_t used = 42U;
    ft_render_rect camera = {9, 0, 8, 9};
    layers[1].grid.width = 0;
    output[0].source.x = 32;
    FT_ASSERT(tilemap_build(map, camera, 2U, output, 6U, used) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, used);
    FT_ASSERT_EQ(32, output[0].source.x);
    return (1);
}
