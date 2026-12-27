#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_scripting_bridge.hpp"
#include "../../Modules/Game/game_world.hpp"

// VXS-A-07
FT_TEST(test_voxel_script_execute_uninitialized_script_aborts)
{
    ft_sharedptr<game_world> world;
    game_script_bridge bridge;
    game_voxel_chunk chunk;
    voxel_generation_config config;
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT(world.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    return (1);
}

// VXS-A-08
FT_TEST(test_voxel_script_execute_destroyed_script_aborts)
{
    ft_sharedptr<game_world> world;
    game_script_bridge bridge;
    game_voxel_chunk chunk;
    voxel_generation_config config;
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT(world.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(68)"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    return (1);
}

#endif
