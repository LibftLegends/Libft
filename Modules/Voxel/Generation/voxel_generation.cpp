#include <stdint.h>
#include <algorithm>
#include <cmath>
#include "api.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND

#include "../Chunk/voxel_chunk_lifecycle_guard.hpp"

#include "../Chunk/voxel_chunk_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Game/Terrain/voxel_chunk.hpp"
#include "../../Game/Terrain/voxel_region.hpp"

static const int32_t VOXEL_HEIGHTMAP_LARGE_SCALE = 32;
static const int32_t VOXEL_HEIGHTMAP_DETAIL_SCALE = 8;
static const int32_t VOXEL_HEIGHTMAP_SMOOTH_RADIUS = 1;
static const int32_t VOXEL_MOUNTAIN_CLIFF_SLOPE = 7;
static const int32_t VOXEL_MOUNTAIN_SNOW_SLOPE_LIMIT = 5;
static const uint64_t VOXEL_FEATURE_SHRUB_SALT = UINT64_C(0x2D9C1F4E8B3A6071);
static const int32_t VOXEL_FEATURE_SHRUB_HEIGHT_OFFSET = 1;
static const uint64_t VOXEL_FEATURE_GROUND_COVER_VARIANT_SALT =
    UINT64_C(0x1A2B3C4D5E6F7081);
static const uint64_t VOXEL_FEATURE_TREE_SALT = UINT64_C(0x4F1E2D3C5B6A7980);
static const uint64_t VOXEL_FEATURE_WATER_SALT = UINT64_C(0x9182736455463728);
static const uint64_t VOXEL_FEATURE_AQUATIC_PLANT_SALT =
    UINT64_C(0x2F4E6D8C0A1B3547);
static const uint64_t VOXEL_FEATURE_PAPER_REED_SALT =
    UINT64_C(0xC4A57B193E2608DF);
static const uint64_t VOXEL_BIOME_SURFACE_TRANSITION_SALT = UINT64_C(0xBB67AE8584CAA73B);
static const uint64_t VOXEL_BIOME_SUBSURFACE_TRANSITION_SALT = UINT64_C(0x3C6EF372FE94F82B);
static const uint64_t VOXEL_CAVE_PRIMARY_SALT = UINT64_C(0x7C3A91E2D4B8560F);
static const uint64_t VOXEL_CAVE_DETAIL_SALT = UINT64_C(0x1D6F80B3C9274A55);
static const int32_t VOXEL_CAVE_PRIMARY_SCALE = 24;
static const int32_t VOXEL_CAVE_DETAIL_SCALE = 9;
static const int32_t VOXEL_BEDROCK_FLOOR_Y = 0;
static const int32_t VOXEL_CAVE_SURFACE_MARGIN = 7;
static const int32_t VOXEL_CAVE_CELL_SIZE = 12;
static const int32_t VOXEL_COLUMN_CACHE_COUNT =
    GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH;
static constexpr int32_t VOXEL_HEIGHT_SAMPLE_WIDTH = GAME_VOXEL_CHUNK_WIDTH + 2;
static constexpr int32_t VOXEL_HEIGHT_SAMPLE_DEPTH = GAME_VOXEL_CHUNK_DEPTH + 2;
static const uint8_t VOXEL_SURFACE_WATER_NONE = 0U;
static const uint8_t VOXEL_SURFACE_WATER_RIVER = 1U;
static const uint8_t VOXEL_SURFACE_WATER_LAKE = 2U;
static const uint8_t VOXEL_SURFACE_WATER_LEGACY = 3U;
static const uint8_t VOXEL_SURFACE_WATER_OCEAN = 4U;

static int32_t voxel_floor_division(int32_t value, int32_t divisor) noexcept
{
    if (divisor <= 0)
        return (0);
    return (voxel_floor_div(value, divisor));
}

struct voxel_biome_sample
{
    uint32_t biome_indices[4];
    double weights[4];
    uint32_t count;
};

struct voxel_column_cache
{
    uint32_t biome;
    voxel_biome_sample biome_sample;
    voxel_biome_profile biome_profile;
    int32_t column_height;
    int32_t slope_height;
    ft_bool has_surface_water;
    uint8_t surface_water_kind;
    uint64_t surface_water_feature_id;
    int32_t surface_water_level;
    uint32_t deep_block_id;
    ft_bool can_place_shrubs;
    ft_bool can_place_trees;
    ft_bool can_place_snow;
    ft_bool can_place_mountain_ridges;
    uint32_t shrub_chance_percent;
    uint32_t tree_chance_percent;
};

struct voxel_biome_site
{
    int32_t x;
    int32_t z;
    uint32_t biome;
};

// Each axis covers the height samples (including their halo) plus one site on each side.
static constexpr int32_t VOXEL_BIOME_SITE_GRID_WIDTH =
    3 + (GAME_VOXEL_CHUNK_WIDTH + VOXEL_BIOME_SIZE_MINIMUM) / VOXEL_BIOME_SIZE_MINIMUM;
static constexpr int32_t VOXEL_BIOME_SITE_GRID_DEPTH =
    3 + (GAME_VOXEL_CHUNK_DEPTH + VOXEL_BIOME_SIZE_MINIMUM) / VOXEL_BIOME_SIZE_MINIMUM;

struct voxel_biome_site_cache
{
    int32_t first_site_x;
    int32_t first_site_z;
    int32_t zone_width;
    voxel_biome_site sites[VOXEL_BIOME_SITE_GRID_DEPTH][VOXEL_BIOME_SITE_GRID_WIDTH];
};

struct voxel_cross_chunk_callbacks
{
    ft_bool features_enabled;
    voxel_cross_chunk_block_writer writer;
    void *writer_data;
    voxel_cross_chunk_block_reader reader;
    void *reader_data;
};

static voxel_cross_chunk_callbacks voxel_get_cross_chunk_callbacks(
    const voxel_generation_config &config) noexcept
{
    return (voxel_cross_chunk_callbacks{
        config.allow_cross_chunk_features,
        config.cross_chunk_block_writer, config.cross_chunk_block_writer_user_data,
        config.cross_chunk_block_reader, config.cross_chunk_block_reader_user_data
    });
}

static int32_t voxel_sample_height(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept;

template <ft_bool CacheSites = FT_FALSE>
static void voxel_sample_biomes(const voxel_generation_config &config,
    uint64_t seed_value, int32_t world_block_x, int32_t world_block_z,
    voxel_biome_sample *sample, const voxel_biome_site_cache *site_cache = ft_nullptr) noexcept;

static void voxel_prepare_height_samples(uint64_t seed_value,
    int32_t origin_x, int32_t origin_z, const voxel_generation_config &config,
    voxel_column_cache *columns, int32_t *heights) noexcept;

static int32_t voxel_weighted_height(const int32_t *center) noexcept
{
    constexpr int32_t STRIDE = VOXEL_HEIGHT_SAMPLE_WIDTH;
    const int32_t north = center[-STRIDE - 1] + 2 * center[-STRIDE]
        + center[-STRIDE + 1];
    const int32_t middle = 2 * (center[-1] + 2 * center[0] + center[1]);
    const int32_t south = center[STRIDE - 1] + 2 * center[STRIDE]
        + center[STRIDE + 1];
    return ((north + middle + south) / 16);
}

static int32_t voxel_estimate_slope(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept;

template <ft_bool ReuseHeights = FT_FALSE>
static int32_t voxel_smooth_heightfield(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z, const voxel_generation_config &config,
    const int32_t *heights = ft_nullptr, int32_t local_x = 0, int32_t local_z = 0) noexcept;

static uint8_t voxel_surface_water_kind(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept;

static int32_t voxel_surface_water_level(uint8_t water_kind,
    int32_t sea_level) noexcept;

static uint32_t voxel_surface_water_max_depth(uint8_t water_kind,
    const voxel_generation_config &config) noexcept;

static inline uint64_t voxel_surface_water_feature_id(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, uint8_t kind, const voxel_generation_config &config) noexcept;

static ft_bool voxel_surface_water_has_neighbor(uint64_t seed_value,
    int32_t origin_x, int32_t origin_z, int32_t local_x, int32_t local_z,
    const voxel_generation_config &config, const voxel_column_cache *columns,
    const int32_t *heights) noexcept;

static ft_bool voxel_stage_dependencies_are_met(uint32_t requested_mask,
    uint32_t previous_mask) noexcept;

static int32_t voxel_read_generation_block(game_voxel_chunk &chunk,
    int32_t local_x, int32_t local_y, int32_t local_z,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_cross_chunk_callbacks &callbacks, uint32_t *block_id) noexcept
{
    if (local_x >= 0 && local_x < GAME_VOXEL_CHUNK_WIDTH
        && local_y >= 0 && local_y < GAME_VOXEL_CHUNK_HEIGHT
        && local_z >= 0 && local_z < GAME_VOXEL_CHUNK_DEPTH)
        return (chunk.read_block(local_x, local_y, local_z, block_id));
    if (callbacks.reader == ft_nullptr)
        return (FT_ERR_OUT_OF_RANGE);
    return (callbacks.reader(world_block_origin_x + local_x,
        local_y, world_block_origin_z + local_z, block_id,
        callbacks.reader_data));
}

static ft_bool voxel_underground_lake_vertical_bounds_are_valid(
    int32_t local_y, const voxel_generation_config &config) noexcept
{
    int32_t water_end;
    int32_t roof_end;

    if (local_y < 0 || config.fluids.underground_lake_depth == 0U)
        return (FT_FALSE);
    water_end = local_y + static_cast<int32_t>(config.fluids
        .underground_lake_depth) - 1;
    roof_end = local_y + static_cast<int32_t>(config.fluids
        .underground_lake_depth)
        + static_cast<int32_t>(config.fluids.underground_lake_roof_thickness);
    if (water_end > config.fluids.underground_lake_maximum_y
        || water_end >= GAME_VOXEL_CHUNK_HEIGHT
        || local_y + static_cast<int32_t>(config.fluids.underground_lake_depth)
            >= GAME_VOXEL_CHUNK_HEIGHT
        || roof_end >= GAME_VOXEL_CHUNK_HEIGHT)
        return (FT_FALSE);
    return (FT_TRUE);
}

static int32_t voxel_write_generation_block(game_voxel_chunk &chunk,
    int32_t local_x, int32_t local_y, int32_t local_z,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_cross_chunk_callbacks &callbacks, uint32_t block_id) noexcept
{
    if (local_x >= 0 && local_x < GAME_VOXEL_CHUNK_WIDTH
        && local_y >= 0 && local_y < GAME_VOXEL_CHUNK_HEIGHT
        && local_z >= 0 && local_z < GAME_VOXEL_CHUNK_DEPTH)
        return (chunk.write_generated_block(local_x, local_y, local_z,
            block_id));
    if (callbacks.writer == ft_nullptr)
        return (FT_ERR_OUT_OF_RANGE);
    return (callbacks.writer(world_block_origin_x + local_x,
        local_y, world_block_origin_z + local_z, block_id,
        callbacks.writer_data));
}

static ft_bool voxel_underground_lake_geometry_is_valid(
    game_voxel_chunk &chunk, int32_t local_x, int32_t local_y,
    int32_t local_z, int32_t world_block_origin_x,
    int32_t world_block_origin_z,
    const voxel_generation_config &config,
    const voxel_cross_chunk_callbacks &callbacks) noexcept
{
    int32_t offset;
    int32_t level;
    uint32_t block_id;

    offset = 0;
    while (offset < static_cast<int32_t>(
        config.fluids.underground_lake_floor_thickness))
    {
        int32_t z = -1;
        while (z <= 1)
        {
            int32_t x = -1;
            while (x <= 1)
            {
                if (voxel_read_generation_block(chunk, local_x + x,
                        local_y - 1 - offset, local_z + z,
                        world_block_origin_x, world_block_origin_z, callbacks,
                        &block_id) != FT_ERR_SUCCESS
                    || voxel_block_is_solid(block_id) == FT_FALSE)
                    return (FT_FALSE);
                x += 1;
            }
            z += 1;
        }
        offset += 1;
    }
    if (voxel_underground_lake_vertical_bounds_are_valid(local_y, config)
        == FT_FALSE)
        return (FT_FALSE);
    level = 0;
    while (level < static_cast<int32_t>(config.fluids
            .underground_lake_depth))
    {
        int32_t z = -2;
        while (z <= 2)
        {
            int32_t x = -2;
            while (x <= 2)
            {
                if (std::abs(x) == 2 || std::abs(z) == 2)
                {
                    if (voxel_read_generation_block(chunk, local_x + x,
                            local_y + level, local_z + z,
                            world_block_origin_x, world_block_origin_z,
                            callbacks, &block_id) != FT_ERR_SUCCESS
                        || voxel_block_is_solid(block_id) == FT_FALSE)
                        return (FT_FALSE);
                }
                x += 1;
            }
            z += 1;
        }
        level += 1;
    }
    level = 0;
    while (level < static_cast<int32_t>(config.fluids
            .underground_lake_depth))
    {
        int32_t z = -1;
        while (z <= 1)
        {
            int32_t x = -1;
            while (x <= 1)
            {
                if (voxel_read_generation_block(chunk, local_x + x,
                        local_y + level, local_z + z, world_block_origin_x,
                        world_block_origin_z, callbacks, &block_id)
                        != FT_ERR_SUCCESS
                    || block_id != VOXEL_GENERATOR_AIR_BLOCK)
                    return (FT_FALSE);
                x += 1;
            }
            z += 1;
        }
        level += 1;
    }
    {
        int32_t z = -1;
        while (z <= 1)
        {
            int32_t x = -1;
            while (x <= 1)
            {
                if (voxel_read_generation_block(chunk, local_x + x,
                        local_y + static_cast<int32_t>(config.fluids
                            .underground_lake_depth), local_z + z,
                        world_block_origin_x, world_block_origin_z, callbacks,
                        &block_id) != FT_ERR_SUCCESS
                    || block_id != VOXEL_GENERATOR_AIR_BLOCK)
                    return (FT_FALSE);
                x += 1;
            }
            z += 1;
        }
    }
    offset = 1;
    while (offset <= static_cast<int32_t>(
        config.fluids.underground_lake_roof_thickness))
    {
        int32_t z = -1;
        while (z <= 1)
        {
            int32_t x = -1;
            while (x <= 1)
            {
                if (voxel_read_generation_block(chunk, local_x + x,
                        local_y + static_cast<int32_t>(config.fluids
                            .underground_lake_depth) + offset, local_z + z,
                        world_block_origin_x, world_block_origin_z, callbacks,
                        &block_id) != FT_ERR_SUCCESS
                    || voxel_block_is_solid(block_id) == FT_FALSE)
                    return (FT_FALSE);
                x += 1;
            }
            z += 1;
        }
        offset += 1;
    }
    return (FT_TRUE);
}

static void voxel_stage_prepare_columns(uint64_t seed_value,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_generation_config &config,
    voxel_column_cache *column_cache) noexcept
{
    int32_t local_x;
    int32_t local_z;
    int32_t world_block_x;
    int32_t world_block_z;
    int32_t column_index;
    uint32_t sample_index;
    double shrub_chance;
    double tree_chance;
    double mountain_weight;
    double snow_weight;
    int32_t heights[VOXEL_HEIGHT_SAMPLE_WIDTH * VOXEL_HEIGHT_SAMPLE_DEPTH];
    // A custom selector can observe call order through its user data.
    const ft_bool cache_heights = config.biome_selector == ft_nullptr;
    if (cache_heights != FT_FALSE)
        voxel_prepare_height_samples(seed_value, world_block_origin_x, world_block_origin_z,
            config, column_cache, heights);

    /* Surface water is sampled per column.  The second pass removes detached
     * candidates, including candidates on a chunk border.  Border columns
     * are checked against deterministic world-coordinate samples so a pond
     * can cross a chunk boundary without creating a floating one-column
     * fragment when the neighboring chunk is generated later. */

    const int32_t *water_heights = ft_nullptr;
    if (cache_heights == FT_TRUE)
        water_heights = heights;
    local_z = 0;
    while (local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        world_block_z = world_block_origin_z + local_z;
        local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
            world_block_x = world_block_origin_x + local_x;
            if (cache_heights == FT_FALSE)
                voxel_sample_biomes(config, seed_value, world_block_x,
                    world_block_z, &column_cache[column_index].biome_sample);
            column_cache[column_index].biome = column_cache[column_index]
                .biome_sample.biome_indices[0];
            column_cache[column_index].biome_profile.surface_height = 0;
            column_cache[column_index].biome_profile.height_variation = 0;
            column_cache[column_index].biome_profile.topsoil_depth = 0;
            shrub_chance = 0.0;
            tree_chance = 0.0;
            mountain_weight = 0.0;
            snow_weight = 0.0;
            sample_index = 0U;
            while (sample_index < column_cache[column_index].biome_sample.count)
            {
                uint32_t sampled_biome;
                double sampled_weight;

                sampled_biome = column_cache[column_index].biome_sample
                    .biome_indices[sample_index];
                sampled_weight = column_cache[column_index].biome_sample
                    .weights[sample_index];
                column_cache[column_index].biome_profile.surface_height +=
                    static_cast<int32_t>(static_cast<double>(config.biomes[
                        sampled_biome].profile.surface_height) * sampled_weight);
                column_cache[column_index].biome_profile.height_variation +=
                    static_cast<int32_t>(static_cast<double>(config.biomes[
                        sampled_biome].profile.height_variation) * sampled_weight);
                column_cache[column_index].biome_profile.topsoil_depth +=
                    static_cast<int32_t>(static_cast<double>(config.biomes[
                        sampled_biome].profile.topsoil_depth) * sampled_weight);
                shrub_chance += sampled_weight * static_cast<double>(config.biomes[
                    sampled_biome].shrub_chance_percent);
                tree_chance += sampled_weight * static_cast<double>(config.biomes[
                    sampled_biome].tree_chance_percent);
                if (config.biomes[sampled_biome].allow_mountain_ridges == FT_TRUE)
                    mountain_weight += sampled_weight;
                if (config.biomes[sampled_biome].allow_snow_caps == FT_TRUE)
                    snow_weight += sampled_weight;
                sample_index += 1U;
            }
            if (cache_heights != FT_FALSE)
            {
                const int32_t *center = heights
                    + (local_z + 1) * VOXEL_HEIGHT_SAMPLE_WIDTH + local_x + 1;
                column_cache[column_index].column_height = voxel_weighted_height(center);
                column_cache[column_index].slope_height = std::abs(center[1] - center[-1])
                    + std::abs(center[VOXEL_HEIGHT_SAMPLE_WIDTH] - center[-VOXEL_HEIGHT_SAMPLE_WIDTH]);
            }
            else
                column_cache[column_index].column_height = voxel_smooth_heightfield(
                    seed_value, world_block_x, world_block_z, config);
            column_cache[column_index].surface_water_kind =
                voxel_surface_water_kind(seed_value, world_block_x,
                    world_block_z, config);
            /* The sea: in the built-in world, every column below sea level
             * holds water up to it. Custom configs keep the river and lake
             * only behaviour. */
            if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT
                && column_cache[column_index].column_height < config.sea_level)
                column_cache[column_index].surface_water_kind =
                    VOXEL_SURFACE_WATER_OCEAN;
            column_cache[column_index].has_surface_water =
                column_cache[column_index].surface_water_kind
                    != VOXEL_SURFACE_WATER_NONE ? FT_TRUE : FT_FALSE;
            column_cache[column_index].surface_water_feature_id = 0U;
            column_cache[column_index].surface_water_level =
                voxel_surface_water_level(column_cache[column_index]
                    .surface_water_kind, config.sea_level);
            if (column_cache[column_index].has_surface_water == FT_TRUE)
            {
                const int32_t natural_height =
                    column_cache[column_index].column_height;
                const int32_t water_depth =
                    column_cache[column_index].surface_water_level
                    - natural_height;
                if (natural_height >= column_cache[column_index]
                        .surface_water_level
                    || water_depth <= 0
                    || static_cast<uint32_t>(water_depth)
                        > voxel_surface_water_max_depth(
                            column_cache[column_index].surface_water_kind,
                            config))
                    column_cache[column_index].has_surface_water = FT_FALSE;
            }
            if (column_cache[column_index].has_surface_water == FT_TRUE)
            {
                column_cache[column_index].surface_water_feature_id =
                    voxel_surface_water_feature_id(seed_value, world_block_x, world_block_z,
                        column_cache[column_index].surface_water_kind, config);
            }
            if (cache_heights == FT_FALSE)
                column_cache[column_index].slope_height = voxel_estimate_slope(
                    seed_value, world_block_x, world_block_z, config);
            column_cache[column_index].deep_block_id = config.biomes[
                column_cache[column_index].biome].deep_block_id;
            column_cache[column_index].can_place_shrubs = FT_FALSE;
            column_cache[column_index].can_place_trees = FT_FALSE;
            column_cache[column_index].can_place_snow = FT_FALSE;
            column_cache[column_index].can_place_mountain_ridges = FT_FALSE;
            sample_index = 0U;
            while (sample_index < column_cache[column_index].biome_sample.count)
            {
                uint32_t sampled_biome;

                sampled_biome = column_cache[column_index].biome_sample
                    .biome_indices[sample_index];
                if (config.biomes[sampled_biome].allow_shrubs == FT_TRUE)
                    column_cache[column_index].can_place_shrubs = FT_TRUE;
                if (config.biomes[sampled_biome].allow_trees == FT_TRUE)
                    column_cache[column_index].can_place_trees = FT_TRUE;
                sample_index += 1U;
            }
            if (snow_weight >= 0.25)
                column_cache[column_index].can_place_snow = FT_TRUE;
            if (mountain_weight >= 0.25)
                column_cache[column_index].can_place_mountain_ridges = FT_TRUE;
            if (shrub_chance > 100.0)
                shrub_chance = 100.0;
            if (tree_chance > 100.0)
                tree_chance = 100.0;
            column_cache[column_index].shrub_chance_percent =
                static_cast<uint32_t>(shrub_chance);
            column_cache[column_index].tree_chance_percent =
                static_cast<uint32_t>(tree_chance);
            local_x += 1;
        }
        local_z += 1;
    }
    local_z = 0;
    while (local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
            voxel_column_cache &column = column_cache[column_index];
            if (column.has_surface_water == FT_TRUE
                && column.surface_water_kind != VOXEL_SURFACE_WATER_OCEAN
                && voxel_surface_water_has_neighbor(seed_value, world_block_origin_x,
                    world_block_origin_z, local_x, local_z, config, column_cache,
                    water_heights) == FT_FALSE)
            {
                column.has_surface_water = FT_FALSE;
                column.surface_water_feature_id = 0U;
            }
            local_x += 1;
        }
        local_z += 1;
    }
    return ;
}

