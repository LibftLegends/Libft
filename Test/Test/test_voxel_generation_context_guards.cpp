#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"

// VXC-A-01
FT_TEST(test_voxel_generation_context_config_uninitialized_aborts)
{
    voxel_generation_context owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.config();
        return ;
    }));
    return (1);
}

// VXC-A-02
FT_TEST(test_voxel_generation_context_config_destroyed_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.config();
        return ;
    }));
    return (1);
}

// VXC-A-03
FT_TEST(test_voxel_generation_context_configuration_signature_uninitialized_aborts)
{
    voxel_generation_context owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configuration_signature();
        return ;
    }));
    return (1);
}

// VXC-A-04
FT_TEST(test_voxel_generation_context_configuration_signature_destroyed_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configuration_signature();
        return ;
    }));
    return (1);
}

// VXC-A-05
FT_TEST(test_voxel_generation_context_region_configuration_signature_uninitialized_aborts)
{
    voxel_generation_context owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.region_configuration_signature();
        return ;
    }));
    return (1);
}

// VXC-A-06
FT_TEST(test_voxel_generation_context_region_configuration_signature_destroyed_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.region_configuration_signature();
        return ;
    }));
    return (1);
}

// VXC-L04
FT_TEST(test_voxel_generation_context_initialize_twice_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    return (1);
}

// VXC-L17-U
FT_TEST(test_voxel_generation_context_initialize_with_uninitialized_config_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    return (1);
}

// VXC-L10
FT_TEST(test_voxel_generation_context_move_from_uninitialized_source_aborts)
{
    voxel_generation_context owner;
    voxel_generation_context source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

// VXC-L17-D
FT_TEST(test_voxel_generation_context_initialize_with_destroyed_config_aborts)
{
    voxel_generation_context owner;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    return (1);
}

#endif
