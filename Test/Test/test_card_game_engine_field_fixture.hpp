#ifndef TEST_CARD_GAME_ENGINE_FIELD_FIXTURE_HPP
#define TEST_CARD_GAME_ENGINE_FIELD_FIXTURE_HPP

#include "test_card_game_engine_journal_fixture.hpp"

enum journal_field
{
    FIELD_ACTOR,
    FIELD_CARD,
    FIELD_SOURCE,
    FIELD_TARGET,
    FIELD_DRAW,
    FIELD_DISCARD,
    FIELD_EPOCH,
    FIELD_RESULT,
    FIELD_ZONE,
    FIELD_REQUEST
};

static void change_record_field(uint8_t *record, const journal_layout &layout,
    journal_field field, uint64_t value)
{
    uint32_t offset = 0U;

    if (field == FIELD_REQUEST)
    {
        // Copy the first command's request ID, including its high bits.
        journal_u64(record + 8U, value);
        return ;
    }
    if (field == FIELD_EPOCH)
    {
        journal_u64(record + layout.target + 12U, value);
        return ;
    }
    if (field == FIELD_ACTOR)
        offset = layout.expected_sequence + 8U;
    else if (field == FIELD_CARD)
        offset = layout.expected_sequence + 16U;
    else if (field == FIELD_SOURCE)
        offset = layout.target - 4U;
    else if (field == FIELD_TARGET)
        offset = layout.target;
    else if (field == FIELD_DRAW)
        offset = layout.target + 4U;
    else if (field == FIELD_DISCARD)
        offset = layout.target + 8U;
    else if (field == FIELD_RESULT)
        offset = layout.hashes + 24U;
    else if (field == FIELD_ZONE)
        offset = 160U;
    uint32_t index = 0U;
    while (index < 4U)
    {
        record[offset + index] = static_cast<uint8_t>(value & 255U);
        value >>= 8U;
        ++index;
    }
    return ;
}

static int32_t check_journal_field(uint8_t version, uint8_t type,
    journal_field field, uint64_t value, int32_t expected)
{
    const journal_layout &layout = JOURNAL_VERSIONS[version - 1U];
    const uint32_t size = 12U + 2U * layout.size;
    card_game_engine engine;
    card_game_command_record record{};
    uint8_t input[340]{};
    uint8_t before[340]{};
    uint8_t after[340]{};
    uint32_t before_size = 0U;
    uint32_t after_size = 0U;
    uint8_t *second = input + 12U + layout.size;

    journal_header(input, version, 2U);
    journal_record(input + 12U, version, CARD_GAME_INTENT_END_TURN, 7U);
    journal_record(second, version, type, 8U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deserialize_command_records(input, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        before, sizeof(before), &before_size));
    FT_ASSERT_EQ(340U, before_size);

    change_record_field(second, layout, field, value);
    FT_ASSERT_EQ(expected, engine.deserialize_command_records(input, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        after, sizeof(after), &after_size));
    FT_ASSERT_EQ(before_size, after_size);
    if (expected == FT_ERR_SUCCESS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_command_record(1U, &record));
        if (field == FIELD_RESULT)
            FT_ASSERT_EQ(value, record.result_value);
        else if (field == FIELD_DRAW)
            FT_ASSERT_EQ(value, record.command.draw_count);
        else
            FT_ASSERT_EQ(value, record.command.required_discard_count);
        // Only the accepted field may differ in the upgraded version 13 log.
        change_record_field(before + 176U, JOURNAL_VERSIONS[12], field, value);
    }
    FT_ASSERT_EQ(0, ft_memcmp(before, after, before_size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

#endif
