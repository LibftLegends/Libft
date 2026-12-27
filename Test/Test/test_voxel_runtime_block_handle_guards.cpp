#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "test_voxel_block_registry_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

// VXR-L01
FT_TEST(test_voxel_runtime_block_handle_get_id_fresh_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_id();
        return ;
    }));
    return (1);
}

// VXR-L02
FT_TEST(test_voxel_runtime_block_handle_get_id_destroyed_aborts)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_id();
        return ;
    }));
    return (1);
}

// VXR-L03
FT_TEST(test_voxel_runtime_block_handle_get_metadata_fresh_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_metadata();
        return ;
    }));
    return (1);
}

// VXR-L04
FT_TEST(test_voxel_runtime_block_handle_get_metadata_destroyed_aborts)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_metadata();
        return ;
    }));
    return (1);
}

// VXR-L05
FT_TEST(test_voxel_runtime_block_handle_get_name_fresh_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_name();
        return ;
    }));
    return (1);
}

// VXR-L06
FT_TEST(test_voxel_runtime_block_handle_get_name_destroyed_aborts)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_name();
        return ;
    }));
    return (1);
}

// VXR-L07
FT_TEST(test_voxel_runtime_block_handle_get_asset_path_fresh_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP);
        return ;
    }));
    return (1);
}

// VXR-L08
FT_TEST(test_voxel_runtime_block_handle_get_asset_path_destroyed_aborts)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP);
        return ;
    }));
    return (1);
}

// VXR-L09
FT_TEST(test_voxel_runtime_block_handle_get_asset_data_fresh_aborts)
{
    voxel_runtime_block_handle source;
    ft_size_t size = 123U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
        return ;
    }));
    return (1);
}

// VXR-L10
FT_TEST(test_voxel_runtime_block_handle_get_asset_data_destroyed_aborts)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_size_t size = 123U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
        return ;
    }));
    return (1);
}

// VXB-H01
FT_TEST(test_voxel_runtime_block_handle_initialize_from_uninitialised_source_aborts)
{
    voxel_runtime_block_handle source;
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.initialize(source);
        return ;
    }));
    return (1);
}

// VXR-L11
FT_TEST(test_voxel_runtime_block_handle_initialize_fresh_self_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize(source);
        return ;
    }));
    return (1);
}

// VXB-H02
FT_TEST(test_voxel_runtime_block_handle_move_from_uninitialised_source_aborts)
{
    voxel_runtime_block_handle source;
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(source);
        return ;
    }));
    return (1);
}

// VXR-L16
FT_TEST(test_voxel_runtime_block_handle_move_fresh_self_aborts)
{
    voxel_runtime_block_handle source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.move(source);
        return ;
    }));
    return (1);
}

// VXR-L21
FT_TEST(test_voxel_runtime_block_handle_destroy_fresh_preserves_state)
{
    voxel_runtime_block_handle source;
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

#endif
