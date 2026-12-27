#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_state.hpp"
#include "../../Modules/Game/game_server.hpp"
#include "../../Modules/Game/game_hooks.hpp"
#include "../../Modules/Game/game_character.hpp"
#include "../../Modules/Game/game_skill.hpp"

// GAME-CORE-S01
FT_TEST(test_game_core_server_set_message_callback_fresh)
{
    game_server owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_message_callback(ft_nullptr, ft_nullptr);
        return ;
    }));
    return (1);
}

// GAME-CORE-S02
FT_TEST(test_game_core_server_set_message_callback_destroyed)
{
    game_server owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_message_callback(ft_nullptr, ft_nullptr);
        return ;
    }));
    return (1);
}

// GAME-CORE-S03
FT_TEST(test_game_core_server_set_parsed_message_callback_fresh)
{
    game_server owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_parsed_message_callback(ft_nullptr, ft_nullptr);
        return ;
    }));
    return (1);
}

// GAME-CORE-S04
FT_TEST(test_game_core_server_set_parsed_message_callback_destroyed)
{
    game_server owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_parsed_message_callback(ft_nullptr, ft_nullptr);
        return ;
    }));
    return (1);
}

// GAME-CORE-S05
FT_TEST(test_game_core_server_send_to_client_fresh)
{
    game_server owner;
    ft_string message;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("hello"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.send_to_client(19, message);
        return ;
    }));
    return (1);
}

// GAME-CORE-S06
FT_TEST(test_game_core_server_send_to_client_destroyed)
{
    game_server owner;
    ft_string message;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("hello"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.send_to_client(19, message);
        return ;
    }));
    return (1);
}

// GAME-CORE-S07
FT_TEST(test_game_core_server_retired_into_fresh)
{
    game_server source;
    game_server destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination._clients.size());
    return (1);
}

// GAME-CORE-S08
FT_TEST(test_game_core_server_retired_into_destroyed)
{
    game_server source;
    game_server destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination._clients.size());
    return (1);
}

// GAME-CORE-S09
FT_TEST(test_game_core_server_retired_into_active)
{
    game_server source;
    game_server destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination._clients.size());
    return (1);
}

// GAME-CORE-T01
FT_TEST(test_game_core_state_retired_into_fresh)
{
    game_state source;
    game_state destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(1U, destination.get_worlds().size());
    return (1);
}

// GAME-CORE-T02
FT_TEST(test_game_core_state_retired_into_destroyed)
{
    game_state source;
    game_state destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(1U, destination.get_worlds().size());
    return (1);
}

// GAME-CORE-T03
FT_TEST(test_game_core_state_retired_into_active)
{
    game_state source;
    game_state destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(1U, destination.get_worlds().size());
    return (1);
}

// GAME-CORE-S10
FT_TEST(test_game_core_server_transfers_client_and_world)
{
    game_server source;
    game_server destination;
    ft_sharedptr<game_world> world;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize(new game_world()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(world, "local-match"));
    source._clients.insert(91, 177);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._clients.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(world.get(), destination._world.get());
    FT_ASSERT_STR_EQ("local-match", destination._auth_token.c_str());
    FT_ASSERT_EQ(1U, destination._clients.size());
    FT_ASSERT(destination._clients.find(91) != ft_nullptr);
    FT_ASSERT_EQ(177, destination._clients.find(91)->value);
    return (1);
}

// GAME-CORE-T04
FT_TEST(test_game_core_state_transfers_collections_and_hooks)
{
    game_state source;
    game_state destination;
    ft_sharedptr<game_character> character;
    ft_sharedptr<game_hooks> hooks;
    ft_string key;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1U, source.get_worlds().size());
    const game_world *world = source.get_worlds()[0].get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize(new game_character()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_character(character));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize(new game_hooks()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks->initialize());
    hooks->set_on_character_damaged([](game_character &, int32_t, uint8_t)
    {
        return ;
    });
    source.set_hooks(hooks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("turn"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("seven"));
    source.set_variable(key, value);
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(1U, destination.get_worlds().size());
    FT_ASSERT_EQ(world, destination.get_worlds()[0].get());
    FT_ASSERT_EQ(1U, destination.get_characters().size());
    FT_ASSERT_EQ(character.get(), destination.get_characters()[0].get());
    FT_ASSERT_EQ(hooks.get(), destination._hooks.get());
    FT_ASSERT(destination._hooks->get_on_character_damaged());
    FT_ASSERT(destination.get_variable(key) != ft_nullptr);
    FT_ASSERT_STR_EQ("seven", destination.get_variable(key)->c_str());
    destination.reset_hooks();
    FT_ASSERT_EQ(hooks.get(), destination._hooks.get());
    FT_ASSERT(!hooks->get_on_character_damaged());
    return (1);
}

// GAME-CORE-C01
FT_TEST(test_game_core_character_transfers_skill_and_stats)
{
    game_character source;
    game_character destination;
    game_skill skill;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_hit_points(79);
    source.set_might(14);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, skill.initialize());
    skill.set_id(19);
    skill.set_level(4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_skill(skill));
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(79, destination.get_hit_points());
    FT_ASSERT_EQ(14, destination.get_might());
    FT_ASSERT_EQ(1U, destination.get_skills().size());
    FT_ASSERT(destination.get_skills().find(19) != ft_nullptr);
    FT_ASSERT_EQ(4, destination.get_skills().find(19)->value.get_level());
    return (1);
}

// GAME-CORE-C02
FT_TEST(test_game_core_character_skill_fresh)
{
    game_character owner;
    game_skill seed;
    game_skill argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    seed.set_id(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_skill(seed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_skill(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_skills().size());
    FT_ASSERT(owner.get_skills().find(24) != ft_nullptr);
    return (1);
}

// GAME-CORE-C03
FT_TEST(test_game_core_character_skill_destroyed)
{
    game_character owner;
    game_skill seed;
    game_skill argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    seed.set_id(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_skill(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_skill(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_skills().size());
    FT_ASSERT(owner.get_skills().find(24) != ft_nullptr);
    return (1);
}