static ft_bool voxel_can_place_tree_with_writer(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    const voxel_tree_template &tree_template,
    const voxel_cross_chunk_callbacks &callbacks) noexcept
{
    uint32_t block_index;
    int32_t target_x;
    int32_t target_y;
    int32_t target_z;
    uint32_t block_id;

    if (tree_template.blocks == ft_nullptr)
        return (FT_FALSE);
    block_index = 0U;
    while (block_index < tree_template.block_count)
    {
        target_x = local_origin_x + tree_template.blocks[block_index].offset_x;
        target_y = local_origin_y + tree_template.blocks[block_index].offset_y;
        target_z = local_origin_z + tree_template.blocks[block_index].offset_z;
        if (target_x < 0 || target_x >= GAME_VOXEL_CHUNK_WIDTH
            || target_y < 0 || target_y >= GAME_VOXEL_CHUNK_HEIGHT
            || target_z < 0 || target_z >= GAME_VOXEL_CHUNK_DEPTH)
        {
            if (callbacks.features_enabled == FT_FALSE
                || callbacks.writer == ft_nullptr)
                return (FT_FALSE);
        }
        else
        {
            if (chunk.read_block(target_x, target_y, target_z, &block_id)
                != FT_ERR_SUCCESS
                || voxel_block_is_replaceable(block_id) == FT_FALSE)
                return (FT_FALSE);
        }
        block_index += 1U;
    }
    return (FT_TRUE);
}

static int32_t voxel_place_tree_with_writer(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_tree_template &tree_template,
    const voxel_cross_chunk_callbacks &callbacks) noexcept
{
    uint32_t block_index;
    int32_t target_x;
    int32_t target_y;
    int32_t target_z;
    int32_t error_code;

    block_index = 0U;
    while (block_index < tree_template.block_count)
    {
        target_x = local_origin_x + tree_template.blocks[block_index].offset_x;
        target_y = local_origin_y + tree_template.blocks[block_index].offset_y;
        target_z = local_origin_z + tree_template.blocks[block_index].offset_z;
        if (target_x >= 0 && target_x < GAME_VOXEL_CHUNK_WIDTH
            && target_y >= 0 && target_y < GAME_VOXEL_CHUNK_HEIGHT
            && target_z >= 0 && target_z < GAME_VOXEL_CHUNK_DEPTH)
            error_code = chunk.write_generated_block(target_x, target_y, target_z,
                tree_template.blocks[block_index].block_id);
        else
            error_code = callbacks.writer(
                world_block_origin_x + target_x, target_y,
                world_block_origin_z + target_z,
                tree_template.blocks[block_index].block_id,
                callbacks.writer_data);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        block_index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t voxel_apply_tree_template(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_tree_template &tree_template,
    const voxel_cross_chunk_callbacks &callbacks) noexcept
{
    constexpr uint32_t LOCAL_BATCH_CAPACITY = 64U;
    game_voxel_generated_block blocks[LOCAL_BATCH_CAPACITY];

    if (tree_template.blocks == ft_nullptr || tree_template.block_count == 0U)
        return (FT_ERR_SUCCESS);
    if (tree_template.block_count <= LOCAL_BATCH_CAPACITY)
    {
        uint32_t index = 0U;
        while (index < tree_template.block_count)
        {
            const voxel_tree_template_block &block = tree_template.blocks[index];
            const int64_t target_x = static_cast<int64_t>(local_origin_x) + block.offset_x;
            const int64_t target_y = static_cast<int64_t>(local_origin_y) + block.offset_y;
            const int64_t target_z = static_cast<int64_t>(local_origin_z) + block.offset_z;
            if (target_x < 0 || target_x >= GAME_VOXEL_CHUNK_WIDTH
                || target_y < 0 || target_y >= GAME_VOXEL_CHUNK_HEIGHT
                || target_z < 0 || target_z >= GAME_VOXEL_CHUNK_DEPTH)
            {
                if (callbacks.features_enabled == FT_FALSE
                    || callbacks.writer == ft_nullptr)
                    return (FT_ERR_SUCCESS);
                break ;
            }
            blocks[index] = {static_cast<int32_t>(target_x),
                static_cast<int32_t>(target_y), static_cast<int32_t>(target_z),
                block.block_id};
            index += 1U;
        }
        if (index == tree_template.block_count)
            return (chunk.write_generated_blocks_if(blocks, index,
                voxel_block_is_replaceable));
    }
    if (voxel_can_place_tree_with_writer(chunk, local_origin_x, local_origin_y,
            local_origin_z, tree_template, callbacks) == FT_FALSE)
        return (FT_ERR_SUCCESS);
    return (voxel_place_tree_with_writer(chunk, local_origin_x, local_origin_y,
        local_origin_z, world_block_origin_x, world_block_origin_z,
        tree_template, callbacks));
}

static int32_t voxel_region_cross_chunk_block_writer(int32_t world_block_x,
    int32_t world_block_y, int32_t world_block_z, uint32_t block_id,
    void *user_data) noexcept
{
    game_voxel_region *region;

    region = static_cast<game_voxel_region *>(user_data);
    if (region == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    return (region->write_generated_block(world_block_x, world_block_y,
        world_block_z, block_id));
}

static int32_t voxel_region_cross_chunk_block_reader(int32_t world_block_x,
    int32_t world_block_y, int32_t world_block_z, uint32_t *block_id,
    void *user_data) noexcept
{
    game_voxel_region *region;

    region = static_cast<game_voxel_region *>(user_data);
    if (region == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    return (region->read_block(world_block_x, world_block_y, world_block_z,
        block_id));
}

struct voxel_mountain_height_adjustment
{
    double region_mask;
    double ridge_shape;
    double valley_shape;
};

static voxel_mountain_height_adjustment voxel_mountain_height_noise(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept
{
    int32_t mountain_region_scale;
    int32_t mountain_detail_scale;
    int32_t warped_x;
    int32_t warped_z;
    int32_t warp_scale;
    int32_t warp_offset_x;
    int32_t warp_offset_z;
    double region_noise;
    double region_mask;
    double ridge_noise;
    double detail_ridge_noise;
    double valley_noise;
    double ridge_shape;
    double valley_shape;

    mountain_region_scale = config.mountain_ridge_scale * 4;
    if (mountain_region_scale < config.mountain_ridge_scale)
        mountain_region_scale = config.mountain_ridge_scale;
    mountain_detail_scale = config.mountain_ridge_scale / 2;
    if (mountain_detail_scale < 1)
        mountain_detail_scale = 1;
    warp_scale = mountain_region_scale / 2;
    if (warp_scale < 1)
        warp_scale = 1;
    warp_offset_x = static_cast<int32_t>(voxel_value_noise(
        seed_value ^ UINT64_C(0x243F6A8885A308D3), world_block_x,
        world_block_z, warp_scale) * static_cast<double>(warp_scale * 2));
    warp_offset_z = static_cast<int32_t>(voxel_value_noise(
        seed_value ^ UINT64_C(0x13198A2E03707344), world_block_x,
        world_block_z, warp_scale) * static_cast<double>(warp_scale * 2));
    warped_x = world_block_x + warp_offset_x;
    warped_z = world_block_z + warp_offset_z;
    region_noise = voxel_value_noise(seed_value ^ UINT64_C(
        0x510E527FADE682D1), warped_x, warped_z,
        mountain_region_scale);
    region_noise = (region_noise + 1.0) * 0.5;
    region_mask = (region_noise - 0.35) / 0.4;
    if (region_mask <= 0.0)
        return (voxel_mountain_height_adjustment{0.0, 0.0, 0.0});
    if (region_mask > 1.0)
        region_mask = 1.0;
    region_mask = voxel_smooth_factor(region_mask);
    ridge_noise = voxel_value_noise(seed_value ^ UINT64_C(
        0x6A09E667F3BCC909), warped_x, warped_z,
        config.mountain_ridge_scale);
    detail_ridge_noise = voxel_value_noise(seed_value ^ UINT64_C(
        0x3C6EF372FE94F82B), warped_x, warped_z,
        mountain_detail_scale);
    valley_noise = voxel_value_noise(seed_value ^ UINT64_C(
        0x1D6F80B3C9274A55), warped_x, warped_z,
        config.mountain_ridge_scale * 2);
    if (ridge_noise < 0.0)
        ridge_noise = -ridge_noise;
    if (detail_ridge_noise < 0.0)
        detail_ridge_noise = -detail_ridge_noise;
    if (valley_noise < 0.0)
        valley_noise = -valley_noise;
    ridge_shape = ((1.0 - ridge_noise) * 0.65)
        + ((1.0 - detail_ridge_noise) * 0.35);
    valley_shape = (1.0 - valley_noise) * region_mask;
    return (voxel_mountain_height_adjustment{
        region_mask, ridge_shape, valley_shape
    });
}

static void voxel_add_biome_sample(voxel_biome_sample *sample,
    uint32_t biome, double weight) noexcept
{
    uint32_t index;

    if (sample == ft_nullptr || weight <= 0.0)
        return ;
    index = 0U;
    while (index < sample->count)
    {
        if (sample->biome_indices[index] == biome)
        {
            sample->weights[index] += weight;
            return ;
        }
        index += 1U;
    }
    if (sample->count >= 4U)
        return ;
    sample->biome_indices[sample->count] = biome;
    sample->weights[sample->count] = weight;
    sample->count += 1U;
    return ;
}

static inline voxel_biome_site voxel_biome_site_position(uint64_t seed_value, int32_t cell_x,
    int32_t cell_z, int32_t zone_width) noexcept
{
    const int32_t center_x = cell_x * zone_width + zone_width / 2;
    const int32_t center_z = cell_z * zone_width + zone_width / 2;
    const int32_t site_x = center_x + static_cast<int32_t>(voxel_signed_unit_noise(
        seed_value ^ UINT64_C(0xA24BAED4963EE407), cell_x, cell_z)
        * static_cast<double>(zone_width) * 0.35);
    const int32_t site_z = center_z + static_cast<int32_t>(voxel_signed_unit_noise(
        seed_value ^ UINT64_C(0x9FB21C651E98DF25), cell_x, cell_z)
        * static_cast<double>(zone_width) * 0.35);
    return (voxel_biome_site{site_x, site_z, 0U});
}

static void voxel_prepare_biome_sites(voxel_biome_site_cache &cache,
    const voxel_generation_config &config, uint64_t seed_value,
    int32_t origin_x, int32_t origin_z) noexcept
{
    const int32_t zone_width = voxel_get_biome_zone_width(config, seed_value);
    cache.zone_width = zone_width;
    cache.first_site_x = voxel_floor_div(origin_x - 1, zone_width) - 1;
    cache.first_site_z = voxel_floor_div(origin_z - 1, zone_width) - 1;
    const int32_t last_site_x = voxel_floor_div(origin_x + GAME_VOXEL_CHUNK_WIDTH, zone_width) + 1;
    const int32_t last_site_z = voxel_floor_div(origin_z + GAME_VOXEL_CHUNK_DEPTH, zone_width) + 1;
    int32_t site_z = cache.first_site_z;
    while (site_z <= last_site_z)
    {
        int32_t site_x = cache.first_site_x;
        while (site_x <= last_site_x)
        {
            voxel_biome_site site = voxel_biome_site_position(seed_value, site_x, site_z, zone_width);
            site.biome = voxel_select_biome(config, seed_value, site_x * zone_width,
                site_z * zone_width);
            cache.sites[site_z - cache.first_site_z][site_x - cache.first_site_x] = site;
            ++site_x;
        }
        ++site_z;
    }
    return ;
}

template <ft_bool CacheSites>
static void voxel_sample_biomes(const voxel_generation_config &config,
    uint64_t seed_value, int32_t world_block_x, int32_t world_block_z,
    voxel_biome_sample *sample, [[maybe_unused]] const voxel_biome_site_cache *site_cache) noexcept
{
    int32_t cell_x;
    int32_t cell_z;
    int32_t neighbour_x;
    int32_t neighbour_z;
    int32_t biome_zone_width;
    uint32_t candidate_index;
    uint32_t selected_index;
    uint32_t selected_count;
    uint32_t selected_biomes[4];
    double selected_weights[4];
    double distance_x;
    double distance_z;
    double distance_squared;
    double site_weight;
    double weight_total;
    uint32_t index;

    if (sample == ft_nullptr)
        return ;
    sample->count = 0U;
    if (config.biome_count == 0U)
        return ;
    if (config.enable_biome_transitions == FT_FALSE
        || config.biome_transition_noise_strength == 0U)
    {
        voxel_add_biome_sample(sample, voxel_select_biome(config,
            seed_value, world_block_x, world_block_z), 1.0);
        return ;
    }
    if constexpr (CacheSites == FT_TRUE)
        biome_zone_width = site_cache->zone_width;
    else
        biome_zone_width = voxel_get_biome_zone_width(config, seed_value);
    cell_x = voxel_floor_div(world_block_x, biome_zone_width);
    cell_z = voxel_floor_div(world_block_z, biome_zone_width);
    selected_count = 0U;
    neighbour_z = -1;
    while (neighbour_z <= 1)
    {
        neighbour_x = -1;
        while (neighbour_x <= 1)
        {
            const int32_t site_x = cell_x + neighbour_x;
            const int32_t site_z = cell_z + neighbour_z;
            voxel_biome_site site;
            if constexpr (CacheSites == FT_TRUE)
                site = site_cache->sites[site_z - site_cache->first_site_z]
                    [site_x - site_cache->first_site_x];
            else
                site = voxel_biome_site_position(seed_value, site_x, site_z, biome_zone_width);
            distance_x = static_cast<double>(world_block_x - site.x);
            distance_z = static_cast<double>(world_block_z - site.z);
            distance_squared = (distance_x * distance_x)
                + (distance_z * distance_z);
            site_weight = 1.0 / (distance_squared + 64.0);
            if constexpr (CacheSites == FT_FALSE)
                site.biome = voxel_select_biome(config, seed_value, site_x * biome_zone_width,
                    site_z * biome_zone_width);
            candidate_index = 0U;
            while (candidate_index < selected_count
                && site_weight <= selected_weights[candidate_index])
                candidate_index += 1U;
            if (candidate_index < 4U)
            {
                if (selected_count < 4U)
                    selected_count += 1U;
                selected_index = selected_count - 1U;
                while (selected_index > candidate_index)
                {
                    selected_weights[selected_index]
                        = selected_weights[selected_index - 1U];
                    selected_biomes[selected_index]
                        = selected_biomes[selected_index - 1U];
                    selected_index -= 1U;
                }
                selected_weights[candidate_index] = site_weight;
                selected_biomes[candidate_index] = site.biome;
            }
            neighbour_x += 1;
        }
        neighbour_z += 1;
    }
    index = 0U;
    while (index < selected_count)
    {
        voxel_add_biome_sample(sample, selected_biomes[index],
            selected_weights[index]);
        index += 1U;
    }
    weight_total = 0.0;
    index = 0U;
    while (index < sample->count)
    {
        weight_total += sample->weights[index];
        index += 1U;
    }
    if (weight_total <= 0.0)
    {
        sample->count = 1U;
        sample->biome_indices[0] = voxel_select_biome(config, seed_value,
            world_block_x, world_block_z);
        sample->weights[0] = 1.0;
        return ;
    }
    index = 0U;
    while (index < sample->count)
    {
        sample->weights[index] /= weight_total;
        index += 1U;
    }
    return ;
}

/* Quantiles (every 5 percent, from 0 to 100) of the smooth noise used to
 * blend block types between biomes. Mapping a noise value through this table
 * gives a uniform number, so each biome keeps exactly its blend weight. */
static const double VOXEL_BLEND_NOISE_QUANTILES[21] =
{
    -0.9749, -0.5742, -0.4722, -0.3935, -0.3260, -0.2648, -0.2079, -0.1541,
    -0.1020, -0.0510, -0.0007, 0.0497, 0.1004, 0.1523, 0.2062, 0.2626,
    0.3239, 0.3915, 0.4705, 0.5729, 0.9618
};

static double voxel_blend_noise_to_uniform(double noise_value) noexcept
{
    uint32_t index;
    double low;
    double high;

    if (noise_value <= VOXEL_BLEND_NOISE_QUANTILES[0])
        return (0.0);
    if (noise_value >= VOXEL_BLEND_NOISE_QUANTILES[20])
        return (1.0);
    index = 0U;
    while (index < 19U && noise_value >= VOXEL_BLEND_NOISE_QUANTILES[index + 1U])
        index += 1U;
    low = VOXEL_BLEND_NOISE_QUANTILES[index];
    high = VOXEL_BLEND_NOISE_QUANTILES[index + 1U];
    return ((static_cast<double>(index)
            + ((noise_value - low) / (high - low))) / 20.0);
}

/* Block types at a biome border are chosen from smooth noise instead of an
 * independent roll per block, so the border becomes wavy patches of one block
 * type or the other (like grass and dirt in the wild) rather than salt and
 * pepper. A little fine noise keeps the patch edges from looking contoured. */
static uint32_t voxel_sample_biome_block(
    const voxel_generation_config &config,
    const voxel_biome_sample &sample, uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_y, int32_t world_block_z,
    uint64_t material_salt, ft_bool subsurface) noexcept
{
    double sample_value;
    double accumulated_weight;
    uint32_t index;
    uint32_t biome;

    (void)world_block_y;
    if (sample.count <= 1U)
        sample_value = 0.0;
    else
        sample_value = voxel_blend_noise_to_uniform(
            (voxel_value_noise(seed_value ^ material_salt, world_block_x,
                world_block_z, 7) * 0.8)
            + (voxel_value_noise(seed_value ^ material_salt
                ^ UINT64_C(0x9E3779B97F4A7C15), world_block_x + 1,
                world_block_z + 1, 3) * 0.2));
    accumulated_weight = 0.0;
    index = 0U;
    while (index < sample.count)
    {
        biome = sample.biome_indices[index];
        accumulated_weight += sample.weights[index];
        if (sample_value <= accumulated_weight || index + 1U == sample.count)
        {
            if (subsurface == FT_TRUE)
                return (config.biomes[biome].subsurface_block_id);
            return (config.biomes[biome].surface_block_id);
        }
        index += 1U;
    }
    return (config.biomes[sample.biome_indices[0]].surface_block_id);
}

/* Procedural trees (built-in world). Every tree is built from a few random
 * parameters drawn from its own seed (height, trunk girth, crown size, leaf
 * density, lean and branching), so no two trees are alike, instead of copying
 * one fixed template. The tree is first assembled in a small buffer around its
 * trunk base, then written where the world is replaceable. */
static const int32_t VOXEL_TREE_RADIUS = 9;
static const int32_t VOXEL_TREE_HEIGHT = 44;
static const uint32_t VOXEL_TREE_CAPACITY = 800U;

enum voxel_tree_species
{
    VOXEL_TREE_OAK = 0,
    VOXEL_TREE_BIRCH = 1,
    VOXEL_TREE_BIG_OAK = 2,
    VOXEL_TREE_PINE = 3,
    VOXEL_TREE_REDWOOD = 4,
    VOXEL_TREE_ACACIA = 5,
    VOXEL_TREE_SWAMP = 6,
    VOXEL_TREE_PALM = 7,
    VOXEL_TREE_CACTUS = 8
};

struct voxel_tree_buffer
{
    voxel_tree_template_block blocks[VOXEL_TREE_CAPACITY];
    uint32_t count;
    uint8_t occupied[(2 * VOXEL_TREE_RADIUS + 1) * (2 * VOXEL_TREE_RADIUS + 1)
        * VOXEL_TREE_HEIGHT];
    uint64_t random_state;
    uint32_t log_block;
    uint32_t leaf_block;
};

static uint32_t voxel_tree_random(voxel_tree_buffer &tree,
    uint32_t range) noexcept
{
    if (range == 0U)
        return (0U);
    tree.random_state = voxel_mix_u64(tree.random_state
        + UINT64_C(0x9E3779B97F4A7C15));
    return (static_cast<uint32_t>((tree.random_state >> 20) % range));
}

static int32_t voxel_tree_between(voxel_tree_buffer &tree, int32_t minimum,
    int32_t maximum) noexcept
{
    return (minimum + static_cast<int32_t>(voxel_tree_random(tree,
        static_cast<uint32_t>(maximum - minimum + 1))));
}

/* The first block placed at a position wins, so trunks added before leaves
 * are never overwritten by foliage. */
static void voxel_tree_put(voxel_tree_buffer &tree, int32_t offset_x,
    int32_t offset_y, int32_t offset_z, uint32_t block_id) noexcept
{
    uint32_t index;

    if (offset_x < -VOXEL_TREE_RADIUS || offset_x > VOXEL_TREE_RADIUS
        || offset_z < -VOXEL_TREE_RADIUS || offset_z > VOXEL_TREE_RADIUS
        || offset_y < 0 || offset_y >= VOXEL_TREE_HEIGHT
        || tree.count >= VOXEL_TREE_CAPACITY)
        return ;
    index = (static_cast<uint32_t>(offset_z + VOXEL_TREE_RADIUS)
            * static_cast<uint32_t>(2 * VOXEL_TREE_RADIUS + 1)
            + static_cast<uint32_t>(offset_x + VOXEL_TREE_RADIUS))
        * static_cast<uint32_t>(VOXEL_TREE_HEIGHT)
        + static_cast<uint32_t>(offset_y);
    if (tree.occupied[index] != 0U)
        return ;
    tree.occupied[index] = 1U;
    tree.blocks[tree.count] = {offset_x, offset_y, offset_z, block_id};
    tree.count += 1U;
    return ;
}

static void voxel_tree_log(voxel_tree_buffer &tree, int32_t offset_x,
    int32_t offset_y, int32_t offset_z) noexcept
{
    voxel_tree_put(tree, offset_x, offset_y, offset_z, tree.log_block);
    return ;
}

static void voxel_tree_leaf(voxel_tree_buffer &tree, int32_t offset_x,
    int32_t offset_y, int32_t offset_z) noexcept
{
    voxel_tree_put(tree, offset_x, offset_y, offset_z, tree.leaf_block);
    return ;
}

/* An ellipsoid of leaves; density below 100 leaves natural gaps. Radii are in
 * tenths of a block so crowns do not all share the same round outline. */
static void voxel_tree_blob(voxel_tree_buffer &tree, int32_t center_x,
    int32_t center_y, int32_t center_z, int32_t radius_x_tenths,
    int32_t radius_y_tenths, int32_t radius_z_tenths, uint32_t density) noexcept
{
    int32_t offset_x;
    int32_t offset_y;
    int32_t offset_z;
    int32_t limit_x;
    int32_t limit_y;
    int32_t limit_z;

    limit_x = radius_x_tenths / 10 + 1;
    limit_y = radius_y_tenths / 10 + 1;
    limit_z = radius_z_tenths / 10 + 1;
    offset_y = -limit_y;
    while (offset_y <= limit_y)
    {
        offset_z = -limit_z;
        while (offset_z <= limit_z)
        {
            offset_x = -limit_x;
            while (offset_x <= limit_x)
            {
                const int64_t scaled_x = static_cast<int64_t>(offset_x) * 100;
                const int64_t scaled_y = static_cast<int64_t>(offset_y) * 100;
                const int64_t scaled_z = static_cast<int64_t>(offset_z) * 100;
                const int64_t inside = (scaled_x * scaled_x * 100)
                        / (static_cast<int64_t>(radius_x_tenths)
                            * radius_x_tenths)
                    + (scaled_y * scaled_y * 100)
                        / (static_cast<int64_t>(radius_y_tenths)
                            * radius_y_tenths)
                    + (scaled_z * scaled_z * 100)
                        / (static_cast<int64_t>(radius_z_tenths)
                            * radius_z_tenths);

                if (inside <= 10000 && voxel_tree_random(tree, 100U) < density)
                    voxel_tree_leaf(tree, center_x + offset_x,
                        center_y + offset_y, center_z + offset_z);
                offset_x += 1;
            }
            offset_z += 1;
        }
        offset_y += 1;
    }
    return ;
}

/* A flat disc of leaves with a round outline. */
static void voxel_tree_disc(voxel_tree_buffer &tree, int32_t center_x,
    int32_t level, int32_t center_z, int32_t radius, uint32_t density) noexcept
{
    int32_t offset_x;
    int32_t offset_z;

    offset_z = -radius;
    while (offset_z <= radius)
    {
        offset_x = -radius;
        while (offset_x <= radius)
        {
            if (offset_x * offset_x + offset_z * offset_z
                    <= radius * radius + radius / 2
                && voxel_tree_random(tree, 100U) < density)
                voxel_tree_leaf(tree, center_x + offset_x, level,
                    center_z + offset_z);
            offset_x += 1;
        }
        offset_z += 1;
    }
    return ;
}

static void voxel_tree_direction(voxel_tree_buffer &tree, int32_t *step_x,
    int32_t *step_z) noexcept
{
    const uint32_t pick = voxel_tree_random(tree, 4U);

    *step_x = 0;
    *step_z = 0;
    if (pick == 0U)
        *step_x = 1;
    else if (pick == 1U)
        *step_x = -1;
    else if (pick == 2U)
        *step_z = 1;
    else
        *step_z = -1;
    return ;
}

static void voxel_tree_build_oak(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 4, 8);
    const int32_t crown_x = voxel_tree_between(tree, 20, 34);
    const int32_t crown_z = crown_x + voxel_tree_between(tree, -4, 4);
    const int32_t crown_y = voxel_tree_between(tree, 18, 28);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 78, 100));
    int32_t level;

    level = 0;
    while (level < height)
    {
        voxel_tree_log(tree, 0, level, 0);
        level += 1;
    }
    voxel_tree_blob(tree, 0, height - 1, 0, crown_x, crown_y, crown_z, density);
    /* A short branch with its own small tuft on taller trees. */
    if (height >= 6 && voxel_tree_random(tree, 100U) < 55U)
    {
        int32_t step_x;
        int32_t step_z;

        voxel_tree_direction(tree, &step_x, &step_z);
        voxel_tree_log(tree, step_x, height - 3, step_z);
        voxel_tree_blob(tree, step_x * 2, height - 3, step_z * 2, 16, 14, 16,
            density);
    }
    voxel_tree_leaf(tree, 0, height + 1, 0);
    return ;
}

static void voxel_tree_build_big_oak(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 9, 14);
    const int32_t crown = voxel_tree_between(tree, 38, 50);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 82, 100));
    int32_t level;
    int32_t branch;
    int32_t branches;
    int32_t step_x;
    int32_t step_z;

    level = 0;
    while (level < height)
    {
        voxel_tree_log(tree, 0, level, 0);
        voxel_tree_log(tree, 1, level, 0);
        voxel_tree_log(tree, 0, level, 1);
        voxel_tree_log(tree, 1, level, 1);
        level += 1;
    }
    voxel_tree_blob(tree, 0, height, 0, crown, crown - 8, crown, density);
    branches = voxel_tree_between(tree, 2, 4);
    branch = 0;
    while (branch < branches)
    {
        voxel_tree_direction(tree, &step_x, &step_z);
        level = height - voxel_tree_between(tree, 3, 5);
        voxel_tree_log(tree, step_x * 2, level, step_z * 2);
        voxel_tree_log(tree, step_x * 3, level + 1, step_z * 3);
        voxel_tree_blob(tree, step_x * 4, level + 2, step_z * 4, 30, 24, 30,
            density);
        branch += 1;
    }
    return ;
}

