#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_state.hpp"
#include "../../Modules/Game/game_server.hpp"
#include "../../Modules/Game/game_hooks.hpp"
#include "../../Modules/Game/game_equipment.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"

// GAME-RARG-01
FT_TEST(test_game_runtime_input_set_variable_key_fresh)
{
    game_state owner;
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

// GAME-RARG-02
FT_TEST(test_game_runtime_input_set_variable_key_destroyed)
{
    game_state owner;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(key));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_variable(key, value);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._variables.size());
    return (1);
}

// GAME-RARG-03
FT_TEST(test_game_runtime_input_set_variable_value_fresh)
{
    game_state owner;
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

// GAME-RARG-04
FT_TEST(test_game_runtime_input_set_variable_value_destroyed)
{
    game_state owner;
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

// GAME-RARG-05
FT_TEST(test_game_runtime_input_get_variable_key_fresh)
{
    game_state owner;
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

// GAME-RARG-06
FT_TEST(test_game_runtime_input_get_variable_key_destroyed)
{
    game_state owner;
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

// GAME-RARG-07
FT_TEST(test_game_runtime_input_remove_variable_key_fresh)
{
    game_state owner;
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

// GAME-RARG-08
FT_TEST(test_game_runtime_input_remove_variable_key_destroyed)
{
    game_state owner;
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

// GAME-RARG-09
FT_TEST(test_game_runtime_input_add_character_shared_handle_fresh)
{
    game_state owner;
    ft_sharedptr<game_character> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_character(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_characters().size());
    return (1);
}

// GAME-RARG-10
FT_TEST(test_game_runtime_input_add_character_shared_handle_destroyed)
{
    game_state owner;
    ft_sharedptr<game_character> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_character(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_characters().size());
    return (1);
}

// GAME-RARG-11
FT_TEST(test_game_runtime_input_add_character_owned_character_fresh)
{
    game_state owner;
    ft_sharedptr<game_character> argument(new game_character());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_character(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_characters().size());
    return (1);
}

// GAME-RARG-12
FT_TEST(test_game_runtime_input_add_character_owned_character_destroyed)
{
    game_state owner;
    ft_sharedptr<game_character> argument(new game_character());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_character(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_characters().size());
    return (1);
}

// GAME-RARG-13
FT_TEST(test_game_runtime_input_set_hooks_shared_handle_fresh)
{
    game_state owner;
    ft_sharedptr<game_hooks> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_hooks(argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-14
FT_TEST(test_game_runtime_input_set_hooks_shared_handle_destroyed)
{
    game_state owner;
    ft_sharedptr<game_hooks> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_hooks(argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-15
FT_TEST(test_game_runtime_input_set_hooks_owned_hooks_registry_fresh)
{
    game_state owner;
    ft_sharedptr<game_hooks> argument(new game_hooks());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_hooks(argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-16
FT_TEST(test_game_runtime_input_set_hooks_owned_hooks_registry_destroyed)
{
    game_state owner;
    ft_sharedptr<game_hooks> argument(new game_hooks());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_hooks(argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-17
FT_TEST(test_game_runtime_input_dispatch_item_crafted_character_fresh)
{
    game_state owner;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_item_crafted(character, item);
        return ;
    }));
    return (1);
}

// GAME-RARG-18
FT_TEST(test_game_runtime_input_dispatch_item_crafted_character_destroyed)
{
    game_state owner;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(character));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_item_crafted(character, item);
        return ;
    }));
    return (1);
}

// GAME-RARG-19
FT_TEST(test_game_runtime_input_dispatch_item_crafted_item_fresh)
{
    game_state owner;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_item_crafted(character, item);
        return ;
    }));
    return (1);
}

// GAME-RARG-20
FT_TEST(test_game_runtime_input_dispatch_item_crafted_item_destroyed)
{
    game_state owner;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(item));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_item_crafted(character, item);
        return ;
    }));
    return (1);
}

// GAME-RARG-21
FT_TEST(test_game_runtime_input_dispatch_character_damaged_character_fresh)
{
    game_state owner;
    game_character character;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_character_damaged(character, 7, 1U);
        return ;
    }));
    return (1);
}

// GAME-RARG-22
FT_TEST(test_game_runtime_input_dispatch_character_damaged_character_destroyed)
{
    game_state owner;
    game_character character;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(character));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_character_damaged(character, 7, 1U);
        return ;
    }));
    return (1);
}

// GAME-RARG-23
FT_TEST(test_game_runtime_input_dispatch_event_triggered_world_fresh)
{
    game_state owner;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_event_triggered(world, event);
        return ;
    }));
    return (1);
}

// GAME-RARG-24
FT_TEST(test_game_runtime_input_dispatch_event_triggered_world_destroyed)
{
    game_state owner;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_event_triggered(world, event);
        return ;
    }));
    return (1);
}

