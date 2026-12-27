#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_scripting_bridge.hpp"

// GBED-45
FT_TEST(test_game_behavior_contract_execute_script_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute(script, state);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-46
FT_TEST(test_game_behavior_contract_execute_script_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(script));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute(script, state);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-47
FT_TEST(test_game_behavior_contract_execute_state_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute(script, state);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-48
FT_TEST(test_game_behavior_contract_execute_state_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_destroy(state));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute(script, state);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-49
FT_TEST(test_game_behavior_contract_execute_with_user_data_script_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-50
FT_TEST(test_game_behavior_contract_execute_with_user_data_script_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(script));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-51
FT_TEST(test_game_behavior_contract_execute_with_user_data_state_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-52
FT_TEST(test_game_behavior_contract_execute_with_user_data_state_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_destroy(state));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-53
FT_TEST(test_game_behavior_contract_execute_custom_with_user_data_script_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_custom_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-54
FT_TEST(test_game_behavior_contract_execute_custom_with_user_data_script_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(script));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_custom_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-55
FT_TEST(test_game_behavior_contract_execute_custom_with_user_data_state_fresh)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_custom_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-56
FT_TEST(test_game_behavior_contract_execute_custom_with_user_data_state_destroyed)
{
    game_script_bridge owner;
    ft_string script;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize("return 1;"));
    FT_ASSERT_EQ(1, test_guard_destroy(state));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.execute_custom_with_user_data(script, &state, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-57
FT_TEST(test_game_behavior_contract_register_function_name_fresh)
{
    game_script_bridge owner;
    ft_string name;
    ft_function<int32_t(game_script_context &, const ft_vector<ft_string> &)> callback(
        [](game_script_context &, const ft_vector<ft_string> &) -> int32_t
        {
            return (FT_ERR_SUCCESS);
        });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_function(name, callback);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-58
FT_TEST(test_game_behavior_contract_register_function_name_destroyed)
{
    game_script_bridge owner;
    ft_string name;
    ft_function<int32_t(game_script_context &, const ft_vector<ft_string> &)> callback(
        [](game_script_context &, const ft_vector<ft_string> &) -> int32_t
        {
            return (FT_ERR_SUCCESS);
        });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(name));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_function(name, callback);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-59
FT_TEST(test_game_behavior_contract_remove_function_name_fresh)
{
    game_script_bridge owner;
    ft_string name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_function(name);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-60
FT_TEST(test_game_behavior_contract_remove_function_name_destroyed)
{
    game_script_bridge owner;
    ft_string name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(name));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_function(name);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_callback_count());
    return (1);
}

// GBED-61
FT_TEST(test_game_behavior_contract_initialize_state_fresh)
{
    game_script_context owner;
    game_state state;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(&state, world);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GBED-62
FT_TEST(test_game_behavior_contract_initialize_state_destroyed)
{
    game_script_context owner;
    game_state state;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(state));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(&state, world);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GBED-63
FT_TEST(test_game_behavior_contract_initialize_world_fresh)
{
    game_script_context owner;
    game_state state;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(&state, world);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GBED-64
FT_TEST(test_game_behavior_contract_initialize_world_destroyed)
{
    game_script_context owner;
    game_state state;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(world));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(&state, world);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GBED-65
FT_TEST(test_game_behavior_contract_set_state_state_fresh)
{
    game_script_context owner;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_state(&state);
        return ;
    }));
    FT_ASSERT(owner.get_state() == ft_nullptr);
    FT_ASSERT(owner.get_world().get() == ft_nullptr);
    return (1);
}

// GBED-66
FT_TEST(test_game_behavior_contract_set_state_state_destroyed)
{
    game_script_context owner;
    game_state state;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(state));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_state(&state);
        return ;
    }));
    FT_ASSERT(owner.get_state() == ft_nullptr);
    FT_ASSERT(owner.get_world().get() == ft_nullptr);
    return (1);
}

// GBED-67
FT_TEST(test_game_behavior_contract_set_world_world_fresh)
{
    game_script_context owner;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world(world);
        return ;
    }));
    FT_ASSERT(owner.get_state() == ft_nullptr);
    FT_ASSERT(owner.get_world().get() == ft_nullptr);
    return (1);
}

// GBED-68
FT_TEST(test_game_behavior_contract_set_world_world_destroyed)
{
    game_script_context owner;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(world));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world(world);
        return ;
    }));
    FT_ASSERT(owner.get_state() == ft_nullptr);
    FT_ASSERT(owner.get_world().get() == ft_nullptr);
    return (1);
}

// GBED-69
FT_TEST(test_game_behavior_contract_set_variable_key_fresh)
{
    game_script_context owner;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_variable(key, value);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-70
FT_TEST(test_game_behavior_contract_set_variable_key_destroyed)
{
    game_script_context owner;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));
    FT_ASSERT_EQ(1, test_guard_destroy(key));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_variable(key, value);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-71
FT_TEST(test_game_behavior_contract_set_variable_value_fresh)
{
    game_script_context owner;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_variable(key, value);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-72
FT_TEST(test_game_behavior_contract_set_variable_value_destroyed)
{
    game_script_context owner;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT_EQ(1, test_guard_destroy(value));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_variable(key, value);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-73
FT_TEST(test_game_behavior_contract_get_variable_key_fresh)
{
    game_script_context owner;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_variable(key);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-74
FT_TEST(test_game_behavior_contract_get_variable_key_destroyed)
{
    game_script_context owner;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(key));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_variable(key);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-75
FT_TEST(test_game_behavior_contract_remove_variable_key_fresh)
{
    game_script_context owner;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_variable(key);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GBED-76
FT_TEST(test_game_behavior_contract_remove_variable_key_destroyed)
{
    game_script_context owner;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(key));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_variable(key);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}
