#include "test_card_game_engine_guard_fixture.hpp"

static int32_t start_guard_match(card_game_engine &engine)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_player_mana(0U, 4U));
    return (1);
}

static int32_t prepare_guard_action(card_game_engine &source,
    card_game_action &action, card_game_command_record &record)
{
    card_game_action_result result{};

    FT_ASSERT_EQ(1, start_guard_match(source));
    action.schema_version = FT_CARD_GAME_ACTION_SCHEMA_VERSION;
    action.session_id = 7U;
    action.request_id = 8U;
    action.command.command_sequence = 1U;
    action.command.type = CARD_GAME_INTENT_END_TURN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.submit_action(action, &result, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_command_record(0U, &record));
    return (1);
}

static int32_t check_get_snapshot(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_snapshot snapshot{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, start_guard_match(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(2U, snapshot.player_count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_snapshot_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_snapshot(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_snapshot_destroyed)
{
    FT_ASSERT_EQ(1, check_get_snapshot(FT_TRUE));
    return (1);
}

static int32_t check_serialize_snapshot(ft_bool destroyed)
{
    card_game_engine engine;
    std::vector<uint8_t> bytes{77U};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.serialize_snapshot(bytes);
        return ;
    }));
    FT_ASSERT_EQ(1U, bytes.size());
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_serialize_snapshot_uninitialised)
{
    FT_ASSERT_EQ(1, check_serialize_snapshot(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_serialize_snapshot_destroyed)
{
    FT_ASSERT_EQ(1, check_serialize_snapshot(FT_TRUE));
    return (1);
}

static int32_t check_restore_snapshot(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    std::vector<uint8_t> bytes{77U};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, start_guard_match(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_snapshot(bytes));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.restore_snapshot(bytes.data(), bytes.size());
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_restore_snapshot_uninitialised)
{
    FT_ASSERT_EQ(1, check_restore_snapshot(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_restore_snapshot_destroyed)
{
    FT_ASSERT_EQ(1, check_restore_snapshot(FT_TRUE));
    return (1);
}

static int32_t check_get_rules_hash(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t hash = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_rules_hash(&hash);
        return ;
    }));
    FT_ASSERT_EQ(55U, hash);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_rules_hash_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_rules_hash(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_rules_hash_destroyed)
{
    FT_ASSERT_EQ(1, check_get_rules_hash(FT_TRUE));
    return (1);
}

static int32_t check_get_script_environment_hash(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t hash = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_script_environment_hash(&hash);
        return ;
    }));
    FT_ASSERT_EQ(55U, hash);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_script_environment_hash_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_script_environment_hash(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_script_environment_hash_destroyed)
{
    FT_ASSERT_EQ(1, check_get_script_environment_hash(FT_TRUE));
    return (1);
}

static int32_t check_get_state_hash(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t hash = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_state_hash(&hash);
        return ;
    }));
    FT_ASSERT_EQ(55U, hash);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_state_hash_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_state_hash(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_state_hash_destroyed)
{
    FT_ASSERT_EQ(1, check_get_state_hash(FT_TRUE));
    return (1);
}

