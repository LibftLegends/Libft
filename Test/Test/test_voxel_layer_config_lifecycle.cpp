#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_layer_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_snowline(84));
    return (1);
}

static int32_t configure_destination(voxel_layer_config &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_snowline(63));
    return (1);
}

static int32_t verify_configured(const voxel_layer_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(84, owner.snow_cap_minimum_height);
    return (1);
}

static int32_t verify_reset(const voxel_layer_config &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0, owner.snow_cap_minimum_height);
    return (1);
}

// VXN-L01
FT_TEST(test_voxel_layer_config_destroy_fresh_preserves_state)
{
    voxel_layer_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.snow_cap_minimum_height);
    return (1);
}

// VXN-L02
FT_TEST(test_voxel_layer_config_destroy_again_preserves_reset)
{
    voxel_layer_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L03
FT_TEST(test_voxel_layer_config_initialize_after_configured_destroy)
{
    voxel_layer_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.snow_cap_minimum_height);
    return (1);
}

// VXN-L10
FT_TEST(test_voxel_layer_config_self_copy_keeps_configuration)
{
    voxel_layer_config source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-L04
FT_TEST(test_voxel_layer_config_initialize_configured_into_fresh)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-L05
FT_TEST(test_voxel_layer_config_initialize_configured_into_configured)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-L06
FT_TEST(test_voxel_layer_config_initialize_configured_into_destroyed)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-L07
FT_TEST(test_voxel_layer_config_initialize_destroyed_into_fresh)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L08
FT_TEST(test_voxel_layer_config_initialize_destroyed_into_configured)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L09
FT_TEST(test_voxel_layer_config_initialize_destroyed_into_destroyed)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L11
FT_TEST(test_voxel_layer_config_move_configured_into_fresh)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L12
FT_TEST(test_voxel_layer_config_move_configured_into_configured)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L13
FT_TEST(test_voxel_layer_config_move_configured_into_destroyed)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L14
FT_TEST(test_voxel_layer_config_move_destroyed_into_fresh)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L15
FT_TEST(test_voxel_layer_config_move_destroyed_into_configured)
{
    voxel_layer_config source;
    voxel_layer_config destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-L16
FT_TEST(test_voxel_layer_config_move_destroyed_into_destroyed)
{
    voxel_layer_config source;
    voxel_layer_config destination;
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
