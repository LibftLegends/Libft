#include "../test_internal.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND

static uint32_t voxel_biome_test_top_block(game_voxel_chunk &chunk,
    int32_t local_x, int32_t local_z)
{
    int32_t local_y;
    uint32_t block_id;

    local_y = GAME_VOXEL_CHUNK_HEIGHT - 1;
    while (local_y > 0)
    {
        block_id = GAME_VOXEL_AIR_BLOCK;
        if (chunk.read_block(local_x, local_y, local_z, &block_id)
            != FT_ERR_SUCCESS)
            return (GAME_VOXEL_AIR_BLOCK);
        if (block_id != GAME_VOXEL_AIR_BLOCK)
            return (block_id);
        local_y -= 1;
    }
    return (GAME_VOXEL_AIR_BLOCK);
}

FT_TEST(test_voxel_default_config_enables_ten_distinct_biomes)
{
    voxel_generation_config config;
    uint32_t first;
    uint32_t second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(VOXEL_BIOME_DEFAULT_COUNT, config.biome_count);
    first = 0U;
    while (first < config.biome_count)
    {
        second = first + 1U;
        while (second < config.biome_count)
        {
            const voxel_biome_definition &left = config.biomes[first];
            const voxel_biome_definition &right = config.biomes[second];
            ft_bool same_palette = FT_FALSE;
            ft_bool same_profile = FT_FALSE;

            if (left.surface_block_id == right.surface_block_id
                && left.subsurface_block_id == right.subsurface_block_id
                && left.deep_block_id == right.deep_block_id)
                same_palette = FT_TRUE;
            if (left.profile.surface_height == right.profile.surface_height
                && left.profile.height_variation
                    == right.profile.height_variation)
                same_profile = FT_TRUE;
            /* No two biomes may share both their palette and height profile. */
            FT_ASSERT(same_palette == FT_FALSE || same_profile == FT_FALSE);
            second += 1U;
        }
        first += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_climate_selection_reaches_every_default_biome)
{
    voxel_generation_config config;
    uint32_t seen[VOXEL_BIOME_DEFAULT_COUNT];
    uint32_t index;
    int32_t x;
    int32_t z;
    uint32_t biome;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    index = 0U;
    while (index < VOXEL_BIOME_DEFAULT_COUNT)
    {
        seen[index] = 0U;
        index += 1U;
    }
    z = -20000;
    while (z < 20000)
    {
        x = -20000;
        while (x < 20000)
        {
            biome = voxel_get_biome_index(config, x, z, "biome-climate-seed");
            FT_ASSERT(biome < VOXEL_BIOME_DEFAULT_COUNT);
            FT_ASSERT_EQ(biome, voxel_get_biome_index(config, x, z,
                "biome-climate-seed"));
            seen[biome] += 1U;
            x += 160;
        }
        z += 160;
    }
    index = 0U;
    while (index < VOXEL_BIOME_DEFAULT_COUNT)
    {
        /* Every biome covers at least 2 percent of the sampled world. */
        FT_ASSERT(seen[index] > (250U * 250U) / 50U);
        index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_spawn_area_is_always_plains_or_hills)
{
    voxel_generation_config config;
    char seed[32];
    uint32_t seed_index;
    int32_t x;
    int32_t z;
    uint32_t biome;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    seed_index = 0U;
    while (seed_index < 24U)
    {
        std::snprintf(seed, sizeof(seed), "spawn-seed-%u", seed_index);
        z = -200;
        while (z <= 200)
        {
            x = -200;
            while (x <= 200)
            {
                biome = voxel_get_biome_index(config, x, z, seed);
                FT_ASSERT(biome == VOXEL_BIOME_PLAINS
                    || biome == VOXEL_BIOME_HILLS);
                x += 25;
            }
            z += 25;
        }
        seed_index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_spawn_point_is_dry_land_for_every_seed)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    char seed[32];
    uint32_t seed_index;
    int32_t chunk_x;
    int32_t chunk_z;
    int32_t local_x;
    int32_t local_z;
    uint32_t top;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    seed_index = 0U;
    while (seed_index < 12U)
    {
        std::snprintf(seed, sizeof(seed), "dry-spawn-seed-%u", seed_index);
        chunk_z = -3;
        while (chunk_z <= 2)
        {
            chunk_x = -3;
            while (chunk_x <= 2)
            {
                FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
                FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generate_chunk(chunk,
                    chunk_x * 16, chunk_z * 16, seed, config));
                local_z = 0;
                while (local_z < GAME_VOXEL_CHUNK_DEPTH)
                {
                    local_x = 0;
                    while (local_x < GAME_VOXEL_CHUNK_WIDTH)
                    {
                        const int32_t world_x = chunk_x * 16 + local_x;
                        const int32_t world_z = chunk_z * 16 + local_z;

                        if (world_x * world_x + world_z * world_z <= 44 * 44)
                        {
                            top = voxel_biome_test_top_block(chunk, local_x,
                                local_z);
                            FT_ASSERT_NEQ(static_cast<uint32_t>(
                                VOXEL_GENERATOR_WATER_BLOCK), top);
                            FT_ASSERT_NEQ(static_cast<uint32_t>(
                                VOXEL_GENERATOR_ICE_BLOCK), top);
                        }
                        local_x += 1;
                    }
                    local_z += 1;
                }
                FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
                chunk_x += 1;
            }
            chunk_z += 1;
        }
        seed_index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_builtin_world_fills_terrain_below_sea_level_with_water)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    const char *seed = "biome-sea-seed";
    int32_t x;
    int32_t z;
    int32_t chunk_x;
    int32_t chunk_z;
    uint32_t water_columns;
    uint32_t land_columns;
    uint32_t top;
    ft_bool found;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    found = FT_FALSE;
    x = 0;
    z = 0;
    /* Find the middle of an island region by walking out from the origin. */
    while (found == FT_FALSE && x < 24000)
    {
        z = -x;
        while (found == FT_FALSE && z <= x)
        {
            ft_bool uniform = FT_TRUE;
            int32_t probe_z = -96;

            while (uniform == FT_TRUE && probe_z <= 96)
            {
                int32_t probe_x = -96;

                while (uniform == FT_TRUE && probe_x <= 96)
                {
                    if (voxel_get_biome_index(config, x + probe_x,
                            z + probe_z, seed) != VOXEL_BIOME_ISLAND)
                        uniform = FT_FALSE;
                    probe_x += 48;
                }
                probe_z += 48;
            }
            if (uniform == FT_TRUE)
                found = FT_TRUE;
            else
                z += 96;
        }
        if (found == FT_FALSE)
            x += 96;
    }
    FT_ASSERT_EQ(FT_TRUE, found);
    water_columns = 0U;
    land_columns = 0U;
    chunk_z = -3;
    while (chunk_z <= 3)
    {
        chunk_x = -3;
        while (chunk_x <= 3)
        {
            const int32_t origin_x = (x / 16 + chunk_x) * 16;
            const int32_t origin_z = (z / 16 + chunk_z) * 16;
            int32_t local_z = 0;

            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generate_chunk(chunk, origin_x,
                origin_z, seed, config));
            while (local_z < GAME_VOXEL_CHUNK_DEPTH)
            {
                int32_t local_x = 0;

                while (local_x < GAME_VOXEL_CHUNK_WIDTH)
                {
                    top = voxel_biome_test_top_block(chunk, local_x, local_z);
                    if (top == VOXEL_GENERATOR_WATER_BLOCK)
                        water_columns += 1U;
                    else if (top != GAME_VOXEL_AIR_BLOCK)
                        land_columns += 1U;
                    local_x += 2;
                }
                local_z += 2;
            }
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
            chunk_x += 1;
        }
        chunk_z += 1;
    }
    /* Open sea with land standing in it. */
    FT_ASSERT(water_columns > 400U);
    FT_ASSERT(land_columns > 40U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_custom_biome_config_keeps_dry_terrain_below_sea_level)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    uint32_t top;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_count(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_height_profile(0U, 60, 0, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_decoration_policy(0U,
        FT_FALSE, FT_FALSE, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generate_chunk(chunk, 0, 0,
        "custom-config-seed", config));
    top = voxel_biome_test_top_block(chunk, 8, 8);
    FT_ASSERT_NEQ(static_cast<uint32_t>(VOXEL_GENERATOR_WATER_BLOCK), top);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_sequoia_forest_trees_differ_in_height_and_trunk)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    const char *seed = "biome-tree-seed";
    ft_bool seen_height[64];
    uint32_t distinct_heights;
    uint32_t thick_trunks;
    int32_t x;
    int32_t z;
    ft_bool found;
    int32_t chunk_x;
    int32_t chunk_z;
    int32_t local_x;
    int32_t local_z;
    int32_t y;
    int32_t log_count;
    uint32_t block_id;
    uint32_t index;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    found = FT_FALSE;
    x = 0;
    z = 0;
    while (found == FT_FALSE && x < 24000)
    {
        z = -x;
        while (found == FT_FALSE && z <= x)
        {
            ft_bool uniform = FT_TRUE;
            int32_t probe_z = -96;

            while (uniform == FT_TRUE && probe_z <= 96)
            {
                int32_t probe_x = -96;

                while (uniform == FT_TRUE && probe_x <= 96)
                {
                    if (voxel_get_biome_index(config, x + probe_x, z + probe_z,
                            seed) != VOXEL_BIOME_SEQUOIA_FOREST)
                        uniform = FT_FALSE;
                    probe_x += 48;
                }
                probe_z += 48;
            }
            if (uniform == FT_TRUE)
                found = FT_TRUE;
            else
                z += 96;
        }
        if (found == FT_FALSE)
            x += 96;
    }
    FT_ASSERT_EQ(FT_TRUE, found);
    index = 0U;
    while (index < 64U)
    {
        seen_height[index] = FT_FALSE;
        index += 1U;
    }
    distinct_heights = 0U;
    thick_trunks = 0U;
    chunk_z = -3;
    while (chunk_z <= 3)
    {
        chunk_x = -3;
        while (chunk_x <= 3)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generate_chunk(chunk,
                (x / 16 + chunk_x) * 16, (z / 16 + chunk_z) * 16, seed, config));
            local_z = 1;
            while (local_z < GAME_VOXEL_CHUNK_DEPTH - 1)
            {
                local_x = 1;
                while (local_x < GAME_VOXEL_CHUNK_WIDTH - 1)
                {
                    log_count = 0;
                    y = 0;
                    while (y < GAME_VOXEL_CHUNK_HEIGHT)
                    {
                        block_id = GAME_VOXEL_AIR_BLOCK;
                        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(local_x, y,
                            local_z, &block_id));
                        if (block_id == VOXEL_GENERATOR_PINE_LOG_BLOCK)
                            log_count += 1;
                        y += 1;
                    }
                    if (log_count >= 8 && log_count < 64
                        && seen_height[log_count] == FT_FALSE)
                    {
                        seen_height[log_count] = FT_TRUE;
                        distinct_heights += 1U;
                    }
                    if (log_count >= 26)
                        thick_trunks += 1U;
                    local_x += 1;
                }
                local_z += 1;
            }
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
            chunk_x += 1;
        }
        chunk_z += 1;
    }
    /* Every tree draws its own height: a forest holds many different ones, and
     * the tallest redwoods are far taller than the old fixed templates. */
    FT_ASSERT(distinct_heights >= 6U);
    FT_ASSERT(thick_trunks > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    return (1);
}

