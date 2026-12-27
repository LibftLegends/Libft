#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"

// VGRA-37
FT_TEST(test_voxel_generation_config_add_tree_template_fresh_config)
{
    voxel_generation_config config;
    uint32_t output = UINT32_MAX;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_add_tree_template(config, voxel_small_oak_tree_template(), &output);
        return ;
    }));
    FT_ASSERT_EQ(UINT32_MAX, output);
    return (1);
}

// VGRA-38
FT_TEST(test_voxel_generation_config_add_tree_template_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    uint32_t output = UINT32_MAX;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_add_tree_template(config, voxel_small_oak_tree_template(), &output);
        return ;
    }));
    FT_ASSERT_EQ(UINT32_MAX, output);
    return (1);
}

// VGRA-39
FT_TEST(test_voxel_generation_config_remove_tree_template_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_remove_tree_template(config, 0U);
        return ;
    }));
    return (1);
}

// VGRA-40
FT_TEST(test_voxel_generation_config_remove_tree_template_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_remove_tree_template(config, 0U);
        return ;
    }));
    return (1);
}

// VGRA-41
FT_TEST(test_voxel_generation_config_clear_tree_templates_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_clear_tree_templates(config);
        return ;
    }));
    return (1);
}

// VGRA-42
FT_TEST(test_voxel_generation_config_clear_tree_templates_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_clear_tree_templates(config);
        return ;
    }));
    return (1);
}

// VGRA-43
FT_TEST(test_voxel_generation_config_assign_tree_template_to_biome_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_assign_tree_template_to_biome(config, 0U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-44
FT_TEST(test_voxel_generation_config_assign_tree_template_to_biome_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_assign_tree_template_to_biome(config, 0U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-45
FT_TEST(test_voxel_generation_config_remove_tree_template_from_biome_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_remove_tree_template_from_biome(config, 0U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-46
FT_TEST(test_voxel_generation_config_remove_tree_template_from_biome_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_remove_tree_template_from_biome(config, 0U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-47
FT_TEST(test_voxel_generation_config_get_tree_template_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_get_tree_template(config, 0U);
        return ;
    }));
    return (1);
}

// VGRA-48
FT_TEST(test_voxel_generation_config_get_tree_template_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_get_tree_template(config, 0U);
        return ;
    }));
    return (1);
}

// VGRA-49
FT_TEST(test_voxel_generation_config_signature_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_signature(config);
        return ;
    }));
    return (1);
}

// VGRA-50
FT_TEST(test_voxel_generation_config_signature_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_signature(config);
        return ;
    }));
    return (1);
}

// VGRA-51
FT_TEST(test_voxel_generation_config_is_valid_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_is_valid(config);
        return ;
    }));
    return (1);
}

// VGRA-52
FT_TEST(test_voxel_generation_config_is_valid_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_config_is_valid(config);
        return ;
    }));
    return (1);
}

// VGRA-53
FT_TEST(test_voxel_select_biome_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_select_biome(config, 7U, 1, 2);
        return ;
    }));
    return (1);
}

// VGRA-54
FT_TEST(test_voxel_select_biome_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_select_biome(config, 7U, 1, 2);
        return ;
    }));
    return (1);
}

// VGRA-55
FT_TEST(test_voxel_get_biome_zone_width_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_zone_width(config, 7U);
        return ;
    }));
    return (1);
}

// VGRA-56
FT_TEST(test_voxel_get_biome_zone_width_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_zone_width(config, 7U);
        return ;
    }));
    return (1);
}

// VGRA-57
FT_TEST(test_voxel_get_biome_zone_width_for_biome_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_zone_width_for_biome(config, 7U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-58
FT_TEST(test_voxel_get_biome_zone_width_for_biome_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_zone_width_for_biome(config, 7U, 0U);
        return ;
    }));
    return (1);
}

// VGRA-59
FT_TEST(test_voxel_get_biome_index_fresh_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_index(config, 1, 2, "test");
        return ;
    }));
    return (1);
}

// VGRA-60
FT_TEST(test_voxel_get_biome_index_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_get_biome_index(config, 1, 2, "test");
        return ;
    }));
    return (1);
}

// VGRA-61
FT_TEST(test_voxel_generation_context_initialize_fresh_config)
{
    voxel_generation_config config;
    voxel_generation_context context;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_context_initialize(context, config);
        return ;
    }));
    return (1);
}

// VGRA-62
FT_TEST(test_voxel_generation_context_initialize_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    voxel_generation_context context;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generation_context_initialize(context, config);
        return ;
    }));
    return (1);
}

// VGRA-63
FT_TEST(test_voxel_default_generation_config_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_TRUE, config.is_initialised());
    FT_ASSERT_EQ(VOXEL_GENERATOR_SEA_LEVEL, config.sea_level);
    FT_ASSERT(voxel_generation_config_is_valid(config));
    return (1);
}

// VGRA-64
FT_TEST(test_voxel_default_generation_config_active_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(71));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_default_generation_config(config);
        return ;
    }));
    FT_ASSERT_EQ(71, config.sea_level);
    return (1);
}

#endif