static void voxel_tree_build_pine(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 7, 14);
    const int32_t widest = voxel_tree_between(tree, 2, 3);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 80, 100));
    int32_t level;
    int32_t radius;
    int32_t span;

    level = 0;
    while (level < height)
    {
        voxel_tree_log(tree, 0, level, 0);
        level += 1;
    }
    span = height - 2;
    level = 2;
    while (level <= height)
    {
        /* Conical crown; every other tier is slimmer, like drooping boughs. */
        radius = (widest * (height - level) + span / 2) / span;
        if (level % 2 == 0 && radius > 1)
            radius -= 1;
        voxel_tree_disc(tree, 0, level, 0, radius, density);
        level += 1;
    }
    voxel_tree_leaf(tree, 0, height + 1, 0);
    return ;
}

static void voxel_tree_build_redwood(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 18, 34);
    int32_t thick = 0;
    const int32_t crown_start = height * 35 / 100;
    const int32_t widest = voxel_tree_between(tree, 3, 4);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 85, 100));
    int32_t level;
    int32_t radius;
    int32_t span;

    if (height >= 26 && voxel_tree_random(tree, 100U) < 55U)
        thick = 1;
    level = 0;
    while (level < height)
    {
        voxel_tree_log(tree, 0, level, 0);
        if (thick == 1)
        {
            voxel_tree_log(tree, 1, level, 0);
            voxel_tree_log(tree, 0, level, 1);
            voxel_tree_log(tree, 1, level, 1);
        }
        level += 1;
    }
    span = height - crown_start;
    level = crown_start;
    while (level <= height)
    {
        radius = (widest * (height - level) + span / 2) / span;
        if (radius < 1 && level < height)
            radius = 1;
        /* Every third tier reaches out a little further, like boughs. */
        if ((level - crown_start) % 3 == 0 && radius >= 1)
            radius += 1;
        voxel_tree_disc(tree, thick, level, thick, radius, density);
        level += 1;
    }
    voxel_tree_leaf(tree, thick, height + 1, thick);
    return ;
}

static void voxel_tree_build_acacia(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 4, 7);
    const int32_t bend_at = height - voxel_tree_between(tree, 2, 3);
    const int32_t canopy = voxel_tree_between(tree, 3, 4);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 88, 100));
    int32_t step_x;
    int32_t step_z;
    int32_t level;
    int32_t shift_x;
    int32_t shift_z;

    voxel_tree_direction(tree, &step_x, &step_z);
    shift_x = 0;
    shift_z = 0;
    level = 0;
    while (level < height)
    {
        if (level == bend_at)
        {
            shift_x += step_x;
            shift_z += step_z;
        }
        voxel_tree_log(tree, shift_x, level, shift_z);
        level += 1;
    }
    /* Flat, layered, umbrella-shaped canopy. */
    voxel_tree_disc(tree, shift_x, height, shift_z, canopy, density);
    voxel_tree_disc(tree, shift_x, height + 1, shift_z, canopy - 1, density);
    voxel_tree_disc(tree, shift_x, height - 1, shift_z, canopy - 2, density);
    return ;
}

static void voxel_tree_build_swamp(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 3, 6);
    const int32_t crown = voxel_tree_between(tree, 30, 42);
    const uint32_t density = static_cast<uint32_t>(
        voxel_tree_between(tree, 80, 100));
    int32_t step_x;
    int32_t step_z;
    int32_t level;
    int32_t shift_x;
    int32_t shift_z;
    int32_t strand;
    int32_t strands;
    int32_t strand_x;
    int32_t strand_z;
    int32_t length;

    voxel_tree_direction(tree, &step_x, &step_z);
    shift_x = 0;
    shift_z = 0;
    /* Roots flare out at the base. */
    voxel_tree_log(tree, 1, 0, 0);
    voxel_tree_log(tree, -1, 0, 0);
    voxel_tree_log(tree, 0, 0, 1);
    voxel_tree_log(tree, 0, 0, -1);
    level = 0;
    while (level < height)
    {
        if (level == height / 2)
        {
            shift_x += step_x;
            shift_z += step_z;
        }
        voxel_tree_log(tree, shift_x, level, shift_z);
        level += 1;
    }
    voxel_tree_blob(tree, shift_x, height, shift_z, crown, 22, crown, density);
    /* Strands of leaves hang from the rim of the crown. */
    strands = voxel_tree_between(tree, 3, 6);
    strand = 0;
    while (strand < strands)
    {
        strand_x = shift_x + voxel_tree_between(tree, -3, 3);
        strand_z = shift_z + voxel_tree_between(tree, -3, 3);
        length = voxel_tree_between(tree, 2, 4);
        level = 0;
        while (level < length)
        {
            voxel_tree_leaf(tree, strand_x, height - 1 - level, strand_z);
            level += 1;
        }
        strand += 1;
    }
    return ;
}

static void voxel_tree_build_palm(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 6, 11);
    const int32_t arms = voxel_tree_between(tree, 6, 8);
    const int32_t reach = voxel_tree_between(tree, 3, 4);
    int32_t step_x;
    int32_t step_z;
    int32_t level;
    int32_t shift_x;
    int32_t shift_z;
    int32_t arm;
    int32_t distance;
    int32_t arm_x;
    int32_t arm_z;
    int32_t drop;

    voxel_tree_direction(tree, &step_x, &step_z);
    shift_x = 0;
    shift_z = 0;
    level = 0;
    while (level < height)
    {
        /* The trunk leans one block every few layers. */
        if (level > 0 && level % 3 == 0)
        {
            shift_x += step_x;
            shift_z += step_z;
        }
        voxel_tree_log(tree, shift_x, level, shift_z);
        level += 1;
    }
    voxel_tree_leaf(tree, shift_x, height, shift_z);
    voxel_tree_leaf(tree, shift_x, height + 1, shift_z);
    arm = 0;
    while (arm < arms)
    {
        /* Eight directions around the crown; fronds droop at their tips. */
        const int32_t direction = (arm * 8) / arms;
        int32_t unit_x = 0;
        int32_t unit_z = 0;

        if (direction == 0 || direction == 1 || direction == 7)
            unit_x = 1;
        else if (direction >= 3 && direction <= 5)
            unit_x = -1;
        if (direction >= 1 && direction <= 3)
            unit_z = 1;
        else if (direction >= 5 && direction <= 7)
            unit_z = -1;

        distance = 1;
        while (distance <= reach)
        {
            arm_x = shift_x + unit_x * distance;
            arm_z = shift_z + unit_z * distance;
            drop = 0;
            if (distance > reach - 2)
                drop = distance - (reach - 2);
            voxel_tree_leaf(tree, arm_x, height + 1 - drop, arm_z);
            distance += 1;
        }
        arm += 1;
    }
    return ;
}

static void voxel_tree_build_cactus(voxel_tree_buffer &tree) noexcept
{
    const int32_t height = voxel_tree_between(tree, 2, 5);
    int32_t level;
    int32_t step_x;
    int32_t step_z;
    int32_t arm_height;

    level = 0;
    while (level < height)
    {
        voxel_tree_log(tree, 0, level, 0);
        level += 1;
    }
    if (height >= 3 && voxel_tree_random(tree, 100U) < 70U)
    {
        voxel_tree_direction(tree, &step_x, &step_z);
        arm_height = voxel_tree_between(tree, 1, height - 2);
        voxel_tree_log(tree, step_x, arm_height, step_z);
        voxel_tree_log(tree, step_x, arm_height + 1, step_z);
        if (voxel_tree_random(tree, 100U) < 50U)
            voxel_tree_log(tree, step_x, arm_height + 2, step_z);
    }
    return ;
}

static uint32_t voxel_tree_species_for_biome(uint32_t biome,
    uint64_t tree_seed) noexcept
{
    const uint32_t roll = static_cast<uint32_t>(voxel_mix_u64(tree_seed
        ^ UINT64_C(0xC13FA9A902A6328F)) % 100U);

    if (biome == VOXEL_BIOME_PLAINS || biome == VOXEL_BIOME_HILLS)
    {
        if (roll < 6U)
            return (VOXEL_TREE_BIG_OAK);
        if (roll < 30U)
            return (VOXEL_TREE_BIRCH);
        return (VOXEL_TREE_OAK);
    }
    if (biome == VOXEL_BIOME_SNOW || biome == VOXEL_BIOME_MOUNTAINS)
        return (VOXEL_TREE_PINE);
    if (biome == VOXEL_BIOME_SEQUOIA_FOREST)
        return (VOXEL_TREE_REDWOOD);
    if (biome == VOXEL_BIOME_SAVANNA)
        return (VOXEL_TREE_ACACIA);
    if (biome == VOXEL_BIOME_SWAMP)
        return (VOXEL_TREE_SWAMP);
    if (biome == VOXEL_BIOME_ISLAND)
        return (VOXEL_TREE_PALM);
    return (VOXEL_TREE_CACTUS);
}

static void voxel_tree_build(voxel_tree_buffer &tree, uint32_t species,
    uint64_t tree_seed) noexcept
{
    tree.count = 0U;
    ft_memset(tree.occupied, 0, sizeof(tree.occupied));
    tree.random_state = voxel_mix_u64(tree_seed ^ UINT64_C(0xD6E8FEB86659FD93));
    tree.log_block = VOXEL_GENERATOR_OAK_LOG_BLOCK;
    tree.leaf_block = VOXEL_GENERATOR_OAK_LEAVES_BLOCK;
    if (species == VOXEL_TREE_BIRCH || species == VOXEL_TREE_ACACIA)
    {
        tree.log_block = VOXEL_GENERATOR_BIRCH_LOG_BLOCK;
        tree.leaf_block = VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK;
    }
    if (species == VOXEL_TREE_PINE || species == VOXEL_TREE_REDWOOD)
    {
        tree.log_block = VOXEL_GENERATOR_PINE_LOG_BLOCK;
        tree.leaf_block = VOXEL_GENERATOR_PINE_LEAVES_BLOCK;
    }
    if (species == VOXEL_TREE_CACTUS)
        tree.log_block = VOXEL_GENERATOR_CACTUS_BLOCK;
    if (species == VOXEL_TREE_OAK || species == VOXEL_TREE_BIRCH)
        voxel_tree_build_oak(tree);
    else if (species == VOXEL_TREE_BIG_OAK)
        voxel_tree_build_big_oak(tree);
    else if (species == VOXEL_TREE_PINE)
        voxel_tree_build_pine(tree);
    else if (species == VOXEL_TREE_REDWOOD)
        voxel_tree_build_redwood(tree);
    else if (species == VOXEL_TREE_ACACIA)
        voxel_tree_build_acacia(tree);
    else if (species == VOXEL_TREE_SWAMP)
        voxel_tree_build_swamp(tree);
    else if (species == VOXEL_TREE_PALM)
        voxel_tree_build_palm(tree);
    else
        voxel_tree_build_cactus(tree);
    return ;
}

