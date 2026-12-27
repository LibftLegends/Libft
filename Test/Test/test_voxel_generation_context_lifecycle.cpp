#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VXC-L01
FT_TEST(test_voxel_generation_context_default_state)
{
    voxel_generation_context source;
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// VXC-L08
FT_TEST(test_voxel_generation_context_destroy_twice)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    return (1);
}

// VXC-L11
FT_TEST(test_voxel_generation_context_move_into_uninitialized_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    const uint32_t signature = source.configuration_signature();
    const uint32_t region = source.region_configuration_signature();
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.config().sea_level);
    FT_ASSERT_EQ(signature, destination.configuration_signature());
    FT_ASSERT_EQ(region, destination.region_configuration_signature());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    return (1);
}

// VXD-07
FT_TEST(test_voxel_generation_context_move_from_destroyed_source_to_u_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(0U, destination._configuration_signature);
    FT_ASSERT_EQ(0U, destination._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, destination._config.is_initialised());
    return (1);
}

// VXC-L12
FT_TEST(test_voxel_generation_context_move_into_destroyed_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    const uint32_t signature = source.configuration_signature();
    const uint32_t region = source.region_configuration_signature();
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.config().sea_level);
    FT_ASSERT_EQ(signature, destination.configuration_signature());
    FT_ASSERT_EQ(region, destination.region_configuration_signature());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    return (1);
}

// VXD-08
FT_TEST(test_voxel_generation_context_move_from_destroyed_source_to_d_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(0U, destination._configuration_signature);
    FT_ASSERT_EQ(0U, destination._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, destination._config.is_initialised());
    return (1);
}

// VXC-L13
FT_TEST(test_voxel_generation_context_move_replaces_initialized_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    const uint32_t signature = source.configuration_signature();
    const uint32_t region = source.region_configuration_signature();
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(77, destination.config().sea_level);
    FT_ASSERT_EQ(signature, destination.configuration_signature());
    FT_ASSERT_EQ(region, destination.region_configuration_signature());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    return (1);
}

// VXD-09
FT_TEST(test_voxel_generation_context_move_from_destroyed_source_to_i_destination)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_context destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, source._config.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(0U, destination._configuration_signature);
    FT_ASSERT_EQ(0U, destination._region_configuration_signature);
    FT_ASSERT_EQ(FT_FALSE, destination._config.is_initialised());
    return (1);
}

// VXC-L14
FT_TEST(test_voxel_generation_context_move_self)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(config));
    const uint32_t signature = source.configuration_signature();
    const uint32_t region = source.region_configuration_signature();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(77, source.config().sea_level);
    FT_ASSERT_EQ(signature, source.configuration_signature());
    FT_ASSERT_EQ(region, source.region_configuration_signature());
    return (1);
}

// VXC-L18
FT_TEST(test_voxel_generation_context_rejects_invalid_initialized_config)
{
    voxel_generation_context source;
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(77));
    config.biome_count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(config));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._config._initialised_state);
    FT_ASSERT_EQ(0U, source._configuration_signature);
    FT_ASSERT_EQ(0U, source._region_configuration_signature);
    return (1);
}

#endif
