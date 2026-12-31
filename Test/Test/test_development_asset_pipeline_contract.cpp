#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/AssetPipeline/asset_pipeline.hpp"

FT_TEST(test_development_asset_pipeline_csv)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = " 1, 2\r\n0,\t3\n";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer));
    FT_ASSERT_EQ(2, layer.grid.width);
    FT_ASSERT_EQ(2, layer.grid.height);
    FT_ASSERT_EQ(4U, layer.count);
    FT_ASSERT(layer.cells == cells);
    FT_ASSERT_EQ(0U, cells[2]);
    FT_ASSERT_EQ(3U, cells[3]);
    FT_ASSERT_EQ(5U, cells[4]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_maximum)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_import_csv("4294967295", 10U, UINT32_MAX, cells, 5U, layer));
    FT_ASSERT_EQ(UINT32_MAX, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_slice(sheet, grid, frames, 4U, count));
    FT_ASSERT_EQ(4U, count);
    FT_ASSERT_EQ(1, frames[0].x);
    FT_ASSERT_EQ(4, frames[1].x);
    FT_ASSERT_EQ(1, frames[2].x);
    FT_ASSERT_EQ(4, frames[3].y);
    return (1);
}

FT_TEST(test_development_asset_pipeline_trailing)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1,";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_blank)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1\n\n";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_ragged)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1,2\n3";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_id)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1,2\n3,4";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_overflow)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "4294967296";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, UINT32_MAX, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_negative)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "-2";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_nul)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1\0,2";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_cr)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1\r";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_space)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1 2";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_short)
{
    uint32_t cells[] = {9U, 8U, 7U, 6U, 5U};
    ft_tile_layer layer = {};
    const char text[] = "1,2,3,1,2,3";
    layer.count = 42U;
    FT_ASSERT(asset_import_csv(text, sizeof(text) - 1U, 3U, cells, 5U, layer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, layer.count);
    FT_ASSERT_EQ(9U, cells[0]);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_partial)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    grid.frame.width = 3;
    FT_ASSERT(asset_slice(sheet, grid, frames, 4U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_gap)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    grid.gap.x = -1;
    FT_ASSERT(asset_slice(sheet, grid, frames, 4U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_empty)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    grid.frame.height = 0;
    FT_ASSERT(asset_slice(sheet, grid, frames, 4U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_margin)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    grid.margin.x = INT32_MAX;
    FT_ASSERT(asset_slice(sheet, grid, frames, 4U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_capacity)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;

    FT_ASSERT(asset_slice(sheet, grid, frames, 3U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}

FT_TEST(test_development_asset_pipeline_slice_stride)
{
    uint32_t data[49] = {};
    ft_sprite_view sheet = {data, 49U, {7, 7}, 7U};
    ft_sheet_grid grid = {{2, 2}, {1, 1}, {1, 1}};
    ft_render_rect frames[4] = {};
    ft_size_t count = 42U;
    sheet.stride = 1U;
    FT_ASSERT(asset_slice(sheet, grid, frames, 4U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(0, frames[0].width);
    return (1);
}
