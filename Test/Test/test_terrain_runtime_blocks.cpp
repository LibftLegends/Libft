#include "../test_internal.hpp"
#include "../../Modules/Voxel/voxel_scripting_bridge.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_block_registry.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"
#include "../../Modules/Game/game_world.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

#ifdef GAME_USE_VOXEL_REGION_BACKEND

FT_TEST(test_voxel_runtime_block_registration_loads_assets)
{
    ft_sharedptr<game_world> world_pointer;
    game_script_bridge bridge;
    ft_string script;
    voxel_generation_config config;
    game_voxel_chunk chunk;
    int32_t find_error;
    uint32_t block_id;
    ft_size_t asset_size;
    const uint8_t *asset_data;
    const voxel_block_metadata *metadata;

    voxel_runtime_reset_for_tests();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_pointer.initialize(new game_world()));
    FT_ASSERT(world_pointer.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_pointer->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world_pointer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(
        "Scripting/terrain_register_block.script", script));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_execute(bridge, script,
        chunk, 0, 0, "test", config, "Scripting"));
    find_error = voxel_find_block_id_by_name("test:script_block",
        &block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, find_error);
    FT_ASSERT(block_id >= 19U);
    FT_ASSERT_EQ(FT_TRUE, voxel_block_is_known(block_id));
    metadata = &voxel_get_block_metadata(block_id);
    FT_ASSERT_EQ(FT_TRUE, metadata->solid);
    FT_ASSERT_EQ(7U, metadata->hardness);
    FT_ASSERT_EQ(FT_TRUE, metadata->breakable);
    FT_ASSERT_EQ(0, std::strcmp(voxel_get_block_name(block_id),
        "test:script_block"));
    FT_ASSERT_EQ(0, std::strcmp(voxel_get_block_asset_path(block_id,
        VOXEL_BLOCK_ASSET_FACE_TOP), "export_values.asset"));
    asset_data = voxel_get_block_asset_data(block_id,
        VOXEL_BLOCK_ASSET_FACE_TOP, &asset_size);
    FT_ASSERT(asset_data != ft_nullptr);
    FT_ASSERT(asset_size > 0U);
    FT_ASSERT_EQ(static_cast<uint8_t>('b'), asset_data[0]);
    voxel_runtime_reset_for_tests();
    return (1);
}

FT_TEST(test_voxel_runtime_ore_registration_metadata)
{
    ft_sharedptr<game_world> world_pointer;
    game_script_bridge bridge;
    ft_string script;
    voxel_generation_config config;
    game_voxel_chunk chunk;
    uint32_t block_id;
    const voxel_block_metadata *metadata;

    voxel_runtime_reset_for_tests();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_pointer.initialize(new game_world()));
    FT_ASSERT(world_pointer.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_pointer->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world_pointer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize());
    constexpr char ORE_SCRIPT[] = "voxel_register_block("
        "\"test:script_ore\", 1, 0, 0, 0, 0, 1, 9, 0, 1, 1,"
        "\"export_values.asset\", \"export_values.asset\", \"export_values.asset\","
        "\"export_values.asset\", \"export_values.asset\", \"export_values.asset\");";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.assign(ORE_SCRIPT, sizeof(ORE_SCRIPT) - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_execute(bridge, script,
        chunk, 0, 0, "test", config, "Scripting"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_find_block_id_by_name("test:script_ore", &block_id));
    metadata = &voxel_get_block_metadata(block_id);
    FT_ASSERT_EQ(FT_FALSE, metadata->can_host_ore);
    FT_ASSERT_EQ(FT_TRUE, metadata->is_ore);
    FT_ASSERT_EQ(FT_TRUE, metadata->breakable);
    FT_ASSERT_EQ(9U, metadata->hardness);
    voxel_runtime_reset_for_tests();
    return (1);
}