int32_t voxel_grow_tree(uint32_t sapling_block_id, uint64_t seed,
    voxel_tree_template_block *blocks_out, uint32_t capacity,
    uint32_t *count_out) noexcept
{
    voxel_tree_buffer tree;
    uint32_t species;
    uint32_t index;

    if (blocks_out == ft_nullptr || count_out == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (sapling_block_id == VOXEL_GENERATOR_SAPLING_OAK_BLOCK)
    {
        species = VOXEL_TREE_OAK;
        if (voxel_mix_u64(seed ^ UINT64_C(0x5851F42D4C957F2D)) % 100U < 12U)
            species = VOXEL_TREE_BIG_OAK;
    }
    else if (sapling_block_id == VOXEL_GENERATOR_SAPLING_BIRCH_BLOCK)
        species = VOXEL_TREE_BIRCH;
    else if (sapling_block_id == VOXEL_GENERATOR_SAPLING_PINE_BLOCK)
        species = VOXEL_TREE_PINE;
    else
        return (FT_ERR_INVALID_ARGUMENT);
    voxel_tree_build(tree, species, seed);
    if (tree.count > capacity)
        return (FT_ERR_OUT_OF_RANGE);
    index = 0U;
    while (index < tree.count)
    {
        blocks_out[index] = tree.blocks[index];
        index += 1U;
    }
    *count_out = tree.count;
    return (FT_ERR_SUCCESS);
}

/* Write a built tree. Blocks inside the chunk are written only where the world
 * is replaceable (so crowns settle around hills and neighbouring trunks instead
 * of the whole tree being rejected); blocks outside go through the cross-chunk
 * writer. Without a writer a tree that does not fit is skipped, never clipped. */
static int32_t voxel_tree_place(game_voxel_chunk &chunk,
    const voxel_tree_buffer &tree, int32_t local_origin_x,
    int32_t local_origin_y, int32_t local_origin_z,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const voxel_cross_chunk_callbacks &callbacks) noexcept
{
    constexpr uint32_t BATCH = 64U;
    game_voxel_generated_block batch[BATCH];
    uint32_t batch_count;
    uint32_t index;
    int32_t error_code;

    index = 0U;
    while (index < tree.count)
    {
        const int64_t target_x = static_cast<int64_t>(local_origin_x)
            + tree.blocks[index].offset_x;
        const int64_t target_y = static_cast<int64_t>(local_origin_y)
            + tree.blocks[index].offset_y;
        const int64_t target_z = static_cast<int64_t>(local_origin_z)
            + tree.blocks[index].offset_z;

        if (target_y >= GAME_VOXEL_CHUNK_HEIGHT)
            return (FT_ERR_SUCCESS);
        if ((target_x < 0 || target_x >= GAME_VOXEL_CHUNK_WIDTH
                || target_z < 0 || target_z >= GAME_VOXEL_CHUNK_DEPTH)
            && (callbacks.features_enabled == FT_FALSE
                || callbacks.writer == ft_nullptr))
            return (FT_ERR_SUCCESS);
        index += 1U;
    }
    batch_count = 0U;
    index = 0U;
    while (index < tree.count)
    {
        const int64_t target_x = static_cast<int64_t>(local_origin_x)
            + tree.blocks[index].offset_x;
        const int64_t target_y = static_cast<int64_t>(local_origin_y)
            + tree.blocks[index].offset_y;
        const int64_t target_z = static_cast<int64_t>(local_origin_z)
            + tree.blocks[index].offset_z;

        if (target_x >= 0 && target_x < GAME_VOXEL_CHUNK_WIDTH
            && target_z >= 0 && target_z < GAME_VOXEL_CHUNK_DEPTH)
        {
            batch[batch_count] = {static_cast<int32_t>(target_x),
                static_cast<int32_t>(target_y), static_cast<int32_t>(target_z),
                tree.blocks[index].block_id};
            batch_count += 1U;
            if (batch_count == BATCH)
            {
                error_code = chunk.write_generated_blocks_if(batch,
                    batch_count, voxel_block_is_replaceable);
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
                batch_count = 0U;
            }
        }
        else
        {
            error_code = callbacks.writer(
                world_block_origin_x + static_cast<int32_t>(target_x),
                static_cast<int32_t>(target_y),
                world_block_origin_z + static_cast<int32_t>(target_z),
                tree.blocks[index].block_id, callbacks.writer_data);
            if (error_code != FT_ERR_SUCCESS)
                return (error_code);
        }
        index += 1U;
    }
    if (batch_count != 0U)
        return (chunk.write_generated_blocks_if(batch, batch_count,
            voxel_block_is_replaceable));
    return (FT_ERR_SUCCESS);
}

/* Which biome's trees grow at a spot where biomes blend, weighted by the blend. */
static uint32_t voxel_sample_tree_biome(const voxel_generation_config &config,
    const voxel_biome_sample &sample, uint64_t seed_value) noexcept
{
    double total;
    double pick;
    double running;
    uint32_t index;
    uint32_t chosen;

    total = 0.0;
    index = 0U;
    while (index < sample.count)
    {
        if (config.biomes[sample.biome_indices[index]].allow_trees == FT_TRUE)
            total += sample.weights[index];
        index += 1U;
    }
    chosen = sample.biome_indices[0];
    if (total <= 0.0)
        return (chosen);
    pick = (static_cast<double>(voxel_mix_u64(seed_value
        ^ UINT64_C(0x1F83D9ABFB41BD6B)) % 100000U) / 100000.0) * total;
    running = 0.0;
    index = 0U;
    while (index < sample.count)
    {
        if (config.biomes[sample.biome_indices[index]].allow_trees == FT_TRUE)
        {
            chosen = sample.biome_indices[index];
            running += sample.weights[index];
            if (pick <= running)
                return (chosen);
        }
        index += 1U;
    }
    return (chosen);
}

static const voxel_tree_template *voxel_sample_tree_template(
    const voxel_generation_config &config,
    const voxel_biome_sample &sample, uint64_t seed_value)
{
    uint32_t index;
    uint32_t selected_biome;
    double tree_weight_total;
    double sample_value;
    double accumulated_weight;
    const voxel_tree_template *tree_template;

    tree_weight_total = 0.0;
    index = 0U;
    while (index < sample.count)
    {
        selected_biome = sample.biome_indices[index];
        if (config.biomes[selected_biome].allow_trees == FT_TRUE
            && (config.biomes[selected_biome].tree_template != ft_nullptr
                || config.biomes[selected_biome].tree_template_count > 0U))
            tree_weight_total += sample.weights[index];
        index += 1U;
    }
    if (tree_weight_total <= 0.0)
        return (ft_nullptr);
    selected_biome = sample.biome_indices[0];
    sample_value = static_cast<double>(voxel_mix_u64(seed_value)
        % 100000U) / 100000.0 * tree_weight_total;
    accumulated_weight = 0.0;
    index = 0U;
    while (index < sample.count)
    {
        selected_biome = sample.biome_indices[index];
        if (config.biomes[selected_biome].allow_trees == FT_TRUE
            && (config.biomes[selected_biome].tree_template != ft_nullptr
                || config.biomes[selected_biome].tree_template_count > 0U))
        {
            selected_biome = sample.biome_indices[index];
            accumulated_weight += sample.weights[index];
            if (sample_value <= accumulated_weight)
                break ;
        }
        index += 1U;
    }
    tree_template = config.biomes[selected_biome].tree_template;
    if (tree_template == ft_nullptr
        && config.biomes[selected_biome].tree_template_count > 0U)
    {
        tree_template = voxel_generation_config_get_tree_template(config,
            config.biomes[selected_biome].tree_template_indices[
                voxel_mix_u64(seed_value ^ VOXEL_FEATURE_TREE_SALT)
                    % config.biomes[selected_biome].tree_template_count]);
    }
    return (tree_template);
}

/* Per-biome terrain character, applied to the blended noise height of one
 * biome before the biomes are weighted together (so borders stay smooth). */
static double voxel_smooth_step(double value) noexcept
{
    if (value <= 0.0)
        return (0.0);
    if (value >= 1.0)
        return (1.0);
    return (value * value * (3.0 - 2.0 * value));
}

static double voxel_biome_shaped_height(uint32_t biome, uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z, double height) noexcept
{
    double mesa;
    double terrace_position;
    double terrace_floor;
    double terrace_fraction;
    double gorge_noise;
    double gorge_depth;
    int32_t warped_x;
    int32_t warped_z;
    double island_noise;
    double island_mask;

    if (biome == VOXEL_BIOME_CANYON)
    {
        /* Stepped mesas: quantise to terraces with short steep risers. */
        mesa = voxel_value_noise(seed_value ^ UINT64_C(0xA4093822299F31D0),
            world_block_x, world_block_z, 70) * 16.0;
        height += mesa;
        terrace_position = (height - 74.0) / 6.0;
        terrace_floor = std::floor(terrace_position);
        terrace_fraction = terrace_position - terrace_floor;
        terrace_position = terrace_floor
            + voxel_smooth_step((terrace_fraction - 0.30) / 0.25);
        height = 74.0 + terrace_position * 6.0;
        /* Narrow winding gorges cut down towards the canyon floor. */
        warped_x = world_block_x + static_cast<int32_t>(voxel_value_noise(
            seed_value ^ UINT64_C(0xC0AC29B7C97C50DD), world_block_x,
            world_block_z, 110) * 70.0);
        warped_z = world_block_z + static_cast<int32_t>(voxel_value_noise(
            seed_value ^ UINT64_C(0x3F84D5B5B5470917), world_block_x,
            world_block_z, 110) * 70.0);
        gorge_noise = voxel_value_noise(seed_value ^ UINT64_C(0x082EFA98EC4E6C89),
            warped_x, warped_z, 340);
        if (gorge_noise < 0.0)
            gorge_noise = -gorge_noise;
        gorge_depth = 1.0 - voxel_smooth_step(gorge_noise / 0.07);
        height = (height * (1.0 - gorge_depth)) + (75.0 * gorge_depth);
        return (height);
    }
    if (biome == VOXEL_BIOME_ISLAND)
    {
        /* A drowned basin with islands raised out of the sea floor. */
        island_noise = voxel_value_noise(seed_value ^ UINT64_C(0x452821E638D01377),
            world_block_x, world_block_z, 96)
            + (0.45 * voxel_value_noise(seed_value ^ UINT64_C(0xBE5466CF34E90C6C),
                world_block_x, world_block_z, 40));
        island_mask = voxel_smooth_step((island_noise - 0.02) / 0.55);
        return (height + (island_mask * 30.0));
    }
    return (height);
}

/* Rivers and lakes are carved into the terrain, below sea level, and the sea
 * fill then floods them. A river follows the zero contour of a domain-warped
 * noise field, so it meanders and runs on as a continuous channel. The raw
 * noise value is not a distance (it balloons where the field is flat), so it
 * is divided by the local gradient to estimate the distance in blocks to the
 * contour; that gives rivers of an even width. Both rivers and lakes fade out
 * in the highlands, where water would cut a ravine instead of a valley. */
static double voxel_river_noise_at(uint64_t seed_value, uint64_t warp_salt,
    uint64_t noise_salt, int32_t warped_x, int32_t warped_z,
    int32_t scale, int32_t detail_scale) noexcept
{
    double value;

    value = voxel_value_noise(seed_value ^ noise_salt, warped_x, warped_z,
        scale)
        + (0.4 * voxel_value_noise(seed_value ^ noise_salt
            ^ (warp_salt >> 1), warped_x, warped_z, detail_scale));
    if (value < 0.0)
        value = -value;
    return (value);
}

static double voxel_river_distance(uint64_t seed_value, uint64_t warp_salt,
    uint64_t noise_salt, int32_t world_block_x, int32_t world_block_z,
    int32_t scale, int32_t detail_scale) noexcept
{
    int32_t warped_x;
    int32_t warped_z;
    double center;
    double step_x;
    double step_z;
    double gradient;

    warped_x = world_block_x + static_cast<int32_t>(voxel_value_noise(
        seed_value ^ warp_salt, world_block_x, world_block_z, 260) * 150.0);
    warped_z = world_block_z + static_cast<int32_t>(voxel_value_noise(
        seed_value ^ (warp_salt * UINT64_C(0x9E3779B97F4A7C15)),
        world_block_x, world_block_z, 260) * 150.0);
    center = voxel_river_noise_at(seed_value, warp_salt, noise_salt,
        warped_x, warped_z, scale, detail_scale);
    step_x = voxel_river_noise_at(seed_value, warp_salt, noise_salt,
        warped_x + 5, warped_z, scale, detail_scale) - center;
    step_z = voxel_river_noise_at(seed_value, warp_salt, noise_salt,
        warped_x, warped_z + 5, scale, detail_scale) - center;
    gradient = std::sqrt((step_x * step_x) + (step_z * step_z)) / 5.0;
    /* A nearly flat field has no meaningful contour: treat it as far away. */
    if (gradient < 0.0005)
        gradient = 0.0005;
    return (center / gradient);
}

static double voxel_apply_waterways(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, double height, int32_t sea_level) noexcept
{
    double highland_fade;
    double spawn_distance;
    double spawn_strength;
    double river_bed;
    double main_distance;
    double branch_distance;
    double bank;
    double lake_noise;
    double lake_mask;
    double lake_bed;

    /* The spawn point is always dry: within 48 blocks of the origin, terrain is
     * lifted to at least three blocks above the sea, easing back to the
     * natural height by 128 blocks. Waterways stay out of the same area. */
    spawn_distance = std::sqrt(
        (static_cast<double>(world_block_x) * static_cast<double>(world_block_x))
        + (static_cast<double>(world_block_z) * static_cast<double>(world_block_z)));
    spawn_strength = 1.0 - voxel_smooth_step((spawn_distance - 48.0) / 80.0);
    if (spawn_strength > 0.0 && height < static_cast<double>(sea_level) + 3.0)
        height += ((static_cast<double>(sea_level) + 3.0) - height)
            * spawn_strength;
    /* Highland fade: full strength up to 88, none from 112. */
    highland_fade = (1.0 - voxel_smooth_step((height - 88.0) / 24.0))
        * (1.0 - spawn_strength);
    if (highland_fade <= 0.0)
        return (height);
    /* Channel floor four blocks under the sea; banks rise to the terrain.
     * Main rivers are about 14 blocks wide, branches about 7. */
    river_bed = static_cast<double>(sea_level) - 4.0;
    main_distance = voxel_river_distance(seed_value,
        UINT64_C(0xD1310BA698DFB5AC), UINT64_C(0xB8E1AFED6A267E96),
        world_block_x, world_block_z, 600, 230);
    branch_distance = voxel_river_distance(seed_value,
        UINT64_C(0x3F84D5B5B5470917), UINT64_C(0x9216D5D98979FB1B),
        world_block_x, world_block_z, 380, 150);
    bank = voxel_smooth_step((main_distance - 7.0) / 26.0);
    {
        const double branch_bank = voxel_smooth_step(
            (branch_distance - 3.5) / 16.0);

        if (branch_bank < bank)
            bank = branch_bank;
    }
    if (bank < 1.0 && height > river_bed)
    {
        const double carved = river_bed + ((height - river_bed) * bank);

        height = (height * (1.0 - highland_fade))
            + (carved * highland_fade);
    }
    /* Lakes: round-ish bowls where a broad noise field is high. */
    lake_noise = voxel_value_noise(seed_value ^ UINT64_C(0x24A19947B3916CF7),
        world_block_x, world_block_z, 170)
        + (0.5 * voxel_value_noise(seed_value ^ UINT64_C(0x0801F2E2858EFC16),
            world_block_x, world_block_z, 70));
    lake_mask = voxel_smooth_step((lake_noise - 0.55) / 0.4);
    if (lake_mask > 0.0)
    {
        lake_bed = static_cast<double>(sea_level) - 2.0
            - (lake_mask * 8.0);
        if (height > lake_bed)
        {
            const double bowl = (height * (1.0 - lake_mask))
                + (lake_bed * lake_mask);

            height = (height * (1.0 - highland_fade))
                + (bowl * highland_fade);
        }
    }
    return (height);
}

static void voxel_biome_height_extent(uint32_t biome, int32_t *below,
    int32_t *above) noexcept
{
    *below = 0;
    *above = 0;
    if (biome == VOXEL_BIOME_CANYON)
    {
        *below = 24;
        *above = 26;
    }
    else if (biome == VOXEL_BIOME_ISLAND)
        *above = 34;
    return ;
}

static int32_t voxel_height_from_biomes(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_biome_sample &sample,
    const voxel_generation_config &config) noexcept
{
    if (sample.count == 0U)
        return (0);
    int32_t large_scale = config.large_noise_scale;
    if (large_scale <= 0)
        large_scale = VOXEL_HEIGHTMAP_LARGE_SCALE;
    int32_t detail_scale = config.detail_noise_scale;
    if (detail_scale <= 0)
        detail_scale = VOXEL_HEIGHTMAP_DETAIL_SCALE;
    const double large_noise = voxel_value_noise(seed_value, world_block_x, world_block_z,
        large_scale);
    const double detail_noise = voxel_value_noise(seed_value ^ UINT64_C(0xA5A5A5A5A5A5A5A5),
        world_block_x, world_block_z, detail_scale);
    double erosion_noise = 0.0;
    if (config.enable_erosion == FT_TRUE)
        erosion_noise = voxel_value_noise(seed_value ^ UINT64_C(0xBB67AE8584CAA73B),
            world_block_x, world_block_z, config.erosion_noise_scale);
    ft_bool have_mountain_noise = FT_FALSE;
    voxel_mountain_height_adjustment mountain = {};
    double height_accumulator = 0.0;
    uint32_t index = 0U;
    while (index < sample.count)
    {
        const voxel_biome_definition &biome = config.biomes[sample.biome_indices[index]];
        const double variation = static_cast<double>(biome.profile.height_variation);
        double total_noise = (large_noise * variation)
            + (detail_noise * variation * static_cast<double>(config.detail_noise_percent) / 100.0);
        if (config.enable_mountain_ridges == FT_TRUE && biome.allow_mountain_ridges == FT_TRUE)
        {
            if (have_mountain_noise == FT_FALSE)
            {
                mountain = voxel_mountain_height_noise(seed_value, world_block_x, world_block_z,
                    config);
                have_mountain_noise = FT_TRUE;
            }
            const double mountain_strength = static_cast<double>(config.mountain_ridge_strength);
            total_noise += mountain.region_mask * mountain_strength
                * (1.5 + (mountain.ridge_shape * 1.5));
            total_noise -= mountain.valley_shape * mountain_strength * 0.65;
        }
        if (erosion_noise > 0.0)
            total_noise -= erosion_noise * static_cast<double>(config.erosion_strength);
        double biome_height = static_cast<double>(biome.profile.surface_height)
            + total_noise;
        if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT)
            biome_height = voxel_biome_shaped_height(
                sample.biome_indices[index], seed_value, world_block_x,
                world_block_z, biome_height);
        height_accumulator += biome_height * sample.weights[index];
        ++index;
    }
    if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT)
        height_accumulator = voxel_apply_waterways(seed_value, world_block_x,
            world_block_z, height_accumulator, config.sea_level);
    return (static_cast<int32_t>(std::floor(height_accumulator)));
}

static int32_t voxel_estimate_slope(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept
{
    int32_t height_west;
    int32_t height_east;
    int32_t height_north;
    int32_t height_south;
    int32_t slope_x;
    int32_t slope_z;

    height_west = voxel_sample_height(seed_value, world_block_x - 1,
        world_block_z, config);
    height_east = voxel_sample_height(seed_value, world_block_x + 1,
        world_block_z, config);
    height_north = voxel_sample_height(seed_value, world_block_x,
        world_block_z - 1, config);
    height_south = voxel_sample_height(seed_value, world_block_x,
        world_block_z + 1, config);
    slope_x = height_east - height_west;
    if (slope_x < 0)
        slope_x = -slope_x;
    slope_z = height_south - height_north;
    if (slope_z < 0)
        slope_z = -slope_z;
    return (slope_x + slope_z);
}

struct voxel_height_range
{
    int32_t minimum;
    int32_t maximum;
};

static voxel_height_range voxel_height_range_for_config(
    const voxel_generation_config &config) noexcept
{
    uint32_t biome_index;
    int32_t minimum_height;
    int32_t maximum_height;
    int32_t candidate_minimum;
    int32_t candidate_maximum;
    int32_t extent_below;
    int32_t extent_above;

    extent_below = 0;
    extent_above = 0;
    if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT)
        voxel_biome_height_extent(0U, &extent_below, &extent_above);
    minimum_height = config.biomes[0].profile.surface_height
        - config.biomes[0].profile.height_variation
        - (config.biomes[0].profile.height_variation / 2);
    maximum_height = config.biomes[0].profile.surface_height
        + config.biomes[0].profile.height_variation
        + (config.biomes[0].profile.height_variation / 2);
    minimum_height -= extent_below;
    maximum_height += extent_above;
    biome_index = 1U;
    while (biome_index < config.biome_count)
    {
        extent_below = 0;
        extent_above = 0;
        if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT)
            voxel_biome_height_extent(biome_index, &extent_below,
                &extent_above);
        candidate_minimum = config.biomes[biome_index].profile.surface_height
            - config.biomes[biome_index].profile.height_variation
            - (config.biomes[biome_index].profile.height_variation / 2)
            - extent_below;
        candidate_maximum = config.biomes[biome_index].profile.surface_height
            + config.biomes[biome_index].profile.height_variation
            + (config.biomes[biome_index].profile.height_variation / 2)
            + extent_above;
        if (candidate_minimum < minimum_height)
            minimum_height = candidate_minimum;
        if (candidate_maximum > maximum_height)
            maximum_height = candidate_maximum;
        biome_index += 1U;
    }
    return (voxel_height_range{minimum_height, maximum_height});
}

