#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-021
FT_TEST(test_voxel_ore_rule_set_range_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_range(4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-022
FT_TEST(test_voxel_ore_rule_set_range_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_range(4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-023
FT_TEST(test_voxel_ore_rule_set_depth_range_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_depth_range(2, 9);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-024
FT_TEST(test_voxel_ore_rule_set_depth_range_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_depth_range(2, 9);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-025
FT_TEST(test_voxel_ore_rule_set_vein_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_vein(4U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-026
FT_TEST(test_voxel_ore_rule_set_vein_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_vein(4U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-027
FT_TEST(test_voxel_ore_rule_set_vein_size_range_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_vein_size_range(2U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-028
FT_TEST(test_voxel_ore_rule_set_vein_size_range_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_vein_size_range(2U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-029
FT_TEST(test_voxel_ore_rule_set_frequency_range_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_frequency_range(1U, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-030
FT_TEST(test_voxel_ore_rule_set_frequency_range_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_frequency_range(1U, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-031
FT_TEST(test_voxel_ore_rule_set_enabled_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-032
FT_TEST(test_voxel_ore_rule_set_enabled_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-033
FT_TEST(test_voxel_ore_rule_set_ore_replacement_rejects_uninitialized)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_replacement(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-034
FT_TEST(test_voxel_ore_rule_set_ore_replacement_rejects_destroyed)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_ore_replacement(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-ore-INIT
FT_TEST(test_voxel_ore_rule_initialize_twice_aborts)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-ore-COPY-U
FT_TEST(test_voxel_ore_rule_copy_from_uninitialized_source_aborts)
{
    voxel_ore_rule owner;
    voxel_ore_rule source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-ore-MOVE-U
FT_TEST(test_voxel_ore_rule_move_from_uninitialized_source_aborts)
{
    voxel_ore_rule owner;
    voxel_ore_rule source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
