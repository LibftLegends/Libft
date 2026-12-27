#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"

// VGRA-65
FT_TEST(test_voxel_generation_config_set_biome_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_biome_definition operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_biome(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-66
FT_TEST(test_voxel_generation_config_set_biome_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_biome_definition operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_biome(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-67
FT_TEST(test_voxel_generation_config_set_feature_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_feature_rule operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_feature(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-68
FT_TEST(test_voxel_generation_config_set_feature_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_feature_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_feature(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-69
FT_TEST(test_voxel_generation_config_set_ore_rule_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_ore_rule operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_ore_rule(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-70
FT_TEST(test_voxel_generation_config_set_ore_rule_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_ore_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_ore_rule(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-71
FT_TEST(test_voxel_generation_config_set_underground_structures_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_underground_structure_config operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_underground_structures(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-72
FT_TEST(test_voxel_generation_config_set_underground_structures_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_underground_structure_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_underground_structures(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-73
FT_TEST(test_voxel_generation_config_set_fluids_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_fluid_config operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_fluids(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-74
FT_TEST(test_voxel_generation_config_set_fluids_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_fluid_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_fluids(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-75
FT_TEST(test_voxel_generation_config_set_layers_fresh_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_layer_config operand;
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_layers(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VGRA-76
FT_TEST(test_voxel_generation_config_set_layers_destroyed_operand)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    voxel_layer_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.destroy());
    const uint32_t signature = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)config.set_layers(operand);
        return ;
    }));
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

#endif
