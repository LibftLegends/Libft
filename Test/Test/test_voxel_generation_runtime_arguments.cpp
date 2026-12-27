#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"

// VGRA-01
FT_TEST(test_voxel_generate_chunk_seed_fresh_chunk)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, "test");
        return ;
    }));
    return (1);
}

// VGRA-02
FT_TEST(test_voxel_generate_chunk_seed_destroyed_chunk)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, "test");
        return ;
    }));
    return (1);
}

// VGRA-03
FT_TEST(test_voxel_generate_chunk_origin_fresh_chunk)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test");
        return ;
    }));
    return (1);
}

// VGRA-04
FT_TEST(test_voxel_generate_chunk_origin_destroyed_chunk)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test");
        return ;
    }));
    return (1);
}

// VGRA-05
FT_TEST(test_voxel_generate_chunk_configured_fresh_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-06
FT_TEST(test_voxel_generate_chunk_configured_destroyed_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-07
FT_TEST(test_voxel_generate_chunk_configured_fresh_config)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-08
FT_TEST(test_voxel_generate_chunk_configured_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk(chunk, 0, 0, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-09
FT_TEST(test_voxel_generate_chunk_with_context_fresh_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_context(chunk, 0, 0, "test", context);
        return ;
    }));
    return (1);
}

// VGRA-10
FT_TEST(test_voxel_generate_chunk_with_context_destroyed_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_context(chunk, 0, 0, "test", context);
        return ;
    }));
    return (1);
}

// VGRA-11
FT_TEST(test_voxel_generate_chunk_with_context_fresh_context)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_context(chunk, 0, 0, "test", context);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-12
FT_TEST(test_voxel_generate_chunk_with_context_destroyed_context)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.destroy());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_context(chunk, 0, 0, "test", context);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-13
FT_TEST(test_voxel_generate_chunk_with_stage_mask_fresh_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_stage_mask(chunk, 0, 0, "test", config, VOXEL_STAGE_BASE_TERRAIN);
        return ;
    }));
    return (1);
}

// VGRA-14
FT_TEST(test_voxel_generate_chunk_with_stage_mask_destroyed_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_stage_mask(chunk, 0, 0, "test", config, VOXEL_STAGE_BASE_TERRAIN);
        return ;
    }));
    return (1);
}

// VGRA-15
FT_TEST(test_voxel_generate_chunk_with_stage_mask_fresh_config)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_stage_mask(chunk, 0, 0, "test", config, VOXEL_STAGE_BASE_TERRAIN);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-16
FT_TEST(test_voxel_generate_chunk_with_stage_mask_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_with_stage_mask(chunk, 0, 0, "test", config, VOXEL_STAGE_BASE_TERRAIN);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-17
FT_TEST(test_voxel_generate_chunk_at_world_coordinate_fresh_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_world_chunk_coordinate coordinate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.set_chunk_coordinates("1", "2"));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, coordinate, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-18
FT_TEST(test_voxel_generate_chunk_at_world_coordinate_destroyed_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_world_chunk_coordinate coordinate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.set_chunk_coordinates("1", "2"));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, coordinate, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-19
FT_TEST(test_voxel_generate_chunk_at_world_coordinate_fresh_config)
{
    voxel_generation_config config;
    voxel_world_chunk_coordinate coordinate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.set_chunk_coordinates("1", "2"));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, coordinate, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-20
FT_TEST(test_voxel_generate_chunk_at_world_coordinate_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    voxel_world_chunk_coordinate coordinate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coordinate.set_chunk_coordinates("1", "2"));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, coordinate, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-21
FT_TEST(test_voxel_generate_chunk_in_region_fresh_region)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_region region;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region(region, 0, 0, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-22
FT_TEST(test_voxel_generate_chunk_in_region_destroyed_region)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region(region, 0, 0, "test", config);
        return ;
    }));
    return (1);
}

// VGRA-23
FT_TEST(test_voxel_generate_chunk_in_region_fresh_config)
{
    voxel_generation_config config;
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region(region, 0, 0, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, region.is_chunk_loaded(0, 0));
    return (1);
}

// VGRA-24
FT_TEST(test_voxel_generate_chunk_in_region_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region(region, 0, 0, "test", config);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, region.is_chunk_loaded(0, 0));
    return (1);
}

// VGRA-25
FT_TEST(test_voxel_generate_chunk_in_region_with_context_fresh_region)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    game_voxel_region region;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region_with_context(region, 0, 0, "test", context);
        return ;
    }));
    return (1);
}

// VGRA-26
FT_TEST(test_voxel_generate_chunk_in_region_with_context_destroyed_region)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region_with_context(region, 0, 0, "test", context);
        return ;
    }));
    return (1);
}

// VGRA-27
FT_TEST(test_voxel_generate_chunk_in_region_with_context_fresh_context)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region_with_context(region, 0, 0, "test", context);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, region.is_chunk_loaded(0, 0));
    return (1);
}

// VGRA-28
FT_TEST(test_voxel_generate_chunk_in_region_with_context_destroyed_context)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_generation_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.destroy());
    game_voxel_region region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, region.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_in_region_with_context(region, 0, 0, "test", context);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, region.is_chunk_loaded(0, 0));
    return (1);
}

#endif
