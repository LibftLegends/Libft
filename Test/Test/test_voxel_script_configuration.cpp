#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_scripting_bridge.hpp"
#include "../../Modules/Game/game_world.hpp"

static int32_t run_voxel_config_script(const char *text, int32_t expected_error,
    voxel_generation_config &config)
{
    ft_sharedptr<game_world> world;
    game_script_bridge bridge;
    game_voxel_chunk chunk;
    ft_string script;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT(world.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize(text));
    FT_ASSERT_EQ(expected_error, voxel_script_execute(bridge, script, chunk,
        0, 0, "test-seed", config, "Scripting"));
    uint32_t block = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block);
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    return (1);
}

// VXS-01
FT_TEST(test_voxel_script_biome_control)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.set_biome_size_control_enabled(FT_TRUE));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_set_biome_size_control(1)",
        FT_ERR_SUCCESS, config));
    FT_ASSERT_EQ(FT_TRUE, config.enable_biome_size_control);
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-02
FT_TEST(test_voxel_script_global_biome_range)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.set_biome_size_range(48, 96));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_set_biome_size_range(48, 96)",
        FT_ERR_SUCCESS, config));
    FT_ASSERT_EQ(48, config.biome_size_min);
    FT_ASSERT_EQ(96, config.biome_size_max);
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-03
FT_TEST(test_voxel_script_local_biome_range)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.set_biome_size_range_for_biome(0U, 64, 128));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_set_biome_size_range_for_biome(0, 64, 128)",
        FT_ERR_SUCCESS, config));
    FT_ASSERT_EQ(64, config.biome_size_min_by_biome[0]);
    FT_ASSERT_EQ(128, config.biome_size_max_by_biome[0]);
    FT_ASSERT_EQ(FT_TRUE, config.biome_size_override_enabled[0]);
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-04
FT_TEST(test_voxel_script_invalid_number)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_set_sea_level('invalid')",
        FT_ERR_INVALID_ARGUMENT, config));
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-05
FT_TEST(test_voxel_script_signed_overflow)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_set_sea_level(2147483648)",
        FT_ERR_OUT_OF_RANGE, config));
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-06
FT_TEST(test_voxel_script_unsigned_overflow)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(1, run_voxel_config_script("voxel_write_generated_block(1, 2, 3, 4294967296)",
        FT_ERR_OUT_OF_RANGE, config));
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

// VXS-07
FT_TEST(test_voxel_script_empty_input)
{
    voxel_generation_config config;
    voxel_generation_config expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_biome_size_control_enabled(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(config));
    FT_ASSERT_EQ(1, run_voxel_config_script("",
        FT_ERR_SUCCESS, config));
    FT_ASSERT_EQ(voxel_generation_config_signature(expected), voxel_generation_config_signature(config));
    return (1);
}

#endif