static int32_t voxel_sample_height(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, const voxel_generation_config &config) noexcept
{
    if (config.biome_selector != ft_nullptr)
        (void)voxel_select_biome(config, seed_value, world_block_x, world_block_z);
    voxel_biome_sample sample;
    voxel_sample_biomes(config, seed_value, world_block_x, world_block_z, &sample);
    const int32_t height = voxel_height_from_biomes(seed_value, world_block_x, world_block_z, sample, config);
    const voxel_height_range range = voxel_height_range_for_config(config);
    return (std::clamp(height, range.minimum, range.maximum));
}

static void voxel_prepare_height_samples(uint64_t seed_value,
    int32_t origin_x, int32_t origin_z, const voxel_generation_config &config,
    voxel_column_cache *columns, int32_t *heights) noexcept
{
    const voxel_height_range range = voxel_height_range_for_config(config);
    // Only the built-in selector uses this grid and can reuse site selections.
    voxel_biome_site_cache site_cache;
    const ft_bool cache_sites = config.enable_biome_transitions != FT_FALSE
        && config.biome_transition_noise_strength != 0U
        && origin_x > INT32_MIN && origin_x <= INT32_MAX - GAME_VOXEL_CHUNK_WIDTH
        && origin_z > INT32_MIN && origin_z <= INT32_MAX - GAME_VOXEL_CHUNK_DEPTH;
    if (cache_sites == FT_TRUE)
        voxel_prepare_biome_sites(site_cache, config, seed_value, origin_x, origin_z);
    int32_t z = -1;
    while (z <= GAME_VOXEL_CHUNK_DEPTH)
    {
        int32_t x = -1;
        while (x <= GAME_VOXEL_CHUNK_WIDTH)
        {
            voxel_biome_sample border_sample;
            voxel_biome_sample *sample = &border_sample;
            if (x >= 0 && x < GAME_VOXEL_CHUNK_WIDTH && z >= 0 && z < GAME_VOXEL_CHUNK_DEPTH)
                sample = &columns[z * GAME_VOXEL_CHUNK_WIDTH + x].biome_sample;
            if (cache_sites == FT_TRUE)
                voxel_sample_biomes<FT_TRUE>(config, seed_value, origin_x + x, origin_z + z,
                    sample, &site_cache);
            else
                voxel_sample_biomes(config, seed_value, origin_x + x, origin_z + z, sample);
            const int32_t height = voxel_height_from_biomes(seed_value, origin_x + x,
                origin_z + z, *sample, config);
            heights[(z + 1) * VOXEL_HEIGHT_SAMPLE_WIDTH + x + 1]
                = std::clamp(height, range.minimum, range.maximum);
            x += 1;
        }
        z += 1;
    }
    return ;
}

template <ft_bool ReuseHeights>
static int32_t voxel_smooth_heightfield(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z, const voxel_generation_config &config,
    [[maybe_unused]] const int32_t *heights, [[maybe_unused]] int32_t local_x,
    [[maybe_unused]] int32_t local_z) noexcept
{
    int32_t offset_x;
    int32_t offset_z;
    int32_t sample_count;
    int32_t weighted_height;
    int32_t sample_height;
    int32_t sample_weight;

    offset_z = -VOXEL_HEIGHTMAP_SMOOTH_RADIUS;
    sample_count = 0;
    weighted_height = 0;
    while (offset_z <= VOXEL_HEIGHTMAP_SMOOTH_RADIUS)
    {
        offset_x = -VOXEL_HEIGHTMAP_SMOOTH_RADIUS;
        while (offset_x <= VOXEL_HEIGHTMAP_SMOOTH_RADIUS)
        {
            if constexpr (ReuseHeights == FT_TRUE)
            {
                const int32_t sample_x = local_x + offset_x + 1;
                const int32_t sample_z = local_z + offset_z + 1;
                if (static_cast<uint32_t>(sample_x) < VOXEL_HEIGHT_SAMPLE_WIDTH
                    && static_cast<uint32_t>(sample_z) < VOXEL_HEIGHT_SAMPLE_DEPTH)
                    sample_height = heights[sample_z * VOXEL_HEIGHT_SAMPLE_WIDTH + sample_x];
                else
                    sample_height = voxel_sample_height(seed_value, world_block_x + offset_x,
                        world_block_z + offset_z, config);
            }
            else
                sample_height = voxel_sample_height(seed_value, world_block_x + offset_x,
                    world_block_z + offset_z, config);
            if (offset_x == 0 && offset_z == 0)
                sample_weight = 4;
            else if (offset_x == 0 || offset_z == 0)
                sample_weight = 2;
            else
                sample_weight = 1;
            weighted_height += sample_height * sample_weight;
            sample_count += sample_weight;
            offset_x += 1;
        }
        offset_z += 1;
    }
    if (sample_count <= 0)
        return (voxel_sample_height(seed_value, world_block_x,
            world_block_z, config));
    return (weighted_height / sample_count);
}

static ft_bool voxel_should_place_feature(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z, uint64_t salt,
    uint64_t threshold) noexcept
{
    uint64_t feature_seed;

    if (threshold == 0U)
        return (FT_FALSE);
    if (threshold >= 100U)
        return (FT_TRUE);
    feature_seed = voxel_feature_seed(seed_value, world_block_x,
        world_block_z, salt);
    if ((feature_seed % 100U) < threshold)
        return (FT_TRUE);
    return (FT_FALSE);
}

static int32_t voxel_write_snow_cap(game_voxel_chunk &chunk, int32_t local_x,
    int32_t column_height, int32_t local_z, const voxel_layer_config &layers,
    game_voxel_generated_column_block *column_blocks) noexcept
{
    if (column_height < 0)
        return (FT_ERR_SUCCESS);
    if (column_height >= GAME_VOXEL_CHUNK_HEIGHT)
        return (FT_ERR_OUT_OF_RANGE);
    const uint32_t count = std::min(layers.snow_cap_depth,
        static_cast<uint32_t>(column_height + 1));
    uint32_t index = 0U;
    while (index < count)
    {
        column_blocks[index] = {column_height - static_cast<int32_t>(index),
            layers.snow_cap_block_id};
        index += 1U;
    }
    return (chunk.write_generated_column(local_x, local_z, column_blocks, count));
}

static uint32_t voxel_ground_cover_block_for_biome(uint32_t biome,
    uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z) noexcept
{
    uint64_t variant_seed;
    uint32_t variant;

    variant_seed = voxel_feature_seed(seed_value, world_block_x,
        world_block_z, VOXEL_FEATURE_GROUND_COVER_VARIANT_SALT);
    variant = static_cast<uint32_t>(variant_seed % 100U);
    if (biome == VOXEL_BIOME_DESERT)
    {
        if (variant < 60U)
            return (VOXEL_GENERATOR_DEAD_BUSH_BLOCK);
        return (VOXEL_GENERATOR_SHRUB_BLOCK);
    }
    if (biome == VOXEL_BIOME_SNOW || biome == VOXEL_BIOME_MOUNTAINS)
        return (VOXEL_GENERATOR_DEAD_BUSH_BLOCK);
    if (biome == VOXEL_BIOME_CANYON)
    {
        if (variant < 70U)
            return (VOXEL_GENERATOR_DEAD_BUSH_BLOCK);
        return (VOXEL_GENERATOR_SHRUB_BLOCK);
    }
    if (biome == VOXEL_BIOME_SWAMP)
    {
        if (variant < 30U)
            return (VOXEL_GENERATOR_BROWN_MUSHROOM_BLOCK);
        if (variant < 45U)
            return (VOXEL_GENERATOR_RED_MUSHROOM_BLOCK);
        if (variant < 75U)
            return (VOXEL_GENERATOR_FERN_BLOCK);
        if (variant < 92U)
            return (VOXEL_GENERATOR_TALL_GRASS_BLOCK);
        return (VOXEL_GENERATOR_RED_FLOWER_BLOCK);
    }
    if (biome == VOXEL_BIOME_SEQUOIA_FOREST)
    {
        if (variant < 50U)
            return (VOXEL_GENERATOR_FERN_BLOCK);
        if (variant < 68U)
            return (VOXEL_GENERATOR_BROWN_MUSHROOM_BLOCK);
        if (variant < 78U)
            return (VOXEL_GENERATOR_RED_MUSHROOM_BLOCK);
        if (variant < 94U)
            return (VOXEL_GENERATOR_TALL_GRASS_BLOCK);
        return (VOXEL_GENERATOR_SHRUB_BLOCK);
    }
    if (biome == VOXEL_BIOME_SAVANNA)
    {
        if (variant < 70U)
            return (VOXEL_GENERATOR_TALL_GRASS_BLOCK);
        if (variant < 82U)
            return (VOXEL_GENERATOR_YELLOW_FLOWER_BLOCK);
        if (variant < 92U)
            return (VOXEL_GENERATOR_DEAD_BUSH_BLOCK);
        return (VOXEL_GENERATOR_SHRUB_BLOCK);
    }
    if (biome == VOXEL_BIOME_ISLAND)
    {
        if (variant < 30U)
            return (VOXEL_GENERATOR_TALL_GRASS_BLOCK);
        if (variant < 50U)
            return (VOXEL_GENERATOR_RED_FLOWER_BLOCK);
        if (variant < 70U)
            return (VOXEL_GENERATOR_YELLOW_FLOWER_BLOCK);
        if (variant < 80U)
            return (VOXEL_GENERATOR_FERN_BLOCK);
        return (VOXEL_GENERATOR_SHRUB_BLOCK);
    }
    if (variant < 25U)
        return (VOXEL_GENERATOR_RED_FLOWER_BLOCK);
    if (variant < 45U)
        return (VOXEL_GENERATOR_YELLOW_FLOWER_BLOCK);
    if (variant < 65U)
        return (VOXEL_GENERATOR_TALL_GRASS_BLOCK);
    if (variant < 80U)
        return (VOXEL_GENERATOR_FERN_BLOCK);
    if (variant < 88U)
        return (VOXEL_GENERATOR_RED_MUSHROOM_BLOCK);
    if (variant < 96U)
        return (VOXEL_GENERATOR_BROWN_MUSHROOM_BLOCK);
    return (VOXEL_GENERATOR_SHRUB_BLOCK);
}

static double voxel_cave_noise(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_y, int32_t world_block_z,
    int32_t scale, uint64_t salt) noexcept
{
    uint64_t layer_seed;
    int32_t layer_y;

    layer_y = voxel_floor_div(world_block_y, scale);
    layer_seed = seed_value ^ salt
        ^ (static_cast<uint64_t>(layer_y) * UINT64_C(0x9E3779B97F4A7C15));
    return (voxel_value_noise(layer_seed,
        world_block_x + (world_block_y * 13),
        world_block_z - (world_block_y * 7), scale));
}

static constexpr int32_t VOXEL_CAVE_CACHE_WIDTH =
    (GAME_VOXEL_CHUNK_WIDTH - 1 + VOXEL_CAVE_CELL_SIZE - 1) / VOXEL_CAVE_CELL_SIZE + 3;
static constexpr int32_t VOXEL_CAVE_CACHE_DEPTH =
    (GAME_VOXEL_CHUNK_DEPTH - 1 + VOXEL_CAVE_CELL_SIZE - 1) / VOXEL_CAVE_CELL_SIZE + 3;
static constexpr int32_t VOXEL_CAVE_CACHE_HEIGHT =
    (GAME_VOXEL_CHUNK_HEIGHT - 1) / VOXEL_CAVE_CELL_SIZE + 3;

struct voxel_cave_room
{
    int64_t center_x;
    int64_t center_z;
    int32_t center_y;
    uint8_t radius;
    ft_bool entrance;
};

struct voxel_cave_room_cache
{
    int32_t first_x;
    int32_t first_z;
    voxel_cave_room rooms[VOXEL_CAVE_CACHE_HEIGHT][VOXEL_CAVE_CACHE_DEPTH][VOXEL_CAVE_CACHE_WIDTH];
};

static void voxel_prepare_cave_rooms(voxel_cave_room_cache &cache,
    uint64_t seed, int32_t origin_x, int32_t origin_z,
    const voxel_underground_structure_config &config) noexcept
{
    cache.first_x = voxel_floor_div(origin_x, VOXEL_CAVE_CELL_SIZE) - 1;
    cache.first_z = voxel_floor_div(origin_z, VOXEL_CAVE_CELL_SIZE) - 1;
    const uint64_t height_range = static_cast<uint64_t>(
        static_cast<int64_t>(config.maximum_height) - config.minimum_height + 1);
    int32_t y = 0;
    while (y < VOXEL_CAVE_CACHE_HEIGHT)
    {
        int32_t z = 0;
        while (z < VOXEL_CAVE_CACHE_DEPTH)
        {
            int32_t x = 0;
            while (x < VOXEL_CAVE_CACHE_WIDTH)
            {
                voxel_cave_room &room = cache.rooms[y][z][x];
                const int32_t cell_x = cache.first_x + x;
                const int32_t cell_y = y - 1;
                const int32_t cell_z = cache.first_z + z;
                const uint64_t candidate = voxel_mix_u64(seed
                    ^ static_cast<uint64_t>(cell_x) * UINT64_C(0x9E3779B97F4A7C15)
                    ^ static_cast<uint64_t>(cell_y) * UINT64_C(0xC2B2AE3D27D4EB4F)
                    ^ static_cast<uint64_t>(cell_z) * UINT64_C(0x165667B19E3779F9)
                    ^ UINT64_C(0xCA7E700D));
                room.radius = 0U;
                if (candidate % 100U < config.cave_room_chance_percent)
                {
                    room.center_x = static_cast<int64_t>(cell_x) * VOXEL_CAVE_CELL_SIZE + 2
                        + static_cast<int32_t>((candidate >> 8U) % (VOXEL_CAVE_CELL_SIZE - 4));
                    room.center_z = static_cast<int64_t>(cell_z) * VOXEL_CAVE_CELL_SIZE + 2
                        + static_cast<int32_t>((candidate >> 16U) % (VOXEL_CAVE_CELL_SIZE - 4));
                    room.center_y = static_cast<int32_t>(config.minimum_height
                        + static_cast<int64_t>((candidate >> 24U) % height_range));
                    if (config.enable_cavern_rooms == FT_TRUE
                        && (candidate >> 48U) % 100U < config.cavern_room_chance_percent)
                        room.radius = static_cast<uint8_t>(config.cavern_room_radius);
                    else if ((candidate >> 32U) % 100U < config.cave_large_chance_percent)
                        room.radius = static_cast<uint8_t>(config.cave_large_radius);
                    else
                        room.radius = static_cast<uint8_t>(config.cave_small_radius);
                    room.entrance = ((candidate >> 40U) % 100U < config.cave_entrance_chance_percent);
                }
                x += 1;
            }
            z += 1;
        }
        y += 1;
    }
    return ;
}

static ft_bool voxel_should_carve_ravine(uint64_t seed,
    int32_t x, int32_t y, int32_t z, int32_t surface_height,
    const voxel_underground_structure_config &config) noexcept
{
    if (y < config.minimum_height || y > config.maximum_height)
        return (FT_FALSE);
    int32_t surface_margin = VOXEL_CAVE_SURFACE_MARGIN;
    if (config.ravine_depth > 0U)
        surface_margin = static_cast<int32_t>(config.ravine_depth);
    if (y < surface_height - surface_margin && voxel_cave_noise(seed, x, y, z,
            VOXEL_CAVE_PRIMARY_SCALE, VOXEL_CAVE_PRIMARY_SALT) > 0.34)
    {
        const double threshold = -0.12 + static_cast<double>(config.ravine_width) * 0.04;
        if (voxel_cave_noise(seed, x, y, z, VOXEL_CAVE_DETAIL_SCALE,
                VOXEL_CAVE_DETAIL_SALT) > threshold)
            return (FT_TRUE);
    }
    return (FT_FALSE);
}

/* Wormhole tunnels. Two independent smooth 3D noise fields are each close to
 * zero on a thin sheet; where both sheets meet they cross in a curve, and the
 * blocks within a small distance of that curve form a winding tunnel with a
 * round cross-section. The fields are stretched horizontally, so tunnels run
 * mostly sideways and climb or fall gently. */
static double voxel_worm_noise(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_y, int32_t world_block_z, int32_t horizontal_scale,
    int32_t vertical_scale) noexcept
{
    const int32_t cell_x = voxel_floor_div(world_block_x, horizontal_scale);
    const int32_t cell_y = voxel_floor_div(world_block_y, vertical_scale);
    const int32_t cell_z = voxel_floor_div(world_block_z, horizontal_scale);
    const double fraction_x = voxel_smooth_factor(static_cast<double>(
        world_block_x - cell_x * horizontal_scale)
        / static_cast<double>(horizontal_scale));
    const double fraction_y = voxel_smooth_factor(static_cast<double>(
        world_block_y - cell_y * vertical_scale)
        / static_cast<double>(vertical_scale));
    const double fraction_z = voxel_smooth_factor(static_cast<double>(
        world_block_z - cell_z * horizontal_scale)
        / static_cast<double>(horizontal_scale));
    double corner[2][2][2];
    int32_t offset_x;
    int32_t offset_y;
    int32_t offset_z;

    offset_z = 0;
    while (offset_z < 2)
    {
        offset_y = 0;
        while (offset_y < 2)
        {
            offset_x = 0;
            while (offset_x < 2)
            {
                const uint64_t mixed = voxel_mix_u64(seed_value
                    ^ (static_cast<uint64_t>(cell_x + offset_x)
                        * UINT64_C(0x9E3779B97F4A7C15))
                    ^ (static_cast<uint64_t>(cell_y + offset_y)
                        * UINT64_C(0xC2B2AE3D27D4EB4F))
                    ^ (static_cast<uint64_t>(cell_z + offset_z)
                        * UINT64_C(0x165667B19E3779F9)));

                corner[offset_z][offset_y][offset_x] = (static_cast<double>(
                    mixed >> 11) * (2.0 / 9007199254740992.0)) - 1.0;
                offset_x += 1;
            }
            offset_y += 1;
        }
        offset_z += 1;
    }
    return (voxel_lerp(
        voxel_lerp(voxel_lerp(corner[0][0][0], corner[0][0][1], fraction_x),
            voxel_lerp(corner[0][1][0], corner[0][1][1], fraction_x),
            fraction_y),
        voxel_lerp(voxel_lerp(corner[1][0][0], corner[1][0][1], fraction_x),
            voxel_lerp(corner[1][1][0], corner[1][1][1], fraction_x),
            fraction_y),
        fraction_z));
}

static const uint64_t VOXEL_WORM_FIRST_SALT = UINT64_C(0x6C62272E07BB0142);
static const uint64_t VOXEL_WORM_SECOND_SALT = UINT64_C(0x62B821756295C58D);
static const uint64_t VOXEL_WORM_THIRD_SALT = UINT64_C(0xA0761D6478BD642F);
static const uint64_t VOXEL_WORM_FOURTH_SALT = UINT64_C(0xE7037ED1A0B428DB);
static const uint64_t VOXEL_WORM_ENTRANCE_SALT = UINT64_C(0x2545F4914F6CDD1D);
static const int32_t VOXEL_WORM_MINIMUM_Y = 6;
static const int32_t VOXEL_WORM_BURIED_MARGIN = 5;

/* Entrances: tunnels may reach the surface only inside sparse zones, so most
 * of the land stays intact while some hillsides and meadows open into caves. */
static ft_bool voxel_worm_entrance_zone(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z) noexcept
{
    const double zone = voxel_value_noise(seed_value ^ VOXEL_WORM_ENTRANCE_SALT,
        world_block_x, world_block_z, 150)
        + (0.5 * voxel_value_noise(seed_value ^ VOXEL_WORM_ENTRANCE_SALT
            ^ UINT64_C(0x9E3779B97F4A7C15), world_block_x, world_block_z, 60));

    if (zone > 0.5)
        return (FT_TRUE);
    return (FT_FALSE);
}

