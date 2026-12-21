#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

enum action_retry_change
{
    RETRY_UNCHANGED,
    RETRY_SEQUENCE,
    RETRY_EXPECTED_STATE,
    RETRY_PLAYER,
    RETRY_TYPE,
    RETRY_CARD,
    RETRY_TARGET,
    RETRY_SOURCE,
    RETRY_CALLER_TIME,
    RETRY_SESSION
};

static int32_t check_action_retry(uint32_t schema, action_retry_change change,
    int32_t expected)
{
    card_game_engine engine;
    card_game_action first{};
    card_game_action next{};
    card_game_action retry{};
    card_game_action_result original{};
    card_game_action_result latest{};
    card_game_action_result result{11U, 12U, 13U, 14U, FT_FALSE};
    uint8_t before[340]{};
    uint8_t after[340]{};
    uint32_t size = 0U;
    uint64_t current_hash = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    first.schema_version = schema;
    if (schema == 3U)
        first.session_id = 0x100000005ULL;
    first.request_id = 0x200000007ULL;
    first.command.command_sequence = 1U;
    first.command.type = CARD_GAME_INTENT_END_TURN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.submit_action(first, &original, ft_nullptr));
    FT_ASSERT_EQ(FT_FALSE, original.replayed);

    // Advance the live state so that replaying the latest result would be wrong.
    next = first;
    next.request_id += 0x100000000ULL;
    next.command.command_sequence = 2U;
    next.command.player_id = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.submit_action(next, &latest, ft_nullptr));
    FT_ASSERT_EQ(FT_FALSE, latest.replayed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&current_hash));
    FT_ASSERT_EQ(latest.state_hash, current_hash);
    FT_ASSERT(original.state_hash != latest.state_hash);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        before, sizeof(before), &size));
    FT_ASSERT_EQ(340U, size);

    retry = first;
    if (change == RETRY_SEQUENCE)
        retry.command.command_sequence += 0x100000000ULL;
    else if (change == RETRY_EXPECTED_STATE)
        retry.command.expected_state_sequence = 0x100000000ULL;
    else if (change == RETRY_PLAYER)
        retry.command.player_id = 1U;
    else if (change == RETRY_TYPE)
        retry.command.type = CARD_GAME_INTENT_ADVANCE_PHASE;
    else if (change == RETRY_CARD)
        retry.command.card_id = 41U;
    else if (change == RETRY_TARGET)
        retry.command.target_instance = 23U;
    else if (change == RETRY_SOURCE)
        retry.command.source_instance_id = 35U;
    else if (change == RETRY_CALLER_TIME)
        retry.command.authoritative_epoch = 1U;
    else if (change == RETRY_SESSION)
        retry.session_id += 0x100000000ULL;
    FT_ASSERT_EQ(expected, engine.submit_action(retry, &result, ft_nullptr));
    if (expected != FT_ERR_SUCCESS)
    {
        FT_ASSERT_EQ(11U, result.session_id);
        FT_ASSERT_EQ(12U, result.request_id);
        FT_ASSERT_EQ(13U, result.state_hash);
        FT_ASSERT_EQ(14U, result.result_value);
        FT_ASSERT_EQ(FT_FALSE, result.replayed);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.submit_action(first, &result, ft_nullptr));
    }
    FT_ASSERT_EQ(FT_TRUE, result.replayed);
    FT_ASSERT_EQ(first.request_id, result.request_id);
    FT_ASSERT_EQ(first.session_id, result.session_id);
    FT_ASSERT_EQ(original.state_hash, result.state_hash);
    FT_ASSERT_EQ(original.result_value, result.result_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&current_hash));
    FT_ASSERT_EQ(latest.state_hash, current_hash);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        after, sizeof(after), &size));
    FT_ASSERT_EQ(340U, size);
    FT_ASSERT_EQ(0, ft_memcmp(before, after, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_unchanged)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_UNCHANGED,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_sequence)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_SEQUENCE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_expected_state)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_EXPECTED_STATE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_player)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_PLAYER,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_type)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_TYPE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_card)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_CARD,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_target)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_TARGET,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_caller_time)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_CALLER_TIME,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v1_session)
{
    FT_ASSERT_EQ(1, check_action_retry(1U, RETRY_SESSION,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_unchanged)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_UNCHANGED,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_sequence)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_SEQUENCE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_expected_state)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_EXPECTED_STATE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_player)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_PLAYER,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_type)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_TYPE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_card)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_CARD,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_target)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_TARGET,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_caller_time)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_CALLER_TIME,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_session)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_SESSION,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v2_source)
{
    FT_ASSERT_EQ(1, check_action_retry(2U, RETRY_SOURCE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_unchanged)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_UNCHANGED,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_sequence)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_SEQUENCE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_expected_state)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_EXPECTED_STATE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_player)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_PLAYER,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_type)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_TYPE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_card)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_CARD,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_target)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_TARGET,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_caller_time)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_CALLER_TIME,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_session)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_SESSION,
        FT_ERR_INVALID_STATE));
    return (1);
}

FT_TEST(test_card_game_engine_retry_v3_source)
{
    FT_ASSERT_EQ(1, check_action_retry(3U, RETRY_SOURCE,
        FT_ERR_ALREADY_EXISTS));
    return (1);
}
