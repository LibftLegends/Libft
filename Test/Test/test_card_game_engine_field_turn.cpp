#include "test_card_game_engine_field_fixture.hpp"

FT_TEST(test_card_game_engine_field_v5_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(5U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v6_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(6U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v7_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v6_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(6U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v7_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v7_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_epoch)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_EPOCH, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_result)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_RESULT, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_source)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_SOURCE, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_source)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_SOURCE, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_source)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_SOURCE, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_source)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_SOURCE, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_source)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_SOURCE, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v4_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(4U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v5_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(5U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v6_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(6U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v7_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_end_turn_duplicate_request)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_END_TURN,
        FIELD_REQUEST, 0x200000007ULL,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}
