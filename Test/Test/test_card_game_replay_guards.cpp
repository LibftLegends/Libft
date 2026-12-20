#include "test_card_game_replay_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_replay_append_fresh)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(replay_event(1U));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_append_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(replay_event(1U));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_append_command_record_fresh)
{
    card_game_replay owner;

    card_game_command_record record{};
    record.rules_hash = 44U;
    record.command.command_sequence = 1U;
    record.command.type = CARD_GAME_INTENT_END_TURN;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_command_record(record);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_append_command_record_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_command_record record{};
    record.rules_hash = 44U;
    record.command.command_sequence = 1U;
    record.command.type = CARD_GAME_INTENT_END_TURN;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_command_record(record);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_set_result_fresh)
{
    card_game_replay owner;

    const card_game_replay_result result{1U, 1U, 99U, 10U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_result(result);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_set_result_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const card_game_replay_result result{1U, 1U, 99U, 10U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_result(result);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_result_fresh)
{
    card_game_replay owner;

    card_game_replay_result result{};
    result.outcome = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_result(&result);
        return ;
    }));
    FT_ASSERT_EQ(77U, result.outcome);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_result_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay_result result{};
    result.outcome = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_result(&result);
        return ;
    }));
    FT_ASSERT_EQ(77U, result.outcome);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_header_fresh)
{
    card_game_replay owner;

    card_game_replay_header header{};
    header.rules_hash = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_header(&header);
        return ;
    }));
    FT_ASSERT_EQ(77U, header.rules_hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_header_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay_header header{};
    header.rules_hash = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_header(&header);
        return ;
    }));
    FT_ASSERT_EQ(77U, header.rules_hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_event_fresh)
{
    card_game_replay owner;

    card_game_replay_event event{};
    event.sequence = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_event(0U, &event);
        return ;
    }));
    FT_ASSERT_EQ(77U, event.sequence);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_get_event_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay_event event{};
    event.sequence = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_event(0U, &event);
        return ;
    }));
    FT_ASSERT_EQ(77U, event.sequence);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_project_player_view_fresh)
{
    card_game_replay owner;

    card_game_replay output;
    FT_ASSERT_EQ(1, populate_replay(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.project_player_view(1U, output);
        return ;
    }));
    FT_ASSERT_EQ(1, check_replay(output));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_project_player_view_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay output;
    FT_ASSERT_EQ(1, populate_replay(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.project_player_view(1U, output);
        return ;
    }));
    FT_ASSERT_EQ(1, check_replay(output));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_serialize_fresh)
{
    card_game_replay owner;

    uint8_t wire[512]{72U};
    uint32_t size = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize(wire, sizeof(wire), &size);
        return ;
    }));
    FT_ASSERT_EQ(72U, wire[0]);
    FT_ASSERT_EQ(77U, size);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_serialize_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t wire[512]{72U};
    uint32_t size = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize(wire, sizeof(wire), &size);
        return ;
    }));
    FT_ASSERT_EQ(72U, wire[0]);
    FT_ASSERT_EQ(77U, size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_serialized_size_fresh)
{
    card_game_replay owner;

    uint32_t size = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialized_size(&size);
        return ;
    }));
    FT_ASSERT_EQ(77U, size);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_serialized_size_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t size = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialized_size(&size);
        return ;
    }));
    FT_ASSERT_EQ(77U, size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_save_file_fresh)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_file("tmp/replay_guard_probe.bin");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_save_file_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_file("tmp/replay_guard_probe.bin");
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_replay_into_fresh)
{
    card_game_replay owner;

    card_game_engine engine;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replay_into(engine);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_replay_into_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_engine engine;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replay_into(engine);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_event_count_fresh)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.event_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_event_count_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.event_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_replay_duplicate_initialize)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    const auto *storage = owner._events;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(replay_header());
        return ;
    }));
    FT_ASSERT(storage == owner._events);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_destroy_fresh)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_replay_destroy_twice)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(0U, owner._event_count);
    return (1);
}

FT_TEST(test_card_game_replay_replay_into_engine_fresh)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_engine engine;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replay_into(engine);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.event_count());
    return (1);
}

FT_TEST(test_card_game_replay_replay_into_engine_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_engine engine;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replay_into(engine);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.event_count());
    return (1);
}

#endif
