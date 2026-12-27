#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_underground_structure_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_chances(3U, 2U));
    return (1);
}

static int32_t configure_destination(voxel_underground_structure_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_chances(6U, 4U));
    return (1);
}

static int32_t verify_configured(const voxel_underground_structure_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(3U, owner.ravine_chance_percent);
    FT_ASSERT_EQ(2U, owner.cave_room_chance_percent);
    return (1);
}

static int32_t verify_reset(const voxel_underground_structure_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0U, owner.ravine_chance_percent);
    FT_ASSERT_EQ(0U, owner.cave_room_chance_percent);
    return (1);
}

// VXN-U01
FT_TEST(test_voxel_underground_structure_config_destroy_fresh_preserves_state)
{
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.ravine_chance_percent);
    FT_ASSERT_EQ(0U, source.cave_room_chance_percent);
    return (1);
}

// VXN-U02
FT_TEST(test_voxel_underground_structure_config_destroy_again_preserves_reset)
{
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U03
FT_TEST(test_voxel_underground_structure_config_initialize_after_configured_destroy)
{
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.ravine_chance_percent);
    FT_ASSERT_EQ(0U, source.cave_room_chance_percent);
    return (1);
}

// VXN-U10
FT_TEST(test_voxel_underground_structure_config_self_copy_keeps_configuration)
{
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-U04
FT_TEST(test_voxel_underground_structure_config_initialize_configured_into_fresh)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-U05
FT_TEST(test_voxel_underground_structure_config_initialize_configured_into_configured)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-U06
FT_TEST(test_voxel_underground_structure_config_initialize_configured_into_destroyed)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-U07
FT_TEST(test_voxel_underground_structure_config_initialize_destroyed_into_fresh)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U08
FT_TEST(test_voxel_underground_structure_config_initialize_destroyed_into_configured)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U09
FT_TEST(test_voxel_underground_structure_config_initialize_destroyed_into_destroyed)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U11
FT_TEST(test_voxel_underground_structure_config_move_configured_into_fresh)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U12
FT_TEST(test_voxel_underground_structure_config_move_configured_into_configured)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U13
FT_TEST(test_voxel_underground_structure_config_move_configured_into_destroyed)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U14
FT_TEST(test_voxel_underground_structure_config_move_destroyed_into_fresh)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U15
FT_TEST(test_voxel_underground_structure_config_move_destroyed_into_configured)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-U16
FT_TEST(test_voxel_underground_structure_config_move_destroyed_into_destroyed)
{
    voxel_underground_structure_config source;
    voxel_underground_structure_config destination;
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