// GAME-RARG-25
FT_TEST(test_game_runtime_input_dispatch_event_triggered_event_fresh)
{
    game_state owner;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_event_triggered(world, event);
        return ;
    }));
    return (1);
}

// GAME-RARG-26
FT_TEST(test_game_runtime_input_dispatch_event_triggered_event_destroyed)
{
    game_state owner;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(event));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dispatch_event_triggered(world, event);
        return ;
    }));
    return (1);
}

// GAME-RARG-27
FT_TEST(test_game_runtime_input_schedule_event_shared_handle_fresh)
{
    game_world owner;
    ft_sharedptr<game_event> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-28
FT_TEST(test_game_runtime_input_schedule_event_shared_handle_destroyed)
{
    game_world owner;
    ft_sharedptr<game_event> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-29
FT_TEST(test_game_runtime_input_schedule_event_owned_event_fresh)
{
    game_world owner;
    ft_sharedptr<game_event> argument(new game_event());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-30
FT_TEST(test_game_runtime_input_schedule_event_owned_event_destroyed)
{
    game_world owner;
    ft_sharedptr<game_event> argument(new game_event());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-31
FT_TEST(test_game_runtime_input_update_events_self_handle_fresh)
{
    game_world owner;
    ft_sharedptr<game_world> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-32
FT_TEST(test_game_runtime_input_update_events_self_handle_destroyed)
{
    game_world owner;
    ft_sharedptr<game_world> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-33
FT_TEST(test_game_runtime_input_update_events_self_pointee_fresh)
{
    game_world owner;
    ft_sharedptr<game_world> argument(new game_world());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-34
FT_TEST(test_game_runtime_input_update_events_self_pointee_destroyed)
{
    game_world owner;
    ft_sharedptr<game_world> argument(new game_world());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-35
FT_TEST(test_game_runtime_input_update_events_non_null_log_buffer_fresh)
{
    game_world owner;
    ft_sharedptr<game_world> argument(new game_world());
    ft_string buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1, ft_nullptr, &buffer);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-36
FT_TEST(test_game_runtime_input_update_events_non_null_log_buffer_destroyed)
{
    game_world owner;
    ft_sharedptr<game_world> argument(new game_world());
    ft_string buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(argument, 1, ft_nullptr, &buffer);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-37
FT_TEST(test_game_runtime_input_plan_route_grid_fresh)
{
    game_world owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.plan_route(grid, 0U, 0U, 0U, 0U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(0U, path.size());
    return (1);
}

// GAME-RARG-38
FT_TEST(test_game_runtime_input_plan_route_grid_destroyed)
{
    game_world owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(grid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.plan_route(grid, 0U, 0U, 0U, 0U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(0U, path.size());
    return (1);
}

// GAME-RARG-39
FT_TEST(test_game_runtime_input_initialize_world_handle_fresh)
{
    game_server owner;
    ft_sharedptr<game_world> argument;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(argument, "session");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GAME-RARG-40
FT_TEST(test_game_runtime_input_initialize_world_handle_destroyed)
{
    game_server owner;
    ft_sharedptr<game_world> argument;

    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(argument, "session");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GAME-RARG-41
FT_TEST(test_game_runtime_input_initialize_world_pointee_fresh)
{
    game_server owner;
    ft_sharedptr<game_world> argument(new game_world());

    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(argument, "session");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GAME-RARG-42
FT_TEST(test_game_runtime_input_initialize_world_pointee_destroyed)
{
    game_server owner;
    ft_sharedptr<game_world> argument(new game_world());

    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(argument, "session");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GAME-RARG-43
FT_TEST(test_game_runtime_input_send_to_client_message_fresh)
{
    game_server owner;
    ft_string message;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.send_to_client(1, message);
        return ;
    }));
    return (1);
}

// GAME-RARG-44
FT_TEST(test_game_runtime_input_send_to_client_message_destroyed)
{
    game_server owner;
    ft_string message;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(message));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.send_to_client(1, message);
        return ;
    }));
    return (1);
}

// GAME-RARG-45
FT_TEST(test_game_runtime_input_equip_item_item_handle_fresh)
{
    game_character owner;
    ft_sharedptr<game_item> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip_item(EQUIP_HEAD, argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-46
FT_TEST(test_game_runtime_input_equip_item_item_handle_destroyed)
{
    game_character owner;
    ft_sharedptr<game_item> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip_item(EQUIP_HEAD, argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-47
FT_TEST(test_game_runtime_input_equip_item_owned_item_fresh)
{
    game_character owner;
    ft_sharedptr<game_item> argument(new game_item());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip_item(EQUIP_HEAD, argument);
        return ;
    }));
    return (1);
}

// GAME-RARG-48
FT_TEST(test_game_runtime_input_equip_item_owned_item_destroyed)
{
    game_character owner;
    ft_sharedptr<game_item> argument(new game_item());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip_item(EQUIP_HEAD, argument);
        return ;
    }));
    return (1);
}
