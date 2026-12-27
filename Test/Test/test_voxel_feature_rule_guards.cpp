#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-013
FT_TEST(test_voxel_feature_rule_set_template_rejects_uninitialized)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_template(&voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-014
FT_TEST(test_voxel_feature_rule_set_template_rejects_destroyed)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_template(&voxel_small_oak_tree_template());
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-015
FT_TEST(test_voxel_feature_rule_set_biome_range_rejects_uninitialized)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_range(0, 4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-016
FT_TEST(test_voxel_feature_rule_set_biome_range_rejects_destroyed)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_biome_range(0, 4, 80);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-017
FT_TEST(test_voxel_feature_rule_set_chance_rejects_uninitialized)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_chance(50U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-018
FT_TEST(test_voxel_feature_rule_set_chance_rejects_destroyed)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_chance(50U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-019
FT_TEST(test_voxel_feature_rule_set_requires_dry_land_rejects_uninitialized)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_requires_dry_land(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-020
FT_TEST(test_voxel_feature_rule_set_requires_dry_land_rejects_destroyed)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_requires_dry_land(FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-feature-INIT
FT_TEST(test_voxel_feature_rule_initialize_twice_aborts)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-feature-COPY-U
FT_TEST(test_voxel_feature_rule_copy_from_uninitialized_source_aborts)
{
    voxel_feature_rule owner;
    voxel_feature_rule source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-feature-MOVE-U
FT_TEST(test_voxel_feature_rule_move_from_uninitialized_source_aborts)
{
    voxel_feature_rule owner;
    voxel_feature_rule source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
