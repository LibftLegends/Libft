#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_ore_rule &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_range(4, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_depth_range(2, 9));
    return (1);
}

static int32_t configure_destination(voxel_ore_rule &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_range(8, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_depth_range(3, 5));
    return (1);
}

static int32_t verify_configured(const voxel_ore_rule &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(4, owner.minimum_height);
    FT_ASSERT_EQ(80, owner.maximum_height);
    FT_ASSERT_EQ(2, owner.minimum_depth);
    FT_ASSERT_EQ(9, owner.maximum_depth);
    return (1);
}

static int32_t verify_reset(const voxel_ore_rule &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0, owner.minimum_height);
    FT_ASSERT_EQ(0, owner.maximum_height);
    FT_ASSERT_EQ(0, owner.minimum_depth);
    FT_ASSERT_EQ(0, owner.maximum_depth);
    return (1);
}

// VXN-O01
FT_TEST(test_voxel_ore_rule_destroy_fresh_preserves_state)
{
    voxel_ore_rule source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.minimum_height);
    FT_ASSERT_EQ(0, source.maximum_height);
    FT_ASSERT_EQ(0, source.minimum_depth);
    FT_ASSERT_EQ(0, source.maximum_depth);
    return (1);
}

// VXN-O02
FT_TEST(test_voxel_ore_rule_destroy_again_preserves_reset)
{
    voxel_ore_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O03
FT_TEST(test_voxel_ore_rule_initialize_after_configured_destroy)
{
    voxel_ore_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.minimum_height);
    FT_ASSERT_EQ(0, source.maximum_height);
    FT_ASSERT_EQ(0, source.minimum_depth);
    FT_ASSERT_EQ(0, source.maximum_depth);
    return (1);
}

// VXN-O10
FT_TEST(test_voxel_ore_rule_self_copy_keeps_configuration)
{
    voxel_ore_rule source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-O04
FT_TEST(test_voxel_ore_rule_initialize_configured_into_fresh)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-O05
FT_TEST(test_voxel_ore_rule_initialize_configured_into_configured)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-O06
FT_TEST(test_voxel_ore_rule_initialize_configured_into_destroyed)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-O07
FT_TEST(test_voxel_ore_rule_initialize_destroyed_into_fresh)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O08
FT_TEST(test_voxel_ore_rule_initialize_destroyed_into_configured)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O09
FT_TEST(test_voxel_ore_rule_initialize_destroyed_into_destroyed)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O11
FT_TEST(test_voxel_ore_rule_move_configured_into_fresh)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O12
FT_TEST(test_voxel_ore_rule_move_configured_into_configured)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O13
FT_TEST(test_voxel_ore_rule_move_configured_into_destroyed)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O14
FT_TEST(test_voxel_ore_rule_move_destroyed_into_fresh)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O15
FT_TEST(test_voxel_ore_rule_move_destroyed_into_configured)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-O16
FT_TEST(test_voxel_ore_rule_move_destroyed_into_destroyed)
{
    voxel_ore_rule source;
    voxel_ore_rule destination;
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
