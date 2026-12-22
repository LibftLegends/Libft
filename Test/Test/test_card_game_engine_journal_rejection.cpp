#include "test_card_game_engine_journal_fixture.hpp"

enum journal_fault
{
    SHORT_RECORD,
    TRAILING_BYTE,
    REPEATED_SEQUENCE,
    DECREASING_SEQUENCE,
    ZERO_SEQUENCE,
    UNKNOWN_COMMAND,
    MISSING_REQUEST,
    MIXED_SESSIONS,
    MISSING_LEGACY_ZONE,
    UNEXPECTED_ZONE
};

static int32_t check_journal_rejection(uint8_t version, journal_fault fault)
{
    const journal_layout &layout = JOURNAL_VERSIONS[version - 1U];
    card_game_engine engine;
    card_game_command command{};
    uint8_t input[341]{};
    uint8_t before[176]{};
    uint8_t after[176]{};
    uint32_t before_size = 0U;
    uint32_t after_size = 0U;
    uint32_t size = 12U + 2U * layout.size;
    uint8_t *second = input + 12U + layout.size;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    command.command_sequence = 1U;
    command.type = CARD_GAME_INTENT_END_TURN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.submit_command(command, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        before, sizeof(before), &before_size));
    FT_ASSERT_EQ(176U, before_size);

    journal_header(input, version, 2U);
    journal_record(input + 12U, version, 2U, 7U);
    journal_record(second, version, 2U, 8U);
    if (fault == MISSING_LEGACY_ZONE)
        journal_record(second, version, 8U, 8U);
    // Confirm the two-record input works before changing one field or length.
    {
        card_game_engine control;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, control.initialize(
            {3U, 4U, 20U, 5U, 10U, 10U}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, control.deserialize_command_records(input, size));
        uint32_t count = 0U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, control.get_command_record_count(&count));
        FT_ASSERT_EQ(2U, count);
    }
    if (fault == SHORT_RECORD)
        --size;
    else if (fault == TRAILING_BYTE)
        ++size;
    else if (fault == REPEATED_SEQUENCE)
        journal_u64(second, 0x100000007ULL);
    else if (fault == DECREASING_SEQUENCE)
        journal_u64(second, 0x100000006ULL);
    else if (fault == ZERO_SEQUENCE)
        journal_u64(input + 12U, 0U);
    else if (fault == UNKNOWN_COMMAND)
        second[layout.expected_sequence + 12U] =
            static_cast<uint8_t>(layout.last_type + 1U);
    else if (fault == MISSING_REQUEST)
        journal_u64(second + 8U, 0U);
    else if (fault == MIXED_SESSIONS)
        journal_u64(second + 16U, 0x300000002ULL);
    else if (fault == MISSING_LEGACY_ZONE)
        second[52U] = 0U;
    else if (fault == UNEXPECTED_ZONE)
        second[160U] = 42U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        engine.deserialize_command_records(input, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        after, sizeof(after), &after_size));
    FT_ASSERT_EQ(before_size, after_size);
    FT_ASSERT_EQ(0, ft_memcmp(before, after, before_size));

    // The failed import must also leave the live sequence cursor usable.
    command.player_id = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.submit_command(command, ft_nullptr));
    command.command_sequence = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.submit_command(command, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(1U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(2U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(3U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(4U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(5U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(6U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(7U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(8U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(9U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_reject_missing_request)
{
    FT_ASSERT_EQ(1, check_journal_rejection(10U, MISSING_REQUEST));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_reject_mixed_sessions)
{
    FT_ASSERT_EQ(1, check_journal_rejection(11U, MIXED_SESSIONS));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_reject_missing_legacy_zone)
{
    FT_ASSERT_EQ(1, check_journal_rejection(12U, MISSING_LEGACY_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_short_record)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, SHORT_RECORD));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_trailing_byte)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, TRAILING_BYTE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_repeated_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, REPEATED_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_decreasing_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, DECREASING_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_zero_sequence)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, ZERO_SEQUENCE));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_unknown_command)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, UNKNOWN_COMMAND));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_reject_unexpected_zone)
{
    FT_ASSERT_EQ(1, check_journal_rejection(13U, UNEXPECTED_ZONE));
    return (1);
}
