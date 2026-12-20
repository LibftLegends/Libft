#include "test_card_game_engine_field_fixture.hpp"

FT_TEST(test_card_game_engine_field_v7_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_choose_option_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v7_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(7U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_choose_option_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_CHOOSE_OPTION,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_resolve_expired_choices_actor)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_ACTOR, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_resolve_expired_choices_card)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_CARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_resolve_expired_choices_target)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_TARGET, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_resolve_expired_choices_excess_result)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES + 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v8_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(8U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v9_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(9U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v10_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(10U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v11_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(11U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_resolve_expired_choices_max_result)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES,
        FIELD_RESULT, FT_CARD_GAME_MAX_CHOICES,
        FT_ERR_SUCCESS));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_play_effect_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_missing_card)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_CARD, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_play_effect_missing_source)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_SOURCE, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_missing_source)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_SOURCE, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_play_effect_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_missing_target)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_TARGET, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v12_play_effect_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(12U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_discard)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_DISCARD, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_draw)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_DRAW, 1U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_engine_field_v13_play_effect_missing_zone)
{
    FT_ASSERT_EQ(1, check_journal_field(13U, CARD_GAME_INTENT_PLAY_EFFECT,
        FIELD_ZONE, 0U,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}