FT_TEST(test_voxel_runtime_block_registration_rejects_missing_asset)
{
    voxel_block_registration registration;
    uint32_t block_id;
    int32_t error_code;

    voxel_runtime_reset_for_tests();
    registration.name = "test:missing_asset_block";
    registration.metadata.solid = FT_TRUE;
    registration.metadata.transparent = FT_FALSE;
    registration.metadata.liquid = FT_FALSE;
    registration.metadata.replaceable = FT_FALSE;
    registration.metadata.can_host_ore = FT_TRUE;
    registration.metadata.is_ore = FT_FALSE;
    registration.metadata.light_emitting = FT_FALSE;
    registration.metadata.occludes_faces = FT_TRUE;
    registration.metadata.hardness = 1U;
    registration.metadata.breakable = FT_TRUE;
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_TOP] =
        "Scripting/does_not_exist.asset";
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_BOTTOM] =
        "Scripting/does_not_exist.asset";
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_NORTH] =
        "Scripting/does_not_exist.asset";
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_SOUTH] =
        "Scripting/does_not_exist.asset";
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_EAST] =
        "Scripting/does_not_exist.asset";
    registration.asset_paths[VOXEL_BLOCK_ASSET_FACE_WEST] =
        "Scripting/does_not_exist.asset";
    block_id = 0U;
    error_code = voxel_register_block(registration, &block_id);
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, error_code);
    FT_ASSERT_EQ(0U, block_id);
    voxel_runtime_reset_for_tests();
    return (1);
}

FT_TEST(test_voxel_runtime_block_handle_survives_unregister)
{
    voxel_block_registration registration;
    voxel_runtime_block_handle block_handle;
    uint32_t block_id;
    ft_size_t asset_size;
    const uint8_t *asset_data;
    uint32_t face_index;

    voxel_runtime_reset_for_tests();
    registration.name = "test:shared_handle_block";
    registration.metadata.solid = FT_TRUE;
    registration.metadata.transparent = FT_FALSE;
    registration.metadata.liquid = FT_FALSE;
    registration.metadata.replaceable = FT_FALSE;
    registration.metadata.can_host_ore = FT_TRUE;
    registration.metadata.is_ore = FT_FALSE;
    registration.metadata.light_emitting = FT_FALSE;
    registration.metadata.occludes_faces = FT_TRUE;
    registration.metadata.hardness = 1U;
    registration.metadata.breakable = FT_TRUE;
    face_index = 0U;
    while (face_index < VOXEL_BLOCK_ASSET_FACE_COUNT)
    {
        registration.asset_paths[face_index] =
            "Scripting/export_values.asset";
        face_index += 1U;
    }
    block_id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block(registration,
        &block_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_acquire_block(block_id,
        block_handle));
    FT_ASSERT_EQ(FT_TRUE, block_handle.is_valid());
    FT_ASSERT_EQ(block_id, block_handle.get_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_unregister_block(block_id));
    FT_ASSERT_EQ(FT_FALSE, voxel_block_is_known(block_id));
    uint32_t resolved_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_find_block_id_by_name(registration.name, &resolved_id));
    FT_ASSERT_EQ(UINT32_MAX, resolved_id);
    registration.name = "test:replacement_handle_block";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_register_block(registration, &resolved_id));
    FT_ASSERT_EQ(block_id, resolved_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_find_block_id_by_name(registration.name, &resolved_id));
    FT_ASSERT_EQ(block_id, resolved_id);
    FT_ASSERT_EQ(FT_TRUE, block_handle.is_valid());
    asset_data = block_handle.get_asset_data(
        VOXEL_BLOCK_ASSET_FACE_TOP, &asset_size);
    FT_ASSERT(asset_data != ft_nullptr);
    FT_ASSERT(asset_size > 0U);
    FT_ASSERT_EQ(static_cast<uint8_t>('b'), asset_data[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block_handle.destroy());
    FT_ASSERT_EQ(FT_FALSE, block_handle.is_valid());
    voxel_runtime_reset_for_tests();
    return (1);
}

#endif
