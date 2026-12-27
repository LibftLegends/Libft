#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_fluid_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_lake_settings(48, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_surface_water_depths(2U, 3U));
    return (1);
}

static int32_t configure_destination(voxel_fluid_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_lake_settings(32, 8U));
    return (1);
}

static int32_t verify_configured(const voxel_fluid_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(48, owner.lake_noise_scale);
    FT_ASSERT_EQ(4U, owner.lake_chance_percent);
    FT_ASSERT_EQ(2U, owner.surface_river_depth);
    FT_ASSERT_EQ(3U, owner.surface_lake_depth);
    return (1);
}

static int32_t verify_reset(const voxel_fluid_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0, owner.lake_noise_scale);
    FT_ASSERT_EQ(0U, owner.lake_chance_percent);
    FT_ASSERT_EQ(0U, owner.surface_river_depth);
    FT_ASSERT_EQ(0U, owner.surface_lake_depth);
    return (1);
}

// VXN-W01
FT_TEST(test_voxel_fluid_config_destroy_fresh_preserves_state)
{
    voxel_fluid_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.lake_noise_scale);
    FT_ASSERT_EQ(0U, source.lake_chance_percent);
    FT_ASSERT_EQ(0U, source.surface_river_depth);
    FT_ASSERT_EQ(0U, source.surface_lake_depth);
    return (1);
}

// VXN-W02
FT_TEST(test_voxel_fluid_config_destroy_again_preserves_reset)
{
    voxel_fluid_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W03
FT_TEST(test_voxel_fluid_config_initialize_after_configured_destroy)
{
    voxel_fluid_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.lake_noise_scale);
    FT_ASSERT_EQ(0U, source.lake_chance_percent);
    FT_ASSERT_EQ(1U, source.surface_river_depth);
    FT_ASSERT_EQ(1U, source.surface_lake_depth);
    return (1);
}

// VXN-W10
FT_TEST(test_voxel_fluid_config_self_copy_keeps_configuration)
{
    voxel_fluid_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-W04
FT_TEST(test_voxel_fluid_config_initialize_configured_into_fresh)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-W05
FT_TEST(test_voxel_fluid_config_initialize_configured_into_configured)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-W06
FT_TEST(test_voxel_fluid_config_initialize_configured_into_destroyed)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-W07
FT_TEST(test_voxel_fluid_config_initialize_destroyed_into_fresh)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W08
FT_TEST(test_voxel_fluid_config_initialize_destroyed_into_configured)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W09
FT_TEST(test_voxel_fluid_config_initialize_destroyed_into_destroyed)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W11
FT_TEST(test_voxel_fluid_config_move_configured_into_fresh)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W12
FT_TEST(test_voxel_fluid_config_move_configured_into_configured)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W13
FT_TEST(test_voxel_fluid_config_move_configured_into_destroyed)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W14
FT_TEST(test_voxel_fluid_config_move_destroyed_into_fresh)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W15
FT_TEST(test_voxel_fluid_config_move_destroyed_into_configured)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-W16
FT_TEST(test_voxel_fluid_config_move_destroyed_into_destroyed)
{
    voxel_fluid_config source;
    voxel_fluid_config destination;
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
