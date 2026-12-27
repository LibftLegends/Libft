#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "test_voxel_block_registry_fixture.hpp"
#include <string>

FT_TEST(test_voxel_unregister_reregister_same_registration_reuses_slot)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    const uint32_t previous = fixture.identifier;
    fixture.identifier = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(previous, fixture.identifier);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

FT_TEST(test_voxel_unregister_builtin_is_not_found)
{
    voxel_registry_fixture fixture;
    const uint32_t builtin = 1U;
    const char *name = voxel_get_block_name(builtin);
    FT_ASSERT(name != ft_nullptr);
    const std::string original(name);
    const auto metadata = voxel_get_block_metadata(builtin);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_unregister_block(builtin));
    FT_ASSERT(voxel_get_block_name(builtin) != ft_nullptr);
    FT_ASSERT(original == voxel_get_block_name(builtin));
    FT_ASSERT_EQ(metadata.hardness, voxel_block_hardness(builtin));
    FT_ASSERT_EQ(metadata.solid, voxel_block_is_solid(builtin));
    return (1);
}

FT_TEST(test_voxel_unregister_first_id_above_runtime_capacity_is_not_found)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_unregister_block(
        VOXEL_BUILTIN_BLOCK_COUNT + VOXEL_RUNTIME_BLOCK_CAPACITY));
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

FT_TEST(test_voxel_unregister_released_slot_preserves_name_output)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(fixture.identifier));
    uint32_t output = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_unregister_block(fixture.identifier));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_find_block_id_by_name(fixture.registration.name, &output));
    FT_ASSERT_EQ(UINT32_MAX, output);
    return (1);
}

FT_TEST(test_voxel_register_block_null_id_output_does_not_publish)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_register_block(fixture.registration, ft_nullptr));
    FT_ASSERT(fixture.unpublished());
    return (1);
}

FT_TEST(test_voxel_register_block_empty_face_path_does_not_consume_slot)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    fixture.registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_SOUTH] = "";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fixture.publish());
    FT_ASSERT(fixture.unpublished());
    fixture.registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_SOUTH] = "voxel_probe/face.bin";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

FT_TEST(test_voxel_find_block_id_null_name_preserves_output)
{
    voxel_registry_fixture fixture;
    uint32_t output = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_find_block_id_by_name(ft_nullptr, &output));
    FT_ASSERT_EQ(UINT32_MAX, output);
    return (1);
}

FT_TEST(test_voxel_find_block_id_null_output_is_invalid_argument)
{
    voxel_registry_fixture fixture;
    const char *name = voxel_get_block_name(1U);
    FT_ASSERT(name != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_find_block_id_by_name(name, ft_nullptr));
    return (1);
}

FT_TEST(test_voxel_get_block_asset_data_unknown_id_zeros_size)
{
    voxel_registry_fixture fixture;
    ft_size_t size = 123U;
    FT_ASSERT(voxel_get_block_asset_data(VOXEL_BUILTIN_BLOCK_COUNT,
        VOXEL_BLOCK_ASSET_FACE_TOP, &size) == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    return (1);
}

FT_TEST(test_voxel_get_block_asset_data_null_size_output_returns_null)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.publish());
    FT_ASSERT(voxel_get_block_asset_data(fixture.identifier,
        VOXEL_BLOCK_ASSET_FACE_TOP, ft_nullptr) == ft_nullptr);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

#endif
