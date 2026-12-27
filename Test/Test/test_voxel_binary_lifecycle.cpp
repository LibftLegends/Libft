#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_generation.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include <cstdio>

// VXP-L30
FT_TEST(test_voxel_binary_fresh_serialize_config)
{
    voxel_generation_config config;
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.append_u32_le(42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_serialize(config, bytes);
        return ;
    }));
    FT_ASSERT_EQ(4U, bytes.size());
    FT_ASSERT_EQ(42U, bytes.data()[0]);
    return (1);
}

// VXP-L31
FT_TEST(test_voxel_binary_destroyed_serialize_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.append_u32_le(42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_serialize(config, bytes);
        return ;
    }));
    FT_ASSERT_EQ(4U, bytes.size());
    FT_ASSERT_EQ(42U, bytes.data()[0]);
    return (1);
}

// VXP-L32
FT_TEST(test_voxel_binary_fresh_save_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_save_file("voxel_guard_config.bin", config);
        return ;
    }));
    return (1);
}

// VXP-L33
FT_TEST(test_voxel_binary_destroyed_save_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_save_file("voxel_guard_config.bin", config);
        return ;
    }));
    return (1);
}

// VXP-L34
FT_TEST(test_voxel_binary_fresh_serialize_buffer)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_serialize(config, bytes);
        return ;
    }));
    return (1);
}

// VXP-L35
FT_TEST(test_voxel_binary_destroyed_serialize_buffer)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_serialize(config, bytes);
        return ;
    }));
    return (1);
}

// VXP-L36
FT_TEST(test_voxel_binary_fresh_deserialize_buffer)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_deserialize(config, bytes);
        return ;
    }));
    return (1);
}

// VXP-L37
FT_TEST(test_voxel_binary_destroyed_deserialize_buffer)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_deserialize(config, bytes);
        return ;
    }));
    return (1);
}

// VXP-L38
FT_TEST(test_voxel_binary_restore_destroyed_from_bytes)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    const uint32_t signature = voxel_generation_config_signature(config);
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_serialize(config, bytes));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_deserialize(config, bytes));
    FT_ASSERT_EQ(FT_TRUE, config.is_initialised());
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

// VXP-L39
FT_TEST(test_voxel_binary_restore_destroyed_from_file)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    const uint32_t signature = voxel_generation_config_signature(config);
    const char *path = "voxel_vxp_restore.bin";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    const int32_t result = voxel_generation_config_load_file(path, config);
    (void)std::remove(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_TRUE, config.is_initialised());
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(config));
    return (1);
}

#endif
