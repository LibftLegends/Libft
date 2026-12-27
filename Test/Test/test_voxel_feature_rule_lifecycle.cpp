#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_feature_rule &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_chance(50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_template(&voxel_small_oak_tree_template()));
    return (1);
}

static int32_t configure_destination(voxel_feature_rule &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_chance(25U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_template(&voxel_small_pine_tree_template()));
    return (1);
}

static int32_t verify_configured(const voxel_feature_rule &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(50U, owner.chance_percent);
    FT_ASSERT_EQ(-1, owner.biome_index);
    FT_ASSERT(owner.template_data == &voxel_small_oak_tree_template());
    return (1);
}

static int32_t verify_reset(const voxel_feature_rule &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0U, owner.chance_percent);
    FT_ASSERT_EQ(-1, owner.biome_index);
    FT_ASSERT(owner.template_data == ft_nullptr);
    return (1);
}

// VXN-F01
FT_TEST(test_voxel_feature_rule_destroy_fresh_preserves_state)
{
    voxel_feature_rule source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.chance_percent);
    FT_ASSERT_EQ(-1, source.biome_index);
    FT_ASSERT(source.template_data == ft_nullptr);
    return (1);
}

// VXN-F02
FT_TEST(test_voxel_feature_rule_destroy_again_preserves_reset)
{
    voxel_feature_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F03
FT_TEST(test_voxel_feature_rule_initialize_after_configured_destroy)
{
    voxel_feature_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.chance_percent);
    FT_ASSERT_EQ(-1, source.biome_index);
    FT_ASSERT(source.template_data == ft_nullptr);
    return (1);
}

// VXN-F10
FT_TEST(test_voxel_feature_rule_self_copy_keeps_configuration)
{
    voxel_feature_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-F04
FT_TEST(test_voxel_feature_rule_initialize_configured_into_fresh)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-F05
FT_TEST(test_voxel_feature_rule_initialize_configured_into_configured)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-F06
FT_TEST(test_voxel_feature_rule_initialize_configured_into_destroyed)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-F07
FT_TEST(test_voxel_feature_rule_initialize_destroyed_into_fresh)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F08
FT_TEST(test_voxel_feature_rule_initialize_destroyed_into_configured)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F09
FT_TEST(test_voxel_feature_rule_initialize_destroyed_into_destroyed)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F11
FT_TEST(test_voxel_feature_rule_move_configured_into_fresh)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F12
FT_TEST(test_voxel_feature_rule_move_configured_into_configured)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F13
FT_TEST(test_voxel_feature_rule_move_configured_into_destroyed)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F14
FT_TEST(test_voxel_feature_rule_move_destroyed_into_fresh)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F15
FT_TEST(test_voxel_feature_rule_move_destroyed_into_configured)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-F16
FT_TEST(test_voxel_feature_rule_move_destroyed_into_destroyed)
{
    voxel_feature_rule source;
    voxel_feature_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

#endif
