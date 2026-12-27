#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"
#include "../../Modules/Voxel/voxel_scripting_bridge.hpp"
#include "../../Modules/Game/game_world.hpp"

// VGRA-29
FT_TEST(test_voxel_script_register_api_fresh_bridge)
{
    game_script_bridge bridge;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_register_api(bridge);
        return ;
    }));
    return (1);
}

// VGRA-30
FT_TEST(test_voxel_script_register_api_destroyed_bridge)
{
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_register_api(bridge);
        return ;
    }));
    return (1);
}

// VGRA-31
FT_TEST(test_voxel_script_execute_fresh_bridge)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    game_script_bridge bridge;
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-32
FT_TEST(test_voxel_script_execute_destroyed_bridge)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-33
FT_TEST(test_voxel_script_execute_fresh_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    return (1);
}

// VGRA-34
FT_TEST(test_voxel_script_execute_destroyed_chunk)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    return (1);
}

// VGRA-35
FT_TEST(test_voxel_script_execute_fresh_config)
{
    voxel_generation_config config;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

// VGRA-36
FT_TEST(test_voxel_script_execute_destroyed_config)
{
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    game_script_bridge bridge;
    ft_sharedptr<game_world> world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_script_register_api(bridge));
    ft_string script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("voxel_set_sea_level(71)"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_script_execute(bridge, script, chunk, 0, 0, "test", config, "Scripting");
        return ;
    }));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    return (1);
}

#endif