static int32_t check_apply_snapshot(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_snapshot snapshot{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, start_guard_match(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(2U, snapshot.player_count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_apply_snapshot_uninitialised)
{
    FT_ASSERT_EQ(1, check_apply_snapshot(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_apply_snapshot_destroyed)
{
    FT_ASSERT_EQ(1, check_apply_snapshot(FT_TRUE));
    return (1);
}

static int32_t check_create_delta(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_snapshot snapshot{};
    card_game_delta delta{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, start_guard_match(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.end_turn());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_delta(snapshot, &delta));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.create_delta(snapshot, &delta);
        return ;
    }));
    FT_ASSERT_EQ(2U, snapshot.player_count);
    FT_ASSERT_EQ(2U, delta.player_count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_create_delta_uninitialised)
{
    FT_ASSERT_EQ(1, check_create_delta(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_create_delta_destroyed)
{
    FT_ASSERT_EQ(1, check_create_delta(FT_TRUE));
    return (1);
}

static int32_t check_apply_delta(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_snapshot snapshot{};
    card_game_delta delta{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, start_guard_match(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.end_turn());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_delta(snapshot, &delta));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.apply_delta(delta);
        return ;
    }));
    FT_ASSERT_EQ(2U, snapshot.player_count);
    FT_ASSERT_EQ(2U, delta.player_count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_apply_delta_uninitialised)
{
    FT_ASSERT_EQ(1, check_apply_delta(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_apply_delta_destroyed)
{
    FT_ASSERT_EQ(1, check_apply_delta(FT_TRUE));
    return (1);
}

static int32_t check_submit_command(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.submit_command(record.command, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_command_uninitialised)
{
    FT_ASSERT_EQ(1, check_submit_command(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_command_destroyed)
{
    FT_ASSERT_EQ(1, check_submit_command(FT_TRUE));
    return (1);
}

static int32_t check_submit_action(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};
    card_game_action_result result{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    result.request_id = 55U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.submit_action(action, &result, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(55U, result.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_action_uninitialised)
{
    FT_ASSERT_EQ(1, check_submit_action(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_action_destroyed)
{
    FT_ASSERT_EQ(1, check_submit_action(FT_TRUE));
    return (1);
}

static int32_t check_submit_host_action(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};
    card_game_action_result result{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    result.request_id = 55U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.submit_host_action(action, &result, ft_nullptr, 0U);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(55U, result.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_host_action_uninitialised)
{
    FT_ASSERT_EQ(1, check_submit_host_action(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_submit_host_action_destroyed)
{
    FT_ASSERT_EQ(1, check_submit_host_action(FT_TRUE));
    return (1);
}

static int32_t check_get_command_record_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t count = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_command_record_count(&count);
        return ;
    }));
    FT_ASSERT_EQ(55U, count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_command_record_count_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_command_record_count(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_command_record_count_destroyed)
{
    FT_ASSERT_EQ(1, check_get_command_record_count(FT_TRUE));
    return (1);
}

static int32_t check_get_command_record(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_command_record(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_command_record_uninitialised)
{
    FT_ASSERT_EQ(1, check_get_command_record(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_get_command_record_destroyed)
{
    FT_ASSERT_EQ(1, check_get_command_record(FT_TRUE));
    return (1);
}

static int32_t check_serialize_command_records(ft_bool destroyed)
{
    card_game_engine engine;
    uint8_t output[256] = {77U};
    uint32_t size = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.serialize_command_records(output, sizeof(output), &size);
        return ;
    }));
    FT_ASSERT_EQ(55U, size);
    FT_ASSERT_EQ(77U, output[0]);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_serialize_command_records_uninitialised)
{
    FT_ASSERT_EQ(1, check_serialize_command_records(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_serialize_command_records_destroyed)
{
    FT_ASSERT_EQ(1, check_serialize_command_records(FT_TRUE));
    return (1);
}

static int32_t check_deserialize_command_records(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};
    uint8_t output[256] = {77U};
    uint32_t size = 55U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_command_records(
        output, sizeof(output), &size));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deserialize_command_records(output, size);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_deserialize_command_records_uninitialised)
{
    FT_ASSERT_EQ(1, check_deserialize_command_records(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_deserialize_command_records_destroyed)
{
    FT_ASSERT_EQ(1, check_deserialize_command_records(FT_TRUE));
    return (1);
}

static int32_t check_replay_command_records(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    card_game_action action{};
    card_game_command_record record{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, prepare_guard_action(source, action, record));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.replay_command_records(&record, 1U, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(8U, record.request_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_replay_command_records_uninitialised)
{
    FT_ASSERT_EQ(1, check_replay_command_records(FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_replay_command_records_destroyed)
{
    FT_ASSERT_EQ(1, check_replay_command_records(FT_TRUE));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_duplicate_initialize)
{
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, start_guard_match(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.initialize({4U, 5U, 25U, 3U, 10U, 12U});
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.end_turn());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_repeat_destroy)
{
    card_game_engine engine;
    card_game_engine probe;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.move(engine));
    FT_ASSERT_EQ(FT_FALSE, probe.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_move_uninitialised_to_live)
{
    card_game_engine source;
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, start_guard_match(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.end_turn());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_move_destroyed_to_uninitialised)
{
    card_game_engine source;
    card_game_engine destination;
    card_game_engine probe;

    FT_ASSERT_EQ(1, prepare_inactive_engine(source, FT_TRUE));
    FT_ASSERT_EQ(1, prepare_inactive_engine(destination, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.move(destination));
    FT_ASSERT_EQ(FT_FALSE, probe.is_initialised());
    FT_ASSERT_EQ(1, start_guard_match(destination));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_move_destroyed_to_destroyed)
{
    card_game_engine source;
    card_game_engine destination;
    card_game_engine probe;

    FT_ASSERT_EQ(1, prepare_inactive_engine(source, FT_TRUE));
    FT_ASSERT_EQ(1, prepare_inactive_engine(destination, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.move(destination));
    FT_ASSERT_EQ(FT_FALSE, probe.is_initialised());
    FT_ASSERT_EQ(1, start_guard_match(destination));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_move_destroyed_to_live)
{
    card_game_engine source;
    card_game_engine destination;
    card_game_engine probe;

    FT_ASSERT_EQ(1, prepare_inactive_engine(source, FT_TRUE));
    FT_ASSERT_EQ(1, start_guard_match(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.move(destination));
    FT_ASSERT_EQ(FT_FALSE, probe.is_initialised());
    FT_ASSERT_EQ(1, start_guard_match(destination));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_move_live_to_destroyed)
{
    card_game_engine engine;
    card_game_engine destination;
    card_game_engine probe;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, start_guard_match(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(1, prepare_inactive_engine(destination, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(engine));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.move(engine));
    FT_ASSERT_EQ(FT_FALSE, probe.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.end_turn());
    return (1);
}

FT_TEST(test_card_game_engine_transfer_default_destroy)
{
    card_game_engine engine;
    card_game_engine destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    // Moving a fresh source aborts, whereas a destroyed source propagates D.
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(engine);
        return ;
    }));
    FT_ASSERT_EQ(1, start_guard_match(engine));
    return (1);
}

FT_TEST(test_card_game_engine_transfer_live_self_move)
{
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    card_game_deck_card drawn{};

    FT_ASSERT_EQ(1, start_guard_match(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
        {91U, CARD_GAME_CREATURE, 1U, 2, 3, CARD_GAME_NO_EFFECT}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top_instance(0U, 8U, 91U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(0U, &drawn));
    FT_ASSERT_EQ(8U, drawn.instance_id);
    FT_ASSERT_EQ(91U, drawn.card_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}
