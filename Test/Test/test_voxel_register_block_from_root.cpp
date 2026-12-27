#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "test_voxel_block_registry_fixture.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

FT_TEST(test_voxel_register_block_from_root_null_root_preserves_id_output)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, voxel_register_block_from_root(
        fixture.registration, ft_nullptr, &fixture.identifier));
    FT_ASSERT(fixture.unpublished());
    return (1);
}

FT_TEST(test_voxel_register_block_from_root_empty_root_preserves_id_output)
{
    voxel_registry_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, voxel_register_block_from_root(
        fixture.registration, "", &fixture.identifier));
    FT_ASSERT(fixture.unpublished());
    return (1);
}

FT_TEST(test_voxel_register_block_from_root_missing_directory_rolls_back)
{
    voxel_registry_fixture fixture;
    uint32_t index = 0U;
    while (index < VOXEL_BLOCK_ASSET_FACE_COUNT)
    {
        fixture.registration.asset_paths[index] = "face.bin";
        index++;
    }
    FT_ASSERT(!std::filesystem::exists("voxel_probe"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT(fixture.prepare());
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT_EQ(VOXEL_BUILTIN_BLOCK_COUNT, fixture.identifier);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

FT_TEST(test_voxel_register_block_from_root_late_missing_face_rolls_back)
{
    voxel_registry_fixture fixture;
    uint32_t index = 0U;
    while (index < VOXEL_BLOCK_ASSET_FACE_COUNT)
    {
        fixture.registration.asset_paths[index] = "face.bin";
        index++;
    }
    FT_ASSERT(fixture.prepare());
    fixture.registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_WEST] = "west.bin";
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT(fixture.write_face("voxel_probe/west.bin", 7U));
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT_EQ(VOXEL_BUILTIN_BLOCK_COUNT, fixture.identifier);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_WEST, 7U));
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP));
    return (1);
}

FT_TEST(test_voxel_register_block_from_root_asset_buffer_failure_rolls_back)
{
    voxel_registry_fixture fixture;
    uint32_t index = 0U;
    while (index < VOXEL_BLOCK_ASSET_FACE_COUNT)
    {
        fixture.registration.asset_paths[index] = "face.bin";
        index++;
    }
    FT_ASSERT(fixture.write_face("voxel_probe/face.bin", 1025U));
    FT_ASSERT(fixture.unpublished());
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1024U);
    const int32_t result = voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1025U, failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_STR_EQ("allocation limit", failure.phase);
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT_EQ(VOXEL_BUILTIN_BLOCK_COUNT, fixture.identifier);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP, 1025U));
    return (1);
}

// VXR-R01
FT_TEST(test_voxel_register_block_from_root_read_failure_closes_stream)
{
    voxel_registry_fixture fixture;
    uint32_t index = 0U;
    while (index < VOXEL_BLOCK_ASSET_FACE_COUNT)
    {
        fixture.registration.asset_paths[index] = "face.bin";
        index++;
    }
    FT_ASSERT(fixture.write_face("voxel_probe/face.bin", 1025U));
    FT_ASSERT(fixture.unpublished());
    g_voxel_failed_asset_closed = FT_FALSE;
    g_voxel_fail_asset_read = FT_TRUE;
    const int32_t result = voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier);
    const ft_bool consumed = !g_voxel_fail_asset_read;
    const ft_bool closed = g_voxel_failed_asset_closed;
    g_voxel_fail_asset_read = FT_FALSE;
    g_voxel_failed_asset_closed = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT(closed);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT(fixture.unpublished());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block_from_root(
        fixture.registration, "voxel_probe", &fixture.identifier));
    FT_ASSERT_EQ(VOXEL_BUILTIN_BLOCK_COUNT, fixture.identifier);
    FT_ASSERT(fixture.matches(VOXEL_BLOCK_ASSET_FACE_TOP, 1025U));
    return (1);
}

#endif
