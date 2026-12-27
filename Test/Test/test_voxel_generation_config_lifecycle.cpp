#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VGC-L04
FT_TEST(test_voxel_generation_config_destroy_uninitialized)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    return (1);
}

// VGC-L08
FT_TEST(test_voxel_generation_config_reinitialize_after_destroy)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_TRUE, source.is_initialised());
    FT_ASSERT_EQ(VOXEL_GENERATOR_SEA_LEVEL, source.sea_level);
    FT_ASSERT_EQ(voxel_generation_config_signature(destination), voxel_generation_config_signature(source));
    return (1);
}

// VGC-L11
FT_TEST(test_voxel_generation_config_copy_into_destroyed_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    const uint32_t signature = voxel_generation_config_signature(source);
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(destination));
    FT_ASSERT(destination.tree_template_count > 0U);
    FT_ASSERT(destination.tree_templates[0].blocks == destination.tree_template_blocks[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(77, source.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(source));
    FT_ASSERT(source.tree_template_count > 0U);
    FT_ASSERT(source.tree_templates[0].blocks == source.tree_template_blocks[0]);
    return (1);
}

// VGC-L13
FT_TEST(test_voxel_generation_config_copy_self)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    const uint32_t signature = voxel_generation_config_signature(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(77, source.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(source));
    FT_ASSERT(source.tree_template_count > 0U);
    FT_ASSERT(source.tree_templates[0].blocks == source.tree_template_blocks[0]);
    return (1);
}

// VGC-L16
FT_TEST(test_voxel_generation_config_move_into_uninitialized_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    const uint32_t signature = voxel_generation_config_signature(source);
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(destination));
    FT_ASSERT(destination.tree_template_count > 0U);
    FT_ASSERT(destination.tree_templates[0].blocks == destination.tree_template_blocks[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    return (1);
}

// VGC-L14
FT_TEST(test_voxel_generation_config_copy_from_destroyed_source)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

// VGC-L20
FT_TEST(test_voxel_generation_config_move_from_destroyed_source)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

// VGC-L17
FT_TEST(test_voxel_generation_config_move_into_destroyed_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    const uint32_t signature = voxel_generation_config_signature(source);
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(destination));
    FT_ASSERT(destination.tree_template_count > 0U);
    FT_ASSERT(destination.tree_templates[0].blocks == destination.tree_template_blocks[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    return (1);
}

// VXD-02
FT_TEST(test_voxel_generation_config_copy_initialize_from_destroyed_source_to_d_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

// VXD-05
FT_TEST(test_voxel_generation_config_move_from_destroyed_source_to_d_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

// VGC-L18
FT_TEST(test_voxel_generation_config_move_replaces_initialized_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_sea_level(77));
    const uint32_t signature = voxel_generation_config_signature(source);
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.sea_level);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(destination));
    FT_ASSERT(destination.tree_template_count > 0U);
    FT_ASSERT(destination.tree_templates[0].blocks == destination.tree_template_blocks[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    return (1);
}

// VXD-03
FT_TEST(test_voxel_generation_config_copy_initialize_from_destroyed_source_to_i_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

// VXD-06
FT_TEST(test_voxel_generation_config_move_from_destroyed_source_to_i_destination)
{
    voxel_generation_config source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source.biome_count);
    FT_ASSERT_EQ(0U, source.tree_template_count);
    FT_ASSERT_EQ(0, source.sea_level);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, destination.biome_count);
    FT_ASSERT_EQ(0U, destination.tree_template_count);
    FT_ASSERT_EQ(0, destination.sea_level);
    return (1);
}

#endif
