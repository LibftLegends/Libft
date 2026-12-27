#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXN-S-061
FT_TEST(test_voxel_layer_config_set_enabled_rejects_uninitialized)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_enabled(FT_TRUE, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-062
FT_TEST(test_voxel_layer_config_set_enabled_rejects_destroyed)
{
    voxel_layer_config owner;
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

// VXN-S-063
FT_TEST(test_voxel_layer_config_set_depths_rejects_uninitialized)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_depths(2U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-064
FT_TEST(test_voxel_layer_config_set_depths_rejects_destroyed)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_depths(2U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-065
FT_TEST(test_voxel_layer_config_set_snowline_rejects_uninitialized)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_snowline(84);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-066
FT_TEST(test_voxel_layer_config_set_snowline_rejects_destroyed)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_snowline(84);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// VXN-S-067
FT_TEST(test_voxel_layer_config_set_block_palette_rejects_uninitialized)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_block_palette(1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// VXN-S-068
FT_TEST(test_voxel_layer_config_set_block_palette_rejects_destroyed)
{
    voxel_layer_config owner;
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

// VXN-layer-INIT
FT_TEST(test_voxel_layer_config_initialize_twice_aborts)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// VXN-layer-COPY-U
FT_TEST(test_voxel_layer_config_copy_from_uninitialized_source_aborts)
{
    voxel_layer_config owner;
    voxel_layer_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// VXN-layer-MOVE-U
FT_TEST(test_voxel_layer_config_move_from_uninitialized_source_aborts)
{
    voxel_layer_config owner;
    voxel_layer_config source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

#endif
