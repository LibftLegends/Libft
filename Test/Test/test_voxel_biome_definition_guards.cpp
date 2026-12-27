#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-001
FT_TEST(test_voxel_biome_definition_set_profile_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_profile({80, 4, 3});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-002
FT_TEST(test_voxel_biome_definition_set_profile_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_profile({80, 4, 3});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-003
FT_TEST(test_voxel_biome_definition_set_block_palette_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_block_palette(1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-004
FT_TEST(test_voxel_biome_definition_set_block_palette_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_block_palette(1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-005
FT_TEST(test_voxel_biome_definition_set_decoration_policy_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_decoration_policy(FT_TRUE, FT_TRUE, 5U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-006
FT_TEST(test_voxel_biome_definition_set_decoration_policy_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_decoration_policy(FT_TRUE, FT_TRUE, 5U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-007
FT_TEST(test_voxel_biome_definition_set_snow_cap_policy_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_snow_cap_policy(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-008
FT_TEST(test_voxel_biome_definition_set_snow_cap_policy_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_snow_cap_policy(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-009
FT_TEST(test_voxel_biome_definition_set_mountain_ridge_policy_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridge_policy(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-010
FT_TEST(test_voxel_biome_definition_set_mountain_ridge_policy_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_mountain_ridge_policy(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-011
FT_TEST(test_voxel_biome_definition_set_tree_template_override_rejects_uninitialized)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_tree_template_override(&voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-012
FT_TEST(test_voxel_biome_definition_set_tree_template_override_rejects_destroyed)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_tree_template_override(&voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-biome-INIT
FT_TEST(test_voxel_biome_definition_initialize_twice_aborts)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-biome-COPY-U
FT_TEST(test_voxel_biome_definition_copy_from_uninitialized_source_aborts)
{
    voxel_biome_definition owner;
    voxel_biome_definition source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-biome-MOVE-U
FT_TEST(test_voxel_biome_definition_move_from_uninitialized_source_aborts)
{
    voxel_biome_definition owner;
    voxel_biome_definition source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