FT_TEST(test_voxel_new_biomes_define_palettes_and_vegetation)
{
    FT_ASSERT_EQ(VOXEL_GENERATOR_CANYON_ROCK_BLOCK,
        voxel_surface_block_for_biome(VOXEL_BIOME_CANYON));
    FT_ASSERT_EQ(VOXEL_GENERATOR_MUD_BLOCK,
        voxel_surface_block_for_biome(VOXEL_BIOME_SWAMP));
    FT_ASSERT_EQ(VOXEL_GENERATOR_PODZOL_BLOCK,
        voxel_surface_block_for_biome(VOXEL_BIOME_SEQUOIA_FOREST));
    FT_ASSERT_EQ(VOXEL_GENERATOR_COARSE_DIRT_BLOCK,
        voxel_surface_block_for_biome(VOXEL_BIOME_SAVANNA));
    FT_ASSERT_EQ(VOXEL_GENERATOR_GRASS_BLOCK,
        voxel_surface_block_for_biome(VOXEL_BIOME_ISLAND));
    FT_ASSERT_EQ(FT_TRUE, voxel_biome_has_trees(VOXEL_BIOME_CANYON));
    FT_ASSERT_EQ(FT_TRUE, voxel_biome_has_trees(VOXEL_BIOME_SWAMP));
    FT_ASSERT_EQ(FT_TRUE, voxel_biome_has_trees(VOXEL_BIOME_SEQUOIA_FOREST));
    FT_ASSERT_EQ(FT_TRUE, voxel_biome_has_trees(VOXEL_BIOME_SAVANNA));
    FT_ASSERT_EQ(FT_TRUE, voxel_biome_has_trees(VOXEL_BIOME_ISLAND));
    /* Sequoia trees are the tallest of the built-in trees. */
    FT_ASSERT(voxel_redwood_tree_template_variant(0U).block_count
        > voxel_large_pine_tree_template_variant(0U).block_count);
    return (1);
}

#endif
