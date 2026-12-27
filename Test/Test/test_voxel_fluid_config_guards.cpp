#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-049
FT_TEST(test_voxel_fluid_config_set_enabled_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-050
FT_TEST(test_voxel_fluid_config_set_enabled_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-051
FT_TEST(test_voxel_fluid_config_set_underground_lakes_enabled_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_lakes_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-052
FT_TEST(test_voxel_fluid_config_set_underground_lakes_enabled_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_lakes_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-053
FT_TEST(test_voxel_fluid_config_set_river_settings_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_river_settings(32, 2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-054
FT_TEST(test_voxel_fluid_config_set_river_settings_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_river_settings(32, 2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-055
FT_TEST(test_voxel_fluid_config_set_lake_settings_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_lake_settings(48, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-056
FT_TEST(test_voxel_fluid_config_set_lake_settings_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_lake_settings(48, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-057
FT_TEST(test_voxel_fluid_config_set_surface_water_depths_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_surface_water_depths(2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-058
FT_TEST(test_voxel_fluid_config_set_surface_water_depths_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_surface_water_depths(2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-059
FT_TEST(test_voxel_fluid_config_set_underground_lake_settings_rejects_uninitialized)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_lake_settings(4U, 4, 80, 2U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-060
FT_TEST(test_voxel_fluid_config_set_underground_lake_settings_rejects_destroyed)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_underground_lake_settings(4U, 4, 80, 2U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-fluid-INIT
FT_TEST(test_voxel_fluid_config_initialize_twice_aborts)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-fluid-COPY-U
FT_TEST(test_voxel_fluid_config_copy_from_uninitialized_source_aborts)
{
    voxel_fluid_config owner;
    voxel_fluid_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-fluid-MOVE-U
FT_TEST(test_voxel_fluid_config_move_from_uninitialized_source_aborts)
{
    voxel_fluid_config owner;
    voxel_fluid_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
