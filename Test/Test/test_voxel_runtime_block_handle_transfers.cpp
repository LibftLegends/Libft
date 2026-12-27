#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "test_voxel_block_registry_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

// VXR-L12
FT_TEST(test_voxel_runtime_block_handle_initialize_destroyed_into_fresh)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXR-L13
FT_TEST(test_voxel_runtime_block_handle_initialize_destroyed_into_live)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    voxel_runtime_block_handle witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, witness));
    FT_ASSERT_EQ(2U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXB-H03
FT_TEST(test_voxel_runtime_block_handle_initialize_from_destroyed_source_propagates_destroyed)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXB-H05
FT_TEST(test_voxel_runtime_block_handle_self_initialize_preserves_reference)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, source.get_name());
    FT_ASSERT(source.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, source.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, source._block->handle_references.load());
    return (1);
}

// VXR-L14
FT_TEST(test_voxel_runtime_block_handle_initialize_live_into_destroyed)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_EQ(2U, source._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXR-L15
FT_TEST(test_voxel_runtime_block_handle_initialize_live_into_live)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    voxel_runtime_block_handle witness;
    voxel_block_registration previous = fixture.registration;
    previous.name = "test:previous";
    uint32_t previous_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block(previous, &previous_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(previous_id, witness));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(previous_id, destination));
    FT_ASSERT_EQ(2U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(1U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_EQ(2U, source._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXB-H07
FT_TEST(test_voxel_runtime_block_handle_copy_keeps_block_alive_after_unregister)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_EQ(2U, source._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXR-L17
FT_TEST(test_voxel_runtime_block_handle_move_destroyed_into_fresh)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXR-L18
FT_TEST(test_voxel_runtime_block_handle_move_destroyed_into_live)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    voxel_runtime_block_handle witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, witness));
    FT_ASSERT_EQ(2U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXB-H04
FT_TEST(test_voxel_runtime_block_handle_move_from_destroyed_source_propagates_destroyed)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    return (1);
}

// VXB-H06
FT_TEST(test_voxel_runtime_block_handle_self_move_preserves_reference)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, source.get_name());
    FT_ASSERT(source.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, source.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, source._block->handle_references.load());
    return (1);
}

// VXR-L19
FT_TEST(test_voxel_runtime_block_handle_move_live_into_destroyed)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXR-L20
FT_TEST(test_voxel_runtime_block_handle_move_live_into_live)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    voxel_runtime_block_handle witness;
    voxel_block_registration previous = fixture.registration;
    previous.name = "test:previous";
    uint32_t previous_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block(previous, &previous_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(previous_id, witness));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(previous_id, destination));
    FT_ASSERT_EQ(2U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(1U, witness._block->handle_references.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXB-H08
FT_TEST(test_voxel_runtime_block_handle_move_transfers_reference)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_TRUE, destination.is_valid());
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, destination.get_name());
    FT_ASSERT(destination.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, destination.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", destination.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = destination.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, destination._block->handle_references.load());
    return (1);
}

// VXB-H10
FT_TEST(test_voxel_runtime_block_handle_invalid_face_zeros_size)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    ft_size_t size = 19U;
    FT_ASSERT(source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_COUNT, &size) == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// VXB-H11
FT_TEST(test_voxel_runtime_block_handle_null_size_output_returns_null)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT(source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    return (1);
}

// VXR-L22
FT_TEST(test_voxel_runtime_block_handle_destroy_twice)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, source.is_valid());
    return (1);
}

// VXR-L23
FT_TEST(test_voxel_runtime_block_handle_reacquire_destroyed_output)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, source.get_name());
    FT_ASSERT(source.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, source.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, source._block->handle_references.load());
    return (1);
}

// VXR-L24
FT_TEST(test_voxel_runtime_block_handle_copy_lock_failure_retries)
{
    voxel_registry_fixture fixture;
    voxel_runtime_block_handle source;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(fixture.identifier, source));
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    voxel_runtime_block_handle destination;
    g_voxel_fail_reference_lock = FT_TRUE;
    const int32_t result = destination.initialize(source);
    const ft_bool consumed = !g_voxel_fail_reference_lock;
    g_voxel_fail_reference_lock = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._block == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, destination.is_valid());
    FT_ASSERT_EQ(FT_TRUE, source.is_valid());
    FT_ASSERT_EQ(fixture.identifier, source.get_id());
    FT_ASSERT_STR_EQ(fixture.registration.name, source.get_name());
    FT_ASSERT(source.get_metadata() != ft_nullptr);
    FT_ASSERT_EQ(17U, source.get_metadata()->hardness);
    FT_ASSERT_STR_EQ("voxel_probe/face.bin", source.get_asset_path(VOXEL_BLOCK_ASSET_FACE_TOP));
    ft_size_t size = 0U;
    const uint8_t *bytes = source.get_asset_data(VOXEL_BLOCK_ASSET_FACE_TOP, &size);
    FT_ASSERT(bytes != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "A\0\xff" "B", 4U));
    FT_ASSERT_EQ(1U, source._block->handle_references.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(2U, source._block->handle_references.load());
    FT_ASSERT(destination._block == source._block);
    FT_ASSERT_EQ(fixture.identifier, destination.get_id());
    return (1);
}

#endif
