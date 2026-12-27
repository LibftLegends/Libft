#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-035
FT_TEST(test_voxel_underground_structure_config_set_enabled_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-036
FT_TEST(test_voxel_underground_structure_config_set_enabled_rejects_destroyed)
{
    voxel_underground_structure_config owner;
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

// VXN-S-037
FT_TEST(test_voxel_underground_structure_config_set_chances_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_chances(3U, 2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-038
FT_TEST(test_voxel_underground_structure_config_set_chances_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_chances(3U, 2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-039
FT_TEST(test_voxel_underground_structure_config_set_height_range_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_height_range(4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-040
FT_TEST(test_voxel_underground_structure_config_set_height_range_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_height_range(4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-041
FT_TEST(test_voxel_underground_structure_config_set_shape_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_shape(2U, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-042
FT_TEST(test_voxel_underground_structure_config_set_shape_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_shape(2U, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-043
FT_TEST(test_voxel_underground_structure_config_set_cave_shape_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cave_shape(2U, 3U, 25U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-044
FT_TEST(test_voxel_underground_structure_config_set_cave_shape_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cave_shape(2U, 3U, 25U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-045
FT_TEST(test_voxel_underground_structure_config_set_cave_entrances_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cave_entrances(10U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-046
FT_TEST(test_voxel_underground_structure_config_set_cave_entrances_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cave_entrances(10U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-047
FT_TEST(test_voxel_underground_structure_config_set_cavern_rooms_rejects_uninitialized)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cavern_rooms(FT_TRUE, 4U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-048
FT_TEST(test_voxel_underground_structure_config_set_cavern_rooms_rejects_destroyed)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_cavern_rooms(FT_TRUE, 4U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-underground_structure-INIT
FT_TEST(test_voxel_underground_structure_config_initialize_twice_aborts)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-underground_structure-COPY-U
FT_TEST(test_voxel_underground_structure_config_copy_from_uninitialized_source_aborts)
{
    voxel_underground_structure_config owner;
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-underground_structure-MOVE-U
FT_TEST(test_voxel_underground_structure_config_move_from_uninitialized_source_aborts)
{
    voxel_underground_structure_config owner;
    voxel_underground_structure_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
