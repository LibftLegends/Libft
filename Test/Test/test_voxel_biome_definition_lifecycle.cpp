#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_config.hpp"

static int32_t configure_source(voxel_biome_definition &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_profile({80, 4, 3}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tree_template_override(&voxel_small_oak_tree_template()));
    return (1);
}

static int32_t configure_destination(voxel_biome_definition &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_profile({60, 4, 3}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tree_template_override(&voxel_small_pine_tree_template()));
    return (1);
}

static int32_t verify_configured(const voxel_biome_definition &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(80, owner.profile.surface_height);
    FT_ASSERT_EQ(4, owner.profile.height_variation);
    FT_ASSERT_EQ(3, owner.profile.topsoil_depth);
    FT_ASSERT_EQ(0U, owner.tree_template_count);
    FT_ASSERT(owner.tree_template == &voxel_small_oak_tree_template());
    return (1);
}

static int32_t verify_reset(const voxel_biome_definition &owner)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(0, owner.profile.surface_height);
    FT_ASSERT_EQ(0, owner.profile.height_variation);
    FT_ASSERT_EQ(0, owner.profile.topsoil_depth);
    FT_ASSERT_EQ(0U, owner.tree_template_count);
    FT_ASSERT(owner.tree_template == ft_nullptr);
    return (1);
}

// VXN-B01
FT_TEST(test_voxel_biome_definition_destroy_fresh_preserves_state)
{
    voxel_biome_definition source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.profile.surface_height);
    FT_ASSERT_EQ(0, source.profile.height_variation);
    FT_ASSERT_EQ(0, source.profile.topsoil_depth);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT(source.tree_template == ft_nullptr);
    return (1);
}

// VXN-B02
FT_TEST(test_voxel_biome_definition_destroy_again_preserves_reset)
{
    voxel_biome_definition source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B03
FT_TEST(test_voxel_biome_definition_initialize_after_configured_destroy)
{
    voxel_biome_definition source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, source.profile.surface_height);
    FT_ASSERT_EQ(0, source.profile.height_variation);
    FT_ASSERT_EQ(0, source.profile.topsoil_depth);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT(source.tree_template == ft_nullptr);
    return (1);
}

// VXN-B10
FT_TEST(test_voxel_biome_definition_self_copy_keeps_configuration)
{
    voxel_biome_definition source;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-B04
FT_TEST(test_voxel_biome_definition_initialize_configured_into_fresh)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-B05
FT_TEST(test_voxel_biome_definition_initialize_configured_into_configured)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-B06
FT_TEST(test_voxel_biome_definition_initialize_configured_into_destroyed)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_configured(source));
    return (1);
}

// VXN-B07
FT_TEST(test_voxel_biome_definition_initialize_destroyed_into_fresh)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B08
FT_TEST(test_voxel_biome_definition_initialize_destroyed_into_configured)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B09
FT_TEST(test_voxel_biome_definition_initialize_destroyed_into_destroyed)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B11
FT_TEST(test_voxel_biome_definition_move_configured_into_fresh)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B12
FT_TEST(test_voxel_biome_definition_move_configured_into_configured)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B13
FT_TEST(test_voxel_biome_definition_move_configured_into_destroyed)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_configured(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B14
FT_TEST(test_voxel_biome_definition_move_destroyed_into_fresh)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B15
FT_TEST(test_voxel_biome_definition_move_destroyed_into_configured)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

// VXN-B16
FT_TEST(test_voxel_biome_definition_move_destroyed_into_destroyed)
{
    voxel_biome_definition source;
    voxel_biome_definition destination;
    FT_ASSERT_EQ(1, configure_source(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, configure_destination(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_reset(destination));
    FT_ASSERT_EQ(1, verify_reset(source));
    return (1);
}

#endif