static ft_bool voxel_worm_carves(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_y, int32_t world_block_z, int32_t surface_height,
    ft_bool may_reach_surface) noexcept
{
    int32_t highest;
    double first;
    double second;

    highest = surface_height - VOXEL_WORM_BURIED_MARGIN;
    if (may_reach_surface == FT_TRUE)
        highest = surface_height;
    if (world_block_y < VOXEL_WORM_MINIMUM_Y || world_block_y > highest)
        return (FT_FALSE);
    /* Two independent tunnel systems at different scales, so tunnels both
     * cross and branch. Each is the meeting of two noise sheets. */
    first = voxel_worm_noise(seed_value ^ VOXEL_WORM_FIRST_SALT, world_block_x,
        world_block_y, world_block_z, 84, 44);
    if (first >= -0.085 && first <= 0.085)
    {
        second = voxel_worm_noise(seed_value ^ VOXEL_WORM_SECOND_SALT,
            world_block_x, world_block_y, world_block_z, 84, 44);
        if (second >= -0.085 && second <= 0.085)
            return (FT_TRUE);
    }
    first = voxel_worm_noise(seed_value ^ VOXEL_WORM_THIRD_SALT, world_block_x,
        world_block_y, world_block_z, 60, 34);
    if (first >= -0.07 && first <= 0.07)
    {
        second = voxel_worm_noise(seed_value ^ VOXEL_WORM_FOURTH_SALT,
            world_block_x, world_block_y, world_block_z, 60, 34);
        if (second >= -0.07 && second <= 0.07)
            return (FT_TRUE);
    }
    return (FT_FALSE);
}

static void voxel_mark_room_column(ft_bool *carved, const voxel_cave_room &room,
    int32_t x, int32_t z, int32_t first_y, int32_t last_y, int32_t room_ceiling,
    uint32_t entrance_radius) noexcept
{
    if (room.radius == 0U)
        return ;
    const int64_t delta_x = x - room.center_x;
    const int64_t delta_z = z - room.center_z;
    const int64_t planar_distance = delta_x * delta_x + delta_z * delta_z;
    const int64_t radius_squared_at_column = room.radius * room.radius - planar_distance;
    if (radius_squared_at_column >= 0 && first_y <= room_ceiling)
    {
        const int32_t vertical_radius = static_cast<int32_t>(
            std::sqrt(static_cast<double>(radius_squared_at_column)));
        const int64_t first_room_y = std::max<int64_t>(first_y,
            static_cast<int64_t>(room.center_y) - vertical_radius);
        const int64_t last_room_y = std::min<int64_t>(std::min(last_y, room_ceiling),
            static_cast<int64_t>(room.center_y) + vertical_radius);
        if (first_room_y <= last_room_y)
            std::fill(carved + first_room_y, carved + last_room_y + 1, FT_TRUE);
    }
    if (room.entrance == FT_TRUE
        && planar_distance <= entrance_radius * entrance_radius)
    {
        const int32_t first_entrance_y = std::max(first_y, room.center_y);
        if (first_entrance_y <= last_y)
            std::fill(carved + first_entrance_y, carved + last_y + 1, FT_TRUE);
    }
    return ;
}

static void voxel_prepare_cave_column(ft_bool *carved, const voxel_cave_room_cache &cache,
    int32_t x, int32_t z, int32_t surface_height,
    const voxel_underground_structure_config &config) noexcept
{
    const int32_t minimum_y = std::max(VOXEL_BEDROCK_FLOOR_Y + 1, config.minimum_height);
    const int32_t maximum_y = surface_height - 1;
    if (minimum_y > maximum_y)
        return ;
    const int32_t first_x = voxel_floor_div(x, VOXEL_CAVE_CELL_SIZE) - 1 - cache.first_x;
    const int32_t first_z = voxel_floor_div(z, VOXEL_CAVE_CELL_SIZE) - 1 - cache.first_z;
    const int32_t last_room = maximum_y / VOXEL_CAVE_CELL_SIZE + 2;
    const int32_t room_ceiling = surface_height - VOXEL_CAVE_SURFACE_MARGIN - 1;
    int32_t index_y = minimum_y / VOXEL_CAVE_CELL_SIZE;
    while (index_y <= last_room)
    {
        // The room is considered from its own vertical cell and the adjacent cells.
        const int32_t first_y = std::max(minimum_y, (index_y - 2) * VOXEL_CAVE_CELL_SIZE);
        const int32_t last_y = std::min(maximum_y, (index_y + 1) * VOXEL_CAVE_CELL_SIZE - 1);
        int32_t index_z = first_z;
        while (index_z < first_z + 3)
        {
            int32_t index_x = first_x;
            while (index_x < first_x + 3)
            {
                voxel_mark_room_column(carved, cache.rooms[index_y][index_z][index_x],
                    x, z, first_y, last_y, room_ceiling, config.cave_entrance_radius);
                index_x += 1;
            }
            index_z += 1;
        }
        index_y += 1;
    }
    return ;
}

static uint8_t voxel_surface_water_kind(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    const voxel_generation_config &config) noexcept
{
    double river_noise;
    uint64_t lake_region_seed;
    int32_t lake_region_size;
    int32_t lake_region_x;
    int32_t lake_region_z;
    int32_t lake_center_x;
    int32_t lake_center_z;
    int32_t lake_radius;
    int32_t lake_jitter_range;
    int32_t distance_x;
    int32_t distance_z;

    if (voxel_should_place_feature(seed_value, world_block_x, world_block_z,
            VOXEL_FEATURE_WATER_SALT, config.water_chance_percent)
        == FT_TRUE)
        return (VOXEL_SURFACE_WATER_LEGACY);
    if (config.fluids.enable_rivers == FT_TRUE)
    {
        river_noise = voxel_value_noise(seed_value ^ UINT64_C(
            0x3C6EF372FE94F82B), world_block_x, world_block_z,
            config.fluids.river_noise_scale);
        if (river_noise < 0.0)
            river_noise = -river_noise;
        if (river_noise < (0.04 + (static_cast<double>(
                config.fluids.river_width) * 0.01)))
            return (VOXEL_SURFACE_WATER_RIVER);
    }
    if (config.fluids.enable_lakes == FT_TRUE)
    {
        lake_region_size = config.fluids.lake_noise_scale;
        if (lake_region_size < 8)
            lake_region_size = 8;
        lake_region_x = voxel_floor_division(world_block_x,
            lake_region_size) * lake_region_size;
        lake_region_z = voxel_floor_division(world_block_z,
            lake_region_size) * lake_region_size;
        lake_region_seed = voxel_feature_seed(seed_value, lake_region_x,
            lake_region_z, VOXEL_FEATURE_WATER_SALT
                ^ UINT64_C(0xA54FF53A5F1D36F1));
        if ((lake_region_seed % 100U) < config.fluids.lake_chance_percent)
        {
            lake_jitter_range = lake_region_size / 5;
            if (lake_jitter_range < 1)
                lake_jitter_range = 1;
            lake_center_x = lake_region_x + (lake_region_size / 2)
                + static_cast<int32_t>((lake_region_seed >> 8)
                    % static_cast<uint64_t>(lake_jitter_range * 2 + 1))
                - lake_jitter_range;
            lake_center_z = lake_region_z + (lake_region_size / 2)
                + static_cast<int32_t>((lake_region_seed >> 16)
                    % static_cast<uint64_t>(lake_jitter_range * 2 + 1))
                - lake_jitter_range;
            lake_radius = lake_region_size / 4
                + static_cast<int32_t>((lake_region_seed >> 24) % 3U);
            if (lake_radius < 3)
                lake_radius = 3;
            distance_x = world_block_x - lake_center_x;
            distance_z = world_block_z - lake_center_z;
            if (distance_x * distance_x + distance_z * distance_z
                    <= lake_radius * lake_radius)
                return (VOXEL_SURFACE_WATER_LAKE);
        }
    }
    return (VOXEL_SURFACE_WATER_NONE);
}

static int32_t voxel_surface_water_level(uint8_t water_kind,
    int32_t sea_level) noexcept
{
    if (water_kind == VOXEL_SURFACE_WATER_RIVER)
        return (sea_level - 1);
    if (water_kind == VOXEL_SURFACE_WATER_LAKE)
        return (sea_level - 2);
    return (sea_level);
}

static uint32_t voxel_surface_water_max_depth(uint8_t water_kind,
    const voxel_generation_config &config) noexcept
{
    if (water_kind == VOXEL_SURFACE_WATER_OCEAN)
        return (static_cast<uint32_t>(GAME_VOXEL_CHUNK_HEIGHT));
    if (water_kind == VOXEL_SURFACE_WATER_RIVER)
        return (config.fluids.surface_river_depth);
    return (config.fluids.surface_lake_depth);
}

static ft_bool voxel_surface_water_accepts_block(int32_t y, uint32_t block_id,
    const void *user_data) noexcept
{
    if (y == *static_cast<const int32_t *>(user_data))
        return (voxel_block_is_solid(block_id));
    return (block_id == VOXEL_GENERATOR_AIR_BLOCK || voxel_block_is_liquid(block_id) == FT_TRUE);
}

static inline uint64_t voxel_surface_water_feature_id(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, uint8_t kind, const voxel_generation_config &config) noexcept
{
    int32_t feature_cell_size = config.fluids.lake_noise_scale;
    if (kind == VOXEL_SURFACE_WATER_RIVER)
        feature_cell_size = config.fluids.river_noise_scale;
    if (feature_cell_size > 0)
    {
        world_block_x = voxel_floor_division(world_block_x, feature_cell_size) * feature_cell_size;
        world_block_z = voxel_floor_division(world_block_z, feature_cell_size) * feature_cell_size;
    }
    return (voxel_feature_seed(seed_value, world_block_x, world_block_z,
        VOXEL_FEATURE_WATER_SALT ^ static_cast<uint64_t>(kind)));
}

static inline ft_bool voxel_surface_water_matches(const voxel_column_cache &column,
    uint8_t expected_kind, uint64_t expected_feature_id) noexcept
{
    return (column.has_surface_water == FT_TRUE && column.surface_water_kind == expected_kind
        && column.surface_water_feature_id == expected_feature_id);
}

static ft_bool voxel_surface_water_neighbor_matches(uint64_t seed_value,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    int32_t local_x, int32_t local_z, int32_t offset_x, int32_t offset_z,
    const voxel_generation_config &config, const voxel_column_cache *column_cache,
    const int32_t *heights, uint8_t expected_kind, uint64_t expected_feature_id) noexcept
{
    const int32_t neighbor_x = local_x + offset_x;
    const int32_t neighbor_z = local_z + offset_z;
    if (neighbor_x >= 0 && neighbor_x < GAME_VOXEL_CHUNK_WIDTH
        && neighbor_z >= 0 && neighbor_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        const voxel_column_cache &neighbor = column_cache[
            neighbor_z * GAME_VOXEL_CHUNK_WIDTH + neighbor_x];
        return (voxel_surface_water_matches(neighbor, expected_kind, expected_feature_id));
    }
    const int32_t world_x = world_block_origin_x + neighbor_x;
    const int32_t world_z = world_block_origin_z + neighbor_z;
    const uint8_t kind = voxel_surface_water_kind(seed_value, world_x, world_z, config);
    if (kind == VOXEL_SURFACE_WATER_NONE)
        return (FT_FALSE);
    const int32_t level = voxel_surface_water_level(kind, config.sea_level);
    int32_t column_height;
    if (heights != ft_nullptr)
    {
        if (kind != expected_kind || voxel_surface_water_feature_id(seed_value, world_x,
                world_z, kind, config) != expected_feature_id)
            return (FT_FALSE);
        column_height = voxel_smooth_heightfield<FT_TRUE>(seed_value, world_x,
            world_z, config, heights, neighbor_x, neighbor_z);
    }
    else
    {
        // Custom selectors still observe the height samples before feature matching.
        column_height = voxel_smooth_heightfield(seed_value, world_x, world_z, config);
    }
    if (column_height >= level)
        return (FT_FALSE);
    const int32_t depth = level - column_height;
    if (depth <= 0 || static_cast<uint32_t>(depth) > voxel_surface_water_max_depth(kind, config))
        return (FT_FALSE);
    if (heights != ft_nullptr)
        return (FT_TRUE);
    return (kind == expected_kind && voxel_surface_water_feature_id(seed_value, world_x,
        world_z, kind, config) == expected_feature_id);
}

static ft_bool voxel_surface_water_has_neighbor(uint64_t seed_value,
    int32_t origin_x, int32_t origin_z, int32_t local_x, int32_t local_z,
    const voxel_generation_config &config, const voxel_column_cache *columns,
    const int32_t *heights) noexcept
{
    const voxel_column_cache *column = columns + local_z * GAME_VOXEL_CHUNK_WIDTH + local_x;
    const uint8_t kind = column->surface_water_kind;
    const uint64_t feature_id = column->surface_water_feature_id;
    const ft_bool at_left = local_x == 0;
    const ft_bool at_right = local_x == GAME_VOXEL_CHUNK_WIDTH - 1;
    const ft_bool at_top = local_z == 0;
    const ft_bool at_bottom = local_z == GAME_VOXEL_CHUNK_DEPTH - 1;
    const ft_bool custom_selector = heights == ft_nullptr;
    if (custom_selector == FT_FALSE)
    {
        // Check already sampled columns before reading heights outside the chunk.
        if ((!at_left && voxel_surface_water_matches(column[-1], kind, feature_id))
            || (!at_right && voxel_surface_water_matches(column[1], kind, feature_id))
            || (!at_top && voxel_surface_water_matches(column[-GAME_VOXEL_CHUNK_WIDTH],
                kind, feature_id))
            || (!at_bottom && voxel_surface_water_matches(column[GAME_VOXEL_CHUNK_WIDTH],
                kind, feature_id)))
            return (FT_TRUE);
    }
    // A custom selector can observe the original order of exterior samples.
    return (((at_left || custom_selector) && voxel_surface_water_neighbor_matches(seed_value,
                origin_x, origin_z, local_x, local_z, -1, 0, config, columns, heights,
                kind, feature_id))
        || ((at_right || custom_selector) && voxel_surface_water_neighbor_matches(seed_value,
                origin_x, origin_z, local_x, local_z, 1, 0, config, columns, heights,
                kind, feature_id))
        || ((at_top || custom_selector) && voxel_surface_water_neighbor_matches(seed_value,
                origin_x, origin_z, local_x, local_z, 0, -1, config, columns, heights,
                kind, feature_id))
        || ((at_bottom || custom_selector) && voxel_surface_water_neighbor_matches(seed_value,
                origin_x, origin_z, local_x, local_z, 0, 1, config, columns, heights,
                kind, feature_id)));
}

static ft_bool voxel_stage_dependencies_are_met(uint32_t requested_mask,
    uint32_t previous_mask) noexcept
{
    uint32_t available_mask = requested_mask | previous_mask;
    const uint32_t base_and_caves = VOXEL_STAGE_BASE_TERRAIN
        | VOXEL_STAGE_CAVES;

    if ((requested_mask & VOXEL_STAGE_FLUIDS) != 0U
        && (available_mask & base_and_caves) != base_and_caves)
        return (FT_FALSE);
    if ((requested_mask & VOXEL_STAGE_FLUIDS) != 0U
        && (previous_mask & (VOXEL_STAGE_DECORATION
            | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES)) != 0U)
        return (FT_FALSE);
    if ((requested_mask & VOXEL_STAGE_DECORATION) != 0U
        && (available_mask & (base_and_caves | VOXEL_STAGE_FLUIDS))
            != (base_and_caves | VOXEL_STAGE_FLUIDS))
        return (FT_FALSE);
    if ((requested_mask & VOXEL_STAGE_STRUCTURES) != 0U
        && (available_mask & base_and_caves) != base_and_caves)
        return (FT_FALSE);
    if ((requested_mask & VOXEL_STAGE_ORES) != 0U
        && (available_mask & base_and_caves) != base_and_caves)
        return (FT_FALSE);
    return (FT_TRUE);
}

static ft_bool voxel_underground_lake_can_clear_ceiling(
    const game_voxel_chunk &chunk, int32_t local_x, int32_t local_y,
    int32_t local_z, uint32_t lake_depth, ft_bool has_reader) noexcept
{
    if (has_reader == FT_TRUE || lake_depth != 1U)
        return (FT_TRUE);
    // The shared geometry check already validated the lower perimeter.
    int32_t z = -2;
    while (z <= 2)
    {
        int32_t x = -2;
        while (x <= 2)
        {
            if (std::abs(x) == 2 || std::abs(z) == 2)
            {
                uint32_t block_id;
                if (chunk.read_block(local_x + x, local_y + 1, local_z + z,
                        &block_id) != FT_ERR_SUCCESS
                    || voxel_block_is_solid(block_id) == FT_FALSE)
                    return (FT_FALSE);
            }
            x += 1;
        }
        z += 1;
    }
    return (FT_TRUE);
}

static ft_bool voxel_block_is_ore_host(uint32_t block_id,
    const voxel_generation_config &config) noexcept
{
    if (voxel_block_is_solid(block_id) == FT_FALSE)
        return (FT_FALSE);
    if (block_id == VOXEL_GENERATOR_BEDROCK_BLOCK)
        return (FT_FALSE);
    if (config.layers.enable_snow_caps == FT_TRUE
        && block_id == config.layers.snow_cap_block_id)
        return (FT_FALSE);
    if (config.layers.enable_beaches == FT_TRUE
        && (block_id == config.layers.beach_block_id
            || block_id == config.layers.underwater_block_id))
        return (FT_FALSE);
    return (FT_TRUE);
}

static int32_t voxel_find_surface_height(const game_voxel_chunk &chunk,
    int32_t local_x, int32_t local_z) noexcept
{
    int32_t height;
    if (chunk.find_highest_column_block(local_x, local_z, voxel_block_is_solid,
            &height) != FT_ERR_SUCCESS)
        return (-1);
    return (height);
}

