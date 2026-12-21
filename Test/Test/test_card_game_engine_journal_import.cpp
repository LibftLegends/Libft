#include "test_card_game_engine_journal_fixture.hpp"

static int32_t check_journal_import(uint8_t version, uint8_t type)
{
    card_game_engine engine;
    card_game_command_record record{};
    uint8_t input[176]{};
    uint8_t expected[176]{};
    uint8_t output[176]{};
    uint32_t size = 0U;
    uint32_t count = 0U;

    journal_header(input, version, 1U);
    journal_record(input + 12U, version, type, 9U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deserialize_command_records(input,
        12U + JOURNAL_VERSIONS[version - 1U].size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_command_record_count(&count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_command_record(0U, &record));
    FT_ASSERT_EQ(type, static_cast<uint8_t>(record.command.type));
    FT_ASSERT_EQ(0x100000009ULL, record.command.command_sequence);
    FT_ASSERT_EQ(0x400000002ULL, record.command.expected_state_sequence);
    FT_ASSERT_EQ(0x600000004ULL, record.rules_hash);
    FT_ASSERT_EQ(0x700000005ULL, record.state_hash_before);
    FT_ASSERT_EQ(0x800000006ULL, record.state_hash_after);

    // Check every byte after upgrading the historical layout to version 13.
    journal_header(expected, 13U, 1U);
    uint8_t *current = expected + 12U;
    journal_record(current, 13U, type, 9U);
    if (version < 4U)
        journal_u64(current + 8U, 0U);
    if (version < 10U)
        journal_u64(current + 16U, 0U);
    if (version < 9U)
        current[44U] = 0U;
    if (type == 5U && version < 5U)
        current[52U] = 1U;
    if (version < 6U)
        current[56U] = 0U;
    if (version < 11U)
        ft_bzero(current + 96U, 64U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_command_records(
        output, sizeof(output), &size));
    FT_ASSERT_EQ(176U, size);
    FT_ASSERT_EQ(0, ft_memcmp(expected, output, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}


FT_TEST(test_card_game_engine_journal_v1_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(1U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(1U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v1_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(1U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(2U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(2U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(2U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v2_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(2U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(3U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(3U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(3U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(3U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v3_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(3U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(4U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(4U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(4U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(4U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v4_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(4U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(5U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(5U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(5U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(5U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v5_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(5U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(6U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(6U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(6U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(6U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v6_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(6U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v7_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(7U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v8_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(8U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v9_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(9U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v10_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(10U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v11_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(11U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v12_import_play_effect)
{
    FT_ASSERT_EQ(1, check_journal_import(12U, 8U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_play_card)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 1U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_end_turn)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 2U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_advance_phase)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 3U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_discard_hand)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 4U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_draw_card)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_choose_option)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 6U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_resolve_expired)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 7U));
    return (1);
}

FT_TEST(test_card_game_engine_journal_v13_import_play_effect)
{
    FT_ASSERT_EQ(1, check_journal_import(13U, 8U));
    return (1);
}
