#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VGC-S-002
FT_TEST(test_voxel_generation_config_set_sea_level_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_sea_level(68);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-003
FT_TEST(test_voxel_generation_config_set_noise_scales_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_noise_scales(40, 10, 65);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-004
FT_TEST(test_voxel_generation_config_set_noise_scales_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_noise_scales(40, 10, 65);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-005
FT_TEST(test_voxel_generation_config_set_biome_size_control_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_control_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-006
FT_TEST(test_voxel_generation_config_set_biome_size_control_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_control_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-007
FT_TEST(test_voxel_generation_config_set_biome_size_range_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_range(48, 96);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-008
FT_TEST(test_voxel_generation_config_set_biome_size_range_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_range(48, 96);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-009
FT_TEST(test_voxel_generation_config_set_biome_size_range_for_biome_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_range_for_biome(0U, 48, 96);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-010
FT_TEST(test_voxel_generation_config_set_biome_size_range_for_biome_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_range_for_biome(0U, 48, 96);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-011
FT_TEST(test_voxel_generation_config_set_biome_size_override_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_override_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-012
FT_TEST(test_voxel_generation_config_set_biome_size_override_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_size_override_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-013
FT_TEST(test_voxel_generation_config_set_water_chance_percent_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_water_chance_percent(55U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-014
FT_TEST(test_voxel_generation_config_set_water_chance_percent_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_water_chance_percent(55U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-015
FT_TEST(test_voxel_generation_config_set_biome_count_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-016
FT_TEST(test_voxel_generation_config_set_biome_count_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-017
FT_TEST(test_voxel_generation_config_set_biome_selector_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_selector(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-018
FT_TEST(test_voxel_generation_config_set_biome_selector_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_selector(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-019
FT_TEST(test_voxel_generation_config_set_cross_chunk_writer_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_writer(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-020
FT_TEST(test_voxel_generation_config_set_cross_chunk_writer_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_writer(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-021
FT_TEST(test_voxel_generation_config_set_cross_chunk_reader_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_reader(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-022
FT_TEST(test_voxel_generation_config_set_cross_chunk_reader_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_reader(ft_nullptr, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-023
FT_TEST(test_voxel_generation_config_set_biome_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_biome_definition operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-024
FT_TEST(test_voxel_generation_config_set_biome_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_biome_definition operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-025
FT_TEST(test_voxel_generation_config_set_biome_profile_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_profile(0U, {80, 4, 3});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-026
FT_TEST(test_voxel_generation_config_set_biome_profile_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_profile(0U, {80, 4, 3});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-027
FT_TEST(test_voxel_generation_config_set_biome_height_profile_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_height_profile(0U, 80, 4, 3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-028
FT_TEST(test_voxel_generation_config_set_biome_height_profile_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_height_profile(0U, 80, 4, 3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-029
FT_TEST(test_voxel_generation_config_set_biome_block_palette_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_block_palette(0U, 1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-030
FT_TEST(test_voxel_generation_config_set_biome_block_palette_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_block_palette(0U, 1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-031
FT_TEST(test_voxel_generation_config_set_biome_decoration_policy_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_decoration_policy(0U, FT_TRUE, FT_TRUE, 5U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-032
FT_TEST(test_voxel_generation_config_set_biome_decoration_policy_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_decoration_policy(0U, FT_TRUE, FT_TRUE, 5U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-033
FT_TEST(test_voxel_generation_config_set_biome_snow_caps_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_snow_caps_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-034
FT_TEST(test_voxel_generation_config_set_biome_snow_caps_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_snow_caps_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-035
FT_TEST(test_voxel_generation_config_set_biome_mountain_ridges_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_mountain_ridges_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-036
FT_TEST(test_voxel_generation_config_set_biome_mountain_ridges_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_mountain_ridges_enabled(0U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-037
FT_TEST(test_voxel_generation_config_set_biome_tree_template_override_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_tree_template_override(0U, &voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-038
FT_TEST(test_voxel_generation_config_set_biome_tree_template_override_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_tree_template_override(0U, &voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-039
FT_TEST(test_voxel_generation_config_set_feature_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_feature_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_feature(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-040
FT_TEST(test_voxel_generation_config_set_feature_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_feature_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_feature(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-041
FT_TEST(test_voxel_generation_config_set_ore_rule_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_ore_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_rule(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-042
FT_TEST(test_voxel_generation_config_set_ore_rule_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_ore_rule operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_rule(0U, operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-043
FT_TEST(test_voxel_generation_config_set_underground_structures_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_underground_structure_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_structures(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-044
FT_TEST(test_voxel_generation_config_set_underground_structures_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_underground_structure_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_structures(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-045
FT_TEST(test_voxel_generation_config_set_fluids_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_fluid_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_fluids(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-046
FT_TEST(test_voxel_generation_config_set_fluids_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_fluid_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_fluids(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-047
FT_TEST(test_voxel_generation_config_set_layers_rejects_uninitialized)
{
    voxel_generation_config owner;
    voxel_layer_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_layers(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-048
FT_TEST(test_voxel_generation_config_set_layers_rejects_destroyed)
{
    voxel_generation_config owner;
    voxel_layer_config operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_layers(operand);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-049
FT_TEST(test_voxel_generation_config_set_feature_count_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_feature_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-050
FT_TEST(test_voxel_generation_config_set_feature_count_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_feature_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-051
FT_TEST(test_voxel_generation_config_set_ore_rule_count_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_rule_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-052
FT_TEST(test_voxel_generation_config_set_ore_rule_count_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_rule_count(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-053
FT_TEST(test_voxel_generation_config_set_biome_transitions_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_transitions_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-054
FT_TEST(test_voxel_generation_config_set_biome_transitions_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_transitions_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-055
FT_TEST(test_voxel_generation_config_set_biome_transition_settings_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_transition_settings(23, 55U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-056
FT_TEST(test_voxel_generation_config_set_biome_transition_settings_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_transition_settings(23, 55U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-057
FT_TEST(test_voxel_generation_config_set_mountain_ridges_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridges_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-058
FT_TEST(test_voxel_generation_config_set_mountain_ridges_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridges_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-059
FT_TEST(test_voxel_generation_config_set_erosion_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_erosion_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-060
FT_TEST(test_voxel_generation_config_set_erosion_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_erosion_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-061
FT_TEST(test_voxel_generation_config_set_mountain_ridge_settings_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridge_settings(32, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-062
FT_TEST(test_voxel_generation_config_set_mountain_ridge_settings_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridge_settings(32, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-063
FT_TEST(test_voxel_generation_config_set_erosion_settings_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_erosion_settings(32, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-064
FT_TEST(test_voxel_generation_config_set_erosion_settings_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_erosion_settings(32, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-S-065
FT_TEST(test_voxel_generation_config_set_cross_chunk_features_enabled_rejects_uninitialized)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_features_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VGC-S-066
FT_TEST(test_voxel_generation_config_set_cross_chunk_features_enabled_rejects_destroyed)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cross_chunk_features_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VGC-L03
FT_TEST(test_voxel_generation_config_initialize_twice_aborts)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VGC-L09
FT_TEST(test_voxel_generation_config_copy_from_uninitialized_source_aborts)
{
    voxel_generation_config owner;
    voxel_generation_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VGC-L15
FT_TEST(test_voxel_generation_config_move_from_uninitialized_source_aborts)
{
    voxel_generation_config owner;
    voxel_generation_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