static int32_t voxel_place_ore_vein(game_voxel_chunk &chunk,
    uint64_t seed_value, int32_t world_block_x, int32_t world_block_z,
    int32_t local_x, int32_t local_y, int32_t local_z,
    const voxel_ore_rule &ore_rule, uint32_t vein_size,
    const voxel_generation_config &config) noexcept
{
    uint32_t vein_index;
    uint64_t vein_seed;
    int32_t target_x;
    int32_t target_y;
    int32_t target_z;
    uint32_t block_id;
    int32_t target_surface;
    int32_t target_depth;
    int32_t error_code;

    const uint64_t vein_key = seed_value ^ static_cast<uint64_t>(world_block_x)
        ^ (static_cast<uint64_t>(local_y) << 21)
        ^ (static_cast<uint64_t>(world_block_z) << 42);
    vein_index = 0U;
    while (vein_index < vein_size)
    {
        vein_seed = voxel_mix_u64(vein_key ^ static_cast<uint64_t>(vein_index));
        target_x = local_x + static_cast<int32_t>((vein_seed >> 3) % 3U) - 1;
        target_y = local_y + static_cast<int32_t>((vein_seed >> 7) % 3U) - 1;
        target_z = local_z + static_cast<int32_t>((vein_seed >> 11) % 3U) - 1;
        if (target_x >= 0 && target_x < GAME_VOXEL_CHUNK_WIDTH
            && target_y >= 0 && target_y < GAME_VOXEL_CHUNK_HEIGHT
            && target_z >= 0 && target_z < GAME_VOXEL_CHUNK_DEPTH)
        {
            error_code = chunk.read_block(target_x, target_y, target_z,
                &block_id);
            if (error_code != FT_ERR_SUCCESS)
                return (error_code);
            if (voxel_block_is_ore_host(block_id, config) == FT_FALSE
                && (ore_rule.allow_ore_replacement == FT_FALSE
                    || voxel_block_is_ore(block_id) == FT_FALSE))
            {
                vein_index += 1U;
                continue ;
            }
            target_surface = voxel_find_surface_height(chunk,
                target_x, target_z);
            target_depth = target_surface - target_y;
            if (target_surface >= 0
                && target_depth >= ore_rule.minimum_depth
                && target_depth <= ore_rule.maximum_depth)
            {
                error_code = chunk.write_generated_block(target_x, target_y, target_z,
                    ore_rule.block_id);
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
            }
        }
        vein_index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t voxel_generate_ores(game_voxel_chunk &chunk,
    uint64_t seed_value, int32_t world_block_origin_x,
    int32_t world_block_origin_z,
    const voxel_generation_config &config) noexcept
{
    uint32_t ore_index;
    int32_t local_x;
    int32_t local_y;
    int32_t local_z;
    int32_t surface_height;
    uint32_t vein_count;
    uint32_t vein_size;
    uint32_t vein_index;
    uint64_t ore_seed;
    uint64_t vein_seed;
    int32_t error_code;

    ore_index = 0U;
    while (ore_index < config.ore_rule_count
        && ore_index < VOXEL_MAX_ORE_RULES)
    {
        if (config.ores[ore_index].enabled == FT_TRUE)
        {
            if (config.ores[ore_index].vein_size_min == 0U
                || config.ores[ore_index].vein_size_max == 0U
                || config.ores[ore_index].veins_per_chunk_max == 0U
                || config.ores[ore_index].minimum_depth < 1
                || config.ores[ore_index].minimum_depth > GAME_VOXEL_CHUNK_HEIGHT)
            {
                ore_index += 1U;
                continue ;
            }
            ore_seed = voxel_mix_u64(seed_value
                ^ static_cast<uint64_t>(ore_index)
                    * UINT64_C(0x9E3779B97F4A7C15));
            vein_count = config.ores[ore_index].veins_per_chunk_min;
            if (config.ores[ore_index].veins_per_chunk_max
                > config.ores[ore_index].veins_per_chunk_min)
                vein_count += static_cast<uint32_t>(ore_seed
                    % (config.ores[ore_index].veins_per_chunk_max
                        - config.ores[ore_index].veins_per_chunk_min + 1U));
            vein_index = 0U;
            while (vein_index < vein_count)
            {
                vein_seed = voxel_mix_u64(ore_seed
                    ^ static_cast<uint64_t>(vein_index));
                local_x = static_cast<int32_t>((vein_seed >> 8)
                    % GAME_VOXEL_CHUNK_WIDTH);
                local_z = static_cast<int32_t>((vein_seed >> 24)
                    % GAME_VOXEL_CHUNK_DEPTH);
                surface_height = voxel_find_surface_height(chunk,
                    local_x, local_z);
                if (surface_height >= 0)
                {
                    local_y = surface_height
                        - config.ores[ore_index].minimum_depth;
                    if (config.ores[ore_index].maximum_depth
                        > config.ores[ore_index].minimum_depth)
                        local_y -= static_cast<int32_t>((vein_seed >> 40)
                            % (config.ores[ore_index].maximum_depth
                                - config.ores[ore_index].minimum_depth + 1U));
                    // Vein blocks can reach only one row above the seed.
                    if (local_y < -1)
                    {
                        ++vein_index;
                        continue ;
                    }
                    vein_size = config.ores[ore_index].vein_size_min;
                    if (config.ores[ore_index].vein_size_max
                        > config.ores[ore_index].vein_size_min)
                        vein_size += static_cast<uint32_t>((vein_seed >> 52)
                            % (config.ores[ore_index].vein_size_max
                                - config.ores[ore_index].vein_size_min + 1U));
                    error_code = voxel_place_ore_vein(chunk, seed_value,
                        world_block_origin_x + local_x, world_block_origin_z + local_z,
                        local_x, local_y,
                        local_z, config.ores[ore_index], vein_size, config);
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                }
                vein_index += 1U;
            }
        }
        ore_index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    const char *seed_string) noexcept
{
    return (voxel_generate_chunk(chunk, 0, 0, seed_string));
}

int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string) noexcept
{
    voxel_lifecycle_guard::require_active(chunk, "voxel_generate_chunk");
    voxel_generation_config config;

    if (voxel_default_generation_config(config) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    return (voxel_generate_chunk(chunk, world_block_origin_x,
        world_block_origin_z, seed_string, config));
}

static int32_t voxel_generate_chunk_stages(game_voxel_chunk &chunk,
    const voxel_generation_config &config,
    const voxel_cross_chunk_callbacks &callbacks,
    const game_voxel_generation_metadata &generation_metadata,
    uint32_t requested_stage_mask) noexcept
{
    const int32_t world_block_origin_x = generation_metadata.world_block_origin_x;
    const int32_t world_block_origin_z = generation_metadata.world_block_origin_z;
    const uint64_t seed_value = generation_metadata.seed_value;

    int32_t local_x;
    int32_t local_y;
    int32_t local_z;
    uint32_t block_id;
    int32_t error_code;
    int32_t column_height;
    int32_t world_block_x;
    int32_t world_block_z;
    uint32_t biome;
    voxel_biome_profile biome_profile;
    uint32_t deep_block_id;
    ft_bool place_shrub;
    ft_bool mountain_active;
    const voxel_tree_template *tree_template;
    uint64_t tree_feature_seed;
    uint32_t feature_index;
    const voxel_feature_rule *feature_rule;
    voxel_column_cache column_cache[VOXEL_COLUMN_CACHE_COUNT];
    int32_t column_index;
    int32_t feature_margin;
    voxel_stage_prepare_columns(seed_value, world_block_origin_x,
        world_block_origin_z, config, column_cache);
    /* Stage: base voxel, caves, voxel-aware layers, and fluids. */
    game_voxel_generated_column_block column_blocks[2U * GAME_VOXEL_CHUNK_HEIGHT];
    const auto &underground = config.underground_structures;
    const ft_bool write_terrain = (requested_stage_mask & VOXEL_STAGE_BASE_TERRAIN) != 0U;
    const ft_bool carve_caves = (requested_stage_mask & VOXEL_STAGE_CAVES) != 0U;
    const ft_bool can_carve_ravines = carve_caves == FT_TRUE
        && underground.enable_ravines == FT_TRUE && underground.ravine_chance_percent != 0U;
    /* Wormhole tunnels belong to the built-in world; custom configs keep the
     * rooms and ravines they configured. */
    ft_bool carve_worms = FT_FALSE;
    if (carve_caves == FT_TRUE
        && config.biome_count == VOXEL_BIOME_DEFAULT_COUNT
        && underground.enable_cave_rooms == FT_TRUE)
        carve_worms = FT_TRUE;
    voxel_cave_room_cache cave_rooms;
    const voxel_cave_room_cache *room_cache = ft_nullptr;
    if (carve_caves == FT_TRUE && underground.enable_cave_rooms == FT_TRUE
        && underground.cave_room_chance_percent != 0U && underground.cave_small_radius != 0U)
    {
        voxel_prepare_cave_rooms(cave_rooms, seed_value,
            world_block_origin_x, world_block_origin_z, underground);
        room_cache = &cave_rooms;
    }
    local_z = 0;
    while ((write_terrain == FT_TRUE || can_carve_ravines == FT_TRUE
            || room_cache != ft_nullptr || carve_worms == FT_TRUE)
        && local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        world_block_z = world_block_origin_z + local_z;
        local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
            world_block_x = world_block_origin_x + local_x;
            biome = column_cache[column_index].biome;
            biome_profile = column_cache[column_index].biome_profile;
            deep_block_id = column_cache[column_index].deep_block_id;
            column_height = column_cache[column_index].column_height;
            if (column_height < 0)
                column_height = 0;
            if (column_height >= GAME_VOXEL_CHUNK_HEIGHT)
                column_height = GAME_VOXEL_CHUNK_HEIGHT - 1;
            mountain_active = FT_FALSE;
            if (config.enable_mountain_ridges == FT_TRUE
                && column_cache[column_index].can_place_mountain_ridges == FT_TRUE
                && column_height > biome_profile.surface_height
                    + biome_profile.height_variation + 4)
                mountain_active = FT_TRUE;
            uint32_t column_count = 0U;
            const ft_bool ravine_column = can_carve_ravines == FT_TRUE
                && voxel_should_place_feature(seed_value, world_block_x, world_block_z,
                    UINT64_C(0xD1CEB00C), underground.ravine_chance_percent) == FT_TRUE;
            ft_bool worm_may_reach_surface = FT_FALSE;
            if (carve_worms == FT_TRUE
                && column_cache[column_index].has_surface_water == FT_FALSE
                && column_height >= config.sea_level + 3
                && voxel_worm_entrance_zone(seed_value, world_block_x,
                    world_block_z) == FT_TRUE)
                worm_may_reach_surface = FT_TRUE;
            ft_bool cave_column[GAME_VOXEL_CHUNK_HEIGHT];
            if (room_cache != ft_nullptr)
            {
                std::fill_n(cave_column, column_height + 1, FT_FALSE);
                voxel_prepare_cave_column(cave_column, *room_cache, world_block_x,
                    world_block_z, column_height, underground);
            }
            local_y = 0;
            while (local_y <= column_height)
            {
                if (carve_caves == FT_TRUE && local_y > VOXEL_BEDROCK_FLOOR_Y
                    && ((room_cache != ft_nullptr && cave_column[local_y] == FT_TRUE)
                        || (carve_worms == FT_TRUE
                            && voxel_worm_carves(seed_value, world_block_x,
                                local_y, world_block_z, column_height,
                                worm_may_reach_surface) == FT_TRUE)
                        || (ravine_column == FT_TRUE
                            && voxel_should_carve_ravine(seed_value, world_block_x,
                                local_y, world_block_z, column_height, underground) == FT_TRUE)))
                {
                    column_blocks[column_count++] = {local_y, VOXEL_GENERATOR_AIR_BLOCK};
                    local_y += 1;
                    continue ;
                }
                if (write_terrain == FT_FALSE)
                {
                    local_y += 1;
                    continue ;
                }
                if (local_y <= VOXEL_BEDROCK_FLOOR_Y)
                    block_id = VOXEL_GENERATOR_BEDROCK_BLOCK;
                else if (local_y == column_height)
                    block_id = voxel_sample_biome_block(config,
                        column_cache[column_index].biome_sample, seed_value,
                        world_block_x, local_y, world_block_z,
                        VOXEL_BIOME_SURFACE_TRANSITION_SALT, FT_FALSE);
                else if (local_y >= column_height - biome_profile.topsoil_depth)
                    block_id = voxel_sample_biome_block(config,
                        column_cache[column_index].biome_sample, seed_value,
                        world_block_x, local_y, world_block_z,
                        VOXEL_BIOME_SUBSURFACE_TRANSITION_SALT, FT_TRUE);
                else
                    block_id = deep_block_id;
                if (mountain_active == FT_TRUE
                    && column_cache[column_index].slope_height
                        >= VOXEL_MOUNTAIN_CLIFF_SLOPE
                    && local_y >= column_height
                        - biome_profile.topsoil_depth)
                    block_id = deep_block_id;
                column_blocks[column_count++] = {local_y, block_id};
                local_y += 1;
            }
            if (write_terrain == FT_TRUE
                && config.layers.enable_beaches == FT_TRUE
                && ((config.biome_count != VOXEL_BIOME_DEFAULT_COUNT
                        && column_cache[column_index].has_surface_water
                            == FT_FALSE
                        && column_height < config.sea_level)
                    || (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT
                        && (column_height < config.sea_level
                            || (column_height <= config.sea_level + 1
                                && column_cache[column_index].biome
                                    != VOXEL_BIOME_SWAMP)))))
            {
                const int64_t beach_end = static_cast<int64_t>(column_height)
                    - config.layers.beach_depth;
                const int32_t beach_bottom = static_cast<int32_t>(std::max<int64_t>(-1, beach_end));
                const int32_t underwater_bottom = static_cast<int32_t>(
                    std::max<int64_t>(-1, beach_end - config.layers.underwater_depth));
                local_y = column_height;
                while (local_y > beach_bottom)
                {
                    column_blocks[column_count++] = {local_y, config.layers.beach_block_id};
                    local_y -= 1;
                }
                local_y = beach_bottom;
                while (local_y > underwater_bottom)
                {
                    column_blocks[column_count++] = {local_y, config.layers.underwater_block_id};
                    local_y -= 1;
                }
            }
            if (column_count != 0U)
            {
                error_code = chunk.write_generated_column(local_x, local_z, column_blocks, column_count);
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
            }
            local_x += 1;
        }
        local_z += 1;
    }
    /* Stage: surface fluids. Terrain and caves are complete before this
     * pass, and the cached column height remains the natural terrain height. */
    if ((requested_stage_mask & VOXEL_STAGE_FLUIDS) != 0U)
    {
        local_z = 0;
        while (local_z < GAME_VOXEL_CHUNK_DEPTH)
        {
            local_x = 0;
            while (local_x < GAME_VOXEL_CHUNK_WIDTH)
            {
                column_index = local_z * GAME_VOXEL_CHUNK_WIDTH + local_x;
                column_height = column_cache[column_index].column_height;
                if (column_cache[column_index].has_surface_water == FT_TRUE
                    && column_height >= 0
                    && column_height < column_cache[column_index].surface_water_level)
                {
                    if (column_height >= GAME_VOXEL_CHUNK_HEIGHT)
                    {
                        column_cache[column_index].has_surface_water = FT_FALSE;
                        local_x += 1;
                        continue ;
                    }
                    const int32_t top = std::min<int32_t>(GAME_VOXEL_CHUNK_HEIGHT - 1,
                        column_cache[column_index].surface_water_level);
                    uint32_t water_count = 0U;
                    local_y = column_height + 1;
                    while (local_y <= top)
                    {
                        block_id = VOXEL_GENERATOR_WATER_BLOCK;
                        if (local_y == config.sea_level
                            && column_cache[column_index].biome == VOXEL_BIOME_SNOW)
                            block_id = VOXEL_GENERATOR_ICE_BLOCK;
                        column_blocks[water_count++] = {local_y, block_id};
                        local_y += 1;
                    }
                    const game_voxel_generated_column_check check = {
                        column_height, top, voxel_surface_water_accepts_block, &column_height
                    };
                    error_code = chunk.write_generated_column(local_x, local_z,
                        column_blocks, water_count, &check,
                        &column_cache[column_index].has_surface_water);
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                }
                local_x += 1;
            }
            local_z += 1;
        }
    }
    /* Stage: underground fluids. Surface and underground fluids are both
     * complete before any snow, aquatic feature, shrub, or tree pass. */
    if ((requested_stage_mask & VOXEL_STAGE_FLUIDS) != 0U
        && config.fluids.enable_underground_lakes == FT_TRUE
        && config.fluids.underground_lake_chance_percent > 0U)
    {
        /* Fill only air pockets with a solid floor and roof: small enclosed
         * underground lakes, rather than exposed water hanging in voxel. */
        local_z = 2;
        while (local_z + 2 < GAME_VOXEL_CHUNK_DEPTH)
        {
            local_x = 2;
            while (local_x + 2 < GAME_VOXEL_CHUNK_WIDTH)
            {
                column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
                column_height = column_cache[column_index].column_height;
                local_y = config.fluids.underground_lake_minimum_y;
                while (local_y <= config.fluids.underground_lake_maximum_y
                    && local_y < GAME_VOXEL_CHUNK_HEIGHT)
                {
                    if (voxel_underground_lake_vertical_bounds_are_valid(
                            local_y, config) == FT_TRUE
                        && local_y + static_cast<int32_t>(config.fluids
                            .underground_lake_depth)
                            + static_cast<int32_t>(config.fluids
                                .underground_lake_roof_thickness)
                            < column_height
                        && local_y % (static_cast<int32_t>(config.fluids
                            .underground_lake_depth) + 7) == 4
                        && voxel_should_place_feature(seed_value
                            ^ static_cast<uint64_t>(local_y),
                            world_block_origin_x + local_x,
                            world_block_origin_z + local_z,
                            VOXEL_FEATURE_WATER_SALT
                                ^ UINT64_C(0x6A09E667F3BCC909),
                            config.fluids.underground_lake_chance_percent) == FT_TRUE
                    )
                    {
                        if (voxel_underground_lake_geometry_is_valid(chunk,
                                local_x, local_y, local_z, world_block_origin_x,
                                world_block_origin_z, config, callbacks) == FT_FALSE)
                        {
                            local_y += 1;
                            continue ;
                        }
                        if (voxel_underground_lake_can_clear_ceiling(
                                chunk, local_x, local_y, local_z,
                                config.fluids.underground_lake_depth,
                                callbacks.reader != ft_nullptr) == FT_TRUE)
                        {
                            int32_t clear_z = -1;
                            while (clear_z <= 1)
                            {
                                int32_t clear_x = -1;
                                while (clear_x <= 1)
                                {
                                    error_code = voxel_write_generation_block(
                                        chunk, local_x + clear_x, local_y
                                            + static_cast<int32_t>(config.fluids
                                                .underground_lake_depth),
                                        local_z + clear_z, world_block_origin_x,
                                        world_block_origin_z, callbacks,
                                        VOXEL_GENERATOR_AIR_BLOCK);
                                    if (error_code != FT_ERR_SUCCESS)
                                        return (error_code);
                                    clear_x += 1;
                                }
                                clear_z += 1;
                            }
                        }
                        int32_t fill_depth = 0;
                        while (fill_depth < static_cast<int32_t>(config.fluids
                                .underground_lake_depth))
                        {
                            int32_t fill_z = -1;
                            while (fill_z <= 1)
                            {
                                int32_t fill_x = -1;
                                while (fill_x <= 1)
                                {
                                    error_code = voxel_write_generation_block(
                                        chunk, local_x + fill_x,
                                        local_y + fill_depth, local_z + fill_z,
                                        world_block_origin_x,
                                        world_block_origin_z, callbacks,
                                        VOXEL_GENERATOR_WATER_BLOCK);
                                    if (error_code != FT_ERR_SUCCESS)
                                        return (error_code);
                                    fill_x += 1;
                                }
                                fill_z += 1;
                            }
                            fill_depth += 1;
                        }
                        local_y += static_cast<int32_t>(config.fluids
                            .underground_lake_depth) + 1;
                    }
                    local_y += 1;
                }
                local_x += 1;
            }
            local_z += 1;
        }
    }
    /* Snow caps are local surface state and must also be generated on chunk
     * border columns.  Tree and shrub placement keeps its interior margin,
     * but excluding the border here makes valid snow disappear until a
     * neighboring chunk happens to be present. */
    const ft_bool decorate = (requested_stage_mask & VOXEL_STAGE_DECORATION) != 0U;
    const ft_bool place_snow_caps = config.layers.enable_snow_caps == FT_TRUE
        && config.layers.snow_cap_depth != 0U;
    if (decorate == FT_TRUE && place_snow_caps == FT_TRUE)
    {
        local_z = 0;
        while (local_z < GAME_VOXEL_CHUNK_DEPTH)
        {
            local_x = 0;
            while (local_x < GAME_VOXEL_CHUNK_WIDTH)
            {
                column_index = local_z * GAME_VOXEL_CHUNK_WIDTH + local_x;
                column_height = column_cache[column_index].column_height;
                uint32_t ground_block = VOXEL_GENERATOR_STONE_BLOCK;

                if (column_height >= 0 && column_height < GAME_VOXEL_CHUNK_HEIGHT)
                    (void)chunk.read_block(local_x, column_height, local_z,
                        &ground_block);
                if (column_cache[column_index].has_surface_water == FT_FALSE
                    && ground_block != VOXEL_GENERATOR_AIR_BLOCK
                    && column_cache[column_index].can_place_snow == FT_TRUE
                    && column_height >= config.layers.snow_cap_minimum_height)
                {
                    error_code = voxel_write_snow_cap(chunk, local_x,
                        column_height, local_z, config.layers, column_blocks);
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                }
                local_x += 1;
            }
            local_z += 1;
        }
    }
    /* Stage: biome decorations and configured structures. */
    feature_margin = 2;
    if (callbacks.features_enabled == FT_TRUE && callbacks.writer != ft_nullptr)
        feature_margin = 0;
    local_z = feature_margin;
    while (decorate == FT_TRUE
        && local_z + feature_margin < GAME_VOXEL_CHUNK_DEPTH)
    {
        world_block_z = world_block_origin_z + local_z;
        local_x = feature_margin;
        while (local_x + feature_margin < GAME_VOXEL_CHUNK_WIDTH)
        {
            column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
            world_block_x = world_block_origin_x + local_x;
            biome = column_cache[column_index].biome;
            column_height = column_cache[column_index].column_height;
            place_shrub = column_cache[column_index].can_place_shrubs;
            mountain_active = FT_FALSE;
            /* A cave mouth has no ground: nothing may stand over it. */
            if (column_height >= 0 && column_height < GAME_VOXEL_CHUNK_HEIGHT)
            {
                uint32_t decoration_ground = VOXEL_GENERATOR_STONE_BLOCK;

                if (chunk.read_block(local_x, column_height, local_z,
                        &decoration_ground) == FT_ERR_SUCCESS
                    && decoration_ground == VOXEL_GENERATOR_AIR_BLOCK)
                {
                    local_x += 4;
                    continue ;
                }
            }
            if (config.enable_mountain_ridges == FT_TRUE
                && column_cache[column_index].can_place_mountain_ridges
                    == FT_TRUE
                && column_height > column_cache[column_index]
                    .biome_profile.surface_height
                    + column_cache[column_index].biome_profile.height_variation
                    + 4)
                mountain_active = FT_TRUE;
            if (place_snow_caps == FT_TRUE
                && column_cache[column_index].has_surface_water == FT_FALSE
                && column_cache[column_index].can_place_snow == FT_TRUE
                && column_height >= config.layers.snow_cap_minimum_height
                && (mountain_active == FT_FALSE
                    || (column_cache[column_index].slope_height
                        <= VOXEL_MOUNTAIN_SNOW_SLOPE_LIMIT
                        && voxel_value_noise(seed_value ^ UINT64_C(
                            0xD1B54A32D192ED03), world_block_x,
                            world_block_z, config.detail_noise_scale) > -0.35)))
            {
                error_code = voxel_write_snow_cap(chunk, local_x,
                    column_height, local_z, config.layers, column_blocks);
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
            }
            if (column_cache[column_index].has_surface_water == FT_TRUE)
            {
                const int32_t water_level =
                    column_cache[column_index].surface_water_level;
                uint32_t above_water_block;
                if (water_level + 1 < GAME_VOXEL_CHUNK_HEIGHT
                    && chunk.read_block(local_x, water_level + 1, local_z,
                        &above_water_block) != FT_ERR_SUCCESS)
                    return (FT_ERR_INVALID_OPERATION);
                if ((biome == VOXEL_BIOME_PLAINS
                        || biome == VOXEL_BIOME_HILLS)
                    && water_level + 1 < GAME_VOXEL_CHUNK_HEIGHT
                    && voxel_should_place_feature(seed_value,
                        world_block_x, world_block_z,
                        VOXEL_FEATURE_AQUATIC_PLANT_SALT, 10U) == FT_TRUE
                    && above_water_block == VOXEL_GENERATOR_AIR_BLOCK)
                {
                    error_code = chunk.write_generated_block(local_x,
                        water_level + 1, local_z,
                        VOXEL_GENERATOR_LILY_PAD_BLOCK);
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                }
                else if (column_height + 1 < water_level
                    && voxel_should_place_feature(seed_value,
                        world_block_x, world_block_z,
                        VOXEL_FEATURE_AQUATIC_PLANT_SALT, 15U) == FT_TRUE)
                {
                    uint32_t submerged_block;
                    if (chunk.read_block(local_x, column_height + 1,
                            local_z, &submerged_block) != FT_ERR_SUCCESS)
                        return (FT_ERR_INVALID_OPERATION);
                    if (voxel_block_is_liquid(submerged_block) == FT_TRUE)
                    {
                        error_code = chunk.write_generated_block(local_x,
                            column_height + 1, local_z,
                            VOXEL_GENERATOR_SEAGRASS_BLOCK);
                        if (error_code != FT_ERR_SUCCESS)
                            return (error_code);
                    }
                }
            }
            bool paper_reed_placed = false;
            if (column_cache[column_index].has_surface_water == FT_FALSE
                && column_height + 1 < GAME_VOXEL_CHUNK_HEIGHT
                && voxel_should_place_feature(seed_value, world_block_x,
                    world_block_z, VOXEL_FEATURE_PAPER_REED_SALT, 12U)
                    == FT_TRUE)
            {
                bool near_surface_water = false;
                for (int32_t water_z = std::max(0, local_z - 4);
                    water_z <= std::min(GAME_VOXEL_CHUNK_DEPTH - 1,
                        local_z + 4) && !near_surface_water; ++water_z)
                {
                    for (int32_t water_x = std::max(0, local_x - 4);
                        water_x <= std::min(GAME_VOXEL_CHUNK_WIDTH - 1,
                            local_x + 4); ++water_x)
                    {
                        const std::size_t neighbor_index =
                            static_cast<std::size_t>(water_z)
                                * GAME_VOXEL_CHUNK_WIDTH
                            + static_cast<std::size_t>(water_x);
                        const int32_t water_level = column_cache[
                            neighbor_index].surface_water_level;
                        if (column_cache[neighbor_index].has_surface_water
                                == FT_TRUE
                            && water_level >= column_height - 1
                            && water_level <= column_height + 1)
                        {
                            near_surface_water = true;
                            break;
                        }
                    }
                }
                uint32_t ground_block = VOXEL_GENERATOR_AIR_BLOCK;
                uint32_t above_ground_block = VOXEL_GENERATOR_AIR_BLOCK;
                if (near_surface_water
                    && chunk.read_block(local_x, column_height, local_z,
                        &ground_block) == FT_ERR_SUCCESS
                    && chunk.read_block(local_x, column_height + 1, local_z,
                        &above_ground_block) == FT_ERR_SUCCESS
                    && (ground_block == VOXEL_GENERATOR_GRASS_BLOCK
                        || ground_block == VOXEL_GENERATOR_DIRT_BLOCK
                        || ground_block == VOXEL_GENERATOR_MUD_BLOCK
                        || ground_block == VOXEL_GENERATOR_SAND_BLOCK)
                    && voxel_block_is_replaceable(above_ground_block)
                        == FT_TRUE)
                {
                    error_code = chunk.write_generated_block(local_x,
                        column_height + 1, local_z,
                        VOXEL_GENERATOR_PAPER_REED_IMMATURE_BLOCK);
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                    paper_reed_placed = true;
                }
            }
            if (paper_reed_placed == false
                && place_shrub == FT_TRUE
                && column_cache[column_index].has_surface_water == FT_FALSE
                && column_height + VOXEL_FEATURE_SHRUB_HEIGHT_OFFSET
                    < GAME_VOXEL_CHUNK_HEIGHT
                && voxel_should_place_feature(seed_value, world_block_x,
                    world_block_z, VOXEL_FEATURE_SHRUB_SALT,
                    column_cache[column_index].shrub_chance_percent) == FT_TRUE)
            {
                uint32_t above_surface_block;
                if (chunk.read_block(local_x, column_height + 1, local_z,
                        &above_surface_block) != FT_ERR_SUCCESS)
                    return (FT_ERR_INVALID_OPERATION);
                if (voxel_block_is_replaceable(above_surface_block) == FT_TRUE)
                {
                    error_code = chunk.write_generated_block(local_x,
                        column_height + VOXEL_FEATURE_SHRUB_HEIGHT_OFFSET,
                        local_z, voxel_ground_cover_block_for_biome(biome,
                            seed_value, world_block_x, world_block_z));
                    if (error_code != FT_ERR_SUCCESS)
                        return (error_code);
                }
            }
            if (paper_reed_placed == false
                && column_cache[column_index].can_place_trees == FT_TRUE
                && column_cache[column_index].tree_chance_percent != 0U)
            {
                if (column_cache[column_index].has_surface_water == FT_TRUE)
                {
                    local_x += 4;
                    continue ;
                }
                tree_feature_seed = voxel_feature_seed(seed_value,
                    world_block_x, world_block_z, VOXEL_FEATURE_TREE_SALT);
                if (config.biome_count == VOXEL_BIOME_DEFAULT_COUNT)
                {
                    /* Procedural trees: jitter off the 4-block grid so forests
                     * do not look planted in rows, and let every tree have its
                     * own shape. */
                    const uint64_t jitter = voxel_mix_u64(tree_feature_seed
                        ^ UINT64_C(0x94D049BB133111EB));
                    int32_t tree_x = local_x + static_cast<int32_t>(jitter % 3U) - 1;
                    int32_t tree_z = local_z
                        + static_cast<int32_t>((jitter >> 8) % 3U) - 1;
                    uint32_t ground_block = GAME_VOXEL_AIR_BLOCK;

                    if (tree_x < 0)
                        tree_x = 0;
                    if (tree_z < 0)
                        tree_z = 0;
                    if (tree_x >= GAME_VOXEL_CHUNK_WIDTH)
                        tree_x = GAME_VOXEL_CHUNK_WIDTH - 1;
                    if (tree_z >= GAME_VOXEL_CHUNK_DEPTH)
                        tree_z = GAME_VOXEL_CHUNK_DEPTH - 1;
                    const int32_t tree_column = tree_z * GAME_VOXEL_CHUNK_WIDTH
                        + tree_x;

                    column_height = column_cache[tree_column].column_height;
                    if ((tree_feature_seed % 100U)
                        < column_cache[tree_column].tree_chance_percent
                        && column_cache[tree_column].can_place_trees == FT_TRUE
                        && column_cache[tree_column].has_surface_water == FT_FALSE
                        && column_height >= 0
                        && column_height + 2 < GAME_VOXEL_CHUNK_HEIGHT
                        && chunk.read_block(tree_x, column_height, tree_z,
                            &ground_block) == FT_ERR_SUCCESS
                        && ground_block != GAME_VOXEL_AIR_BLOCK
                        && voxel_block_is_liquid(ground_block) == FT_FALSE)
                    {
                        voxel_tree_buffer tree;
                        const uint32_t tree_biome = voxel_sample_tree_biome(config,
                            column_cache[tree_column].biome_sample,
                            tree_feature_seed);

                        voxel_tree_build(tree, voxel_tree_species_for_biome(
                            tree_biome, tree_feature_seed),
                            tree_feature_seed ^ (static_cast<uint64_t>(
                                static_cast<uint32_t>(world_block_origin_x
                                    + tree_x)) << 20)
                            ^ static_cast<uint64_t>(static_cast<uint32_t>(
                                world_block_origin_z + tree_z)));
                        error_code = voxel_tree_place(chunk, tree, tree_x,
                            column_height + 1, tree_z, world_block_origin_x,
                            world_block_origin_z, callbacks);
                        if (error_code != FT_ERR_SUCCESS)
                            return (error_code);
                    }
                }
                else if ((tree_feature_seed % 100U)
                    < column_cache[column_index].tree_chance_percent)
                {
                    tree_template = voxel_sample_tree_template(config,
                        column_cache[column_index].biome_sample,
                        tree_feature_seed);
                    column_height = column_cache[column_index].column_height;
                    if (tree_template != ft_nullptr)
                    {
                        error_code = voxel_apply_tree_template(chunk,
                            local_x, column_height + 1, local_z,
                            world_block_origin_x, world_block_origin_z,
                            *tree_template, callbacks);
                        if (error_code != FT_ERR_SUCCESS)
                            return (error_code);
                    }
                }
            }
            local_x += 4;
        }
        local_z += 4;
    }
    feature_index = 0U;
    while ((requested_stage_mask & VOXEL_STAGE_STRUCTURES) != 0U
        && feature_index < config.feature_count
        && feature_index < VOXEL_MAX_FEATURE_RULES)
    {
        feature_rule = &config.features[feature_index];
        if (feature_rule->template_data != ft_nullptr
            && feature_rule->chance_percent != 0U)
        {
            const uint64_t feature_salt = VOXEL_FEATURE_TREE_SALT
                ^ static_cast<uint64_t>(feature_index + 1U);
            local_z = feature_margin;
            while (local_z + feature_margin < GAME_VOXEL_CHUNK_DEPTH)
            {
                local_x = feature_margin;
                while (local_x + feature_margin < GAME_VOXEL_CHUNK_WIDTH)
                {
                    column_index = (local_z * GAME_VOXEL_CHUNK_WIDTH) + local_x;
                    biome = column_cache[column_index].biome;
                    column_height = column_cache[column_index].column_height;
                    if ((feature_rule->biome_index < 0
                            || feature_rule->biome_index
                                == static_cast<int32_t>(biome))
                        && column_height >= feature_rule->minimum_height
                        && column_height <= feature_rule->maximum_height
                        && (feature_rule->requires_dry_land == FT_FALSE
                            || (column_cache[column_index].has_surface_water
                                == FT_FALSE)))
                    {
                        if (voxel_should_place_feature(seed_value,
                                world_block_origin_x + local_x,
                                world_block_origin_z + local_z, feature_salt,
                                feature_rule->chance_percent) == FT_TRUE)
                        {
                            error_code = voxel_apply_tree_template(chunk,
                                local_x, column_height + 1, local_z,
                                world_block_origin_x, world_block_origin_z,
                                *feature_rule->template_data, callbacks);
                            if (error_code != FT_ERR_SUCCESS)
                                return (error_code);
                        }
                    }
                    local_x += 4;
                }
                local_z += 4;
            }
        }
        feature_index += 1U;
    }
    /* Stage: configured underground ore deposits. */
    if ((requested_stage_mask & VOXEL_STAGE_ORES) != 0U)
    {
        error_code = voxel_generate_ores(chunk, seed_value,
            world_block_origin_x, world_block_origin_z, config);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    return (FT_ERR_SUCCESS);
}

static int32_t voxel_generate_chunk_from_config(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &config,
    const voxel_cross_chunk_callbacks &callbacks, ft_bool configuration_validated,
    uint32_t precomputed_signature, ft_bool coordinate_seed_overridden,
    uint64_t coordinate_seed, uint32_t requested_stage_mask) noexcept
{
    constexpr uint32_t ALL_STAGES = VOXEL_STAGE_BASE_TERRAIN
        | VOXEL_STAGE_CAVES | VOXEL_STAGE_FLUIDS | VOXEL_STAGE_DECORATION
        | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES;
    game_voxel_generation_state state = {};
    const ft_bool have_state = configuration_validated == FT_TRUE
        && chunk.get_generation_state(state) == FT_TRUE;
    if (have_state == FT_FALSE)
        state.generation_protected = chunk.is_generation_protected();
    if (state.generation_protected == FT_TRUE)
        return (FT_ERR_SUCCESS);
    if (requested_stage_mask == 0U || (requested_stage_mask & ~ALL_STAGES) != 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (configuration_validated == FT_FALSE
        && voxel_generation_config_is_valid(config) == FT_FALSE)
        return (FT_ERR_INVALID_ARGUMENT);

    uint64_t seed_value = voxel_seed_value(seed_string);
    if (coordinate_seed_overridden == FT_TRUE)
        seed_value = voxel_mix_u64(seed_value ^ coordinate_seed);
    uint32_t configuration_signature = precomputed_signature;
    if (configuration_validated == FT_FALSE)
        configuration_signature = voxel_generation_config_signature(config);
    uint32_t previous_stage_mask = 0U;
    ft_bool metadata_matches;
    if (have_state == FT_TRUE)
        metadata_matches = game_voxel_generation_identity_matches(state.metadata,
            seed_value, world_block_origin_x, world_block_origin_z, configuration_signature);
    else
        metadata_matches = chunk.generation_metadata_matches(seed_value, world_block_origin_x,
            world_block_origin_z, configuration_signature, &state.metadata, &state.dirty);
    if (metadata_matches == FT_TRUE
        && state.metadata.generator_version == VOXEL_GENERATOR_VERSION)
    {
        previous_stage_mask = state.metadata.completed_stage_mask;
        if ((previous_stage_mask & requested_stage_mask) == requested_stage_mask)
        {
            if (state.dirty == FT_TRUE)
                chunk.clear_dirty();
            return (FT_ERR_SUCCESS);
        }
    }
    if ((requested_stage_mask & VOXEL_STAGE_BASE_TERRAIN) != 0U)
    {
        const int32_t error_code = chunk.clear_generated_blocks();
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        previous_stage_mask = 0U;
    }
    if (voxel_stage_dependencies_are_met(requested_stage_mask, previous_stage_mask) == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);
    const game_voxel_generation_metadata generation_metadata = {
        seed_value, world_block_origin_x, world_block_origin_z,
        configuration_signature, previous_stage_mask | requested_stage_mask,
        VOXEL_GENERATOR_VERSION, FT_TRUE
    };
    int32_t error_code;
    // Custom selectors keep their existing calls even when only ore placement is requested.
    if (requested_stage_mask == VOXEL_STAGE_ORES && config.biome_selector == ft_nullptr)
        error_code = voxel_generate_ores(chunk, seed_value, world_block_origin_x,
            world_block_origin_z, config);
    else
        error_code = voxel_generate_chunk_stages(chunk, config, callbacks,
            generation_metadata, requested_stage_mask);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    chunk.clear_dirty();
    return (chunk.set_generation_metadata(generation_metadata));
}

static int32_t voxel_generate_chunk_snapshot(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &requested_config,
    ft_bool coordinate_seed_overridden, uint64_t coordinate_seed,
    uint32_t requested_stage_mask) noexcept
{
    voxel_lifecycle_guard::require_active(chunk, "voxel_generate_chunk_snapshot");
    voxel_lifecycle_guard::require_active(requested_config, "voxel_generate_chunk_snapshot");
    voxel_generation_config config;
    if (config.initialize(requested_config) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    return (voxel_generate_chunk_from_config(chunk, world_block_origin_x,
        world_block_origin_z, seed_string, config,
        voxel_get_cross_chunk_callbacks(config), FT_FALSE, 0U,
        coordinate_seed_overridden, coordinate_seed, requested_stage_mask));
}

int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &config) noexcept
{
    return (voxel_generate_chunk_snapshot(chunk, world_block_origin_x,
        world_block_origin_z, seed_string, config, FT_FALSE, 0U,
        VOXEL_STAGE_BASE_TERRAIN | VOXEL_STAGE_CAVES
        | VOXEL_STAGE_FLUIDS | VOXEL_STAGE_DECORATION
        | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES));
}

int32_t voxel_generate_chunk_with_stage_mask(
    game_voxel_chunk &chunk, int32_t world_block_origin_x,
    int32_t world_block_origin_z, const char *seed_string,
    const voxel_generation_config &config, uint32_t stage_mask) noexcept
{
    return (voxel_generate_chunk_snapshot(chunk, world_block_origin_x,
        world_block_origin_z, seed_string, config, FT_FALSE, 0U, stage_mask));
}

int32_t voxel_generate_chunk_with_context(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_context &context) noexcept
{
    voxel_lifecycle_guard::require_active(chunk, "voxel_generate_chunk_with_context");
    voxel_lifecycle_guard::require_active(context, "voxel_generate_chunk_with_context");
    return (voxel_generate_chunk_from_config(chunk, world_block_origin_x,
        world_block_origin_z, seed_string, context.config(),
        voxel_get_cross_chunk_callbacks(context.config()), FT_TRUE,
        context.configuration_signature(), FT_FALSE, 0U,
        VOXEL_STAGE_BASE_TERRAIN | VOXEL_STAGE_CAVES | VOXEL_STAGE_FLUIDS
        | VOXEL_STAGE_DECORATION | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES));
}

int32_t voxel_generate_chunk_at_world_coordinate(game_voxel_chunk &chunk,
    const voxel_world_chunk_coordinate &coordinate,
    const char *seed_string, const voxel_generation_config &config) noexcept
{
    voxel_lifecycle_guard::require_active(chunk, "voxel_generate_chunk_at_world_coordinate");
    voxel_lifecycle_guard::require_active(coordinate, "voxel_generate_chunk_at_world_coordinate");
    voxel_lifecycle_guard::require_active(config, "voxel_generate_chunk_at_world_coordinate");
    return (voxel_generate_chunk_snapshot(chunk, 0, 0, seed_string, config,
        FT_TRUE, coordinate.hash(),
        VOXEL_STAGE_BASE_TERRAIN | VOXEL_STAGE_CAVES | VOXEL_STAGE_FLUIDS
        | VOXEL_STAGE_DECORATION | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES));
}

int32_t voxel_generate_chunk_in_region(game_voxel_region &region,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &config) noexcept
{
    voxel_lifecycle_guard::require_active(region, "voxel_generate_chunk_in_region");
    voxel_lifecycle_guard::require_active(config, "voxel_generate_chunk_in_region");
    voxel_generation_context context;

    if (voxel_generation_context_initialize(context, config)
        != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    return (voxel_generate_chunk_in_region_with_context(region,
        world_block_origin_x, world_block_origin_z, seed_string, context));
}

int32_t voxel_generate_chunk_in_region_with_context(
    game_voxel_region &region, int32_t world_block_origin_x,
    int32_t world_block_origin_z, const char *seed_string,
    const voxel_generation_context &context) noexcept
{
    voxel_lifecycle_guard::require_active(region, "voxel_generate_chunk_in_region_with_context");
    voxel_lifecycle_guard::require_active(context, "voxel_generate_chunk_in_region_with_context");
    game_voxel_chunk *chunk;
    int32_t error_code;

    error_code = region.load_chunk(voxel_floor_div(world_block_origin_x,
            GAME_VOXEL_CHUNK_WIDTH), voxel_floor_div(world_block_origin_z,
            GAME_VOXEL_CHUNK_DEPTH), &chunk);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    const voxel_cross_chunk_callbacks callbacks = {
        FT_TRUE, voxel_region_cross_chunk_block_writer, &region,
        voxel_region_cross_chunk_block_reader, &region
    };
    return (voxel_generate_chunk_from_config(*chunk, world_block_origin_x,
        world_block_origin_z, seed_string, context.config(), callbacks, FT_TRUE,
        context.region_configuration_signature(), FT_FALSE, 0U,
        VOXEL_STAGE_BASE_TERRAIN | VOXEL_STAGE_CAVES
        | VOXEL_STAGE_FLUIDS | VOXEL_STAGE_DECORATION
        | VOXEL_STAGE_STRUCTURES | VOXEL_STAGE_ORES));
}

#endif
