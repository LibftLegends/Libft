#include "test_card_game_replay_fixture.hpp"

FT_TEST(test_card_game_engine_field_replay_draw_card_id)
{
    card_game_replay owner;
    card_game_replay_event event = replay_event(3U);

    FT_ASSERT_EQ(1, populate_replay(owner));
    event.command_type = CARD_GAME_INTENT_DRAW_CARD;
    event.draw_count = 1U;
    event.card_id = 41U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    event.card_id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(event));
    FT_ASSERT_EQ(2U, owner.event_count());
    return (1);
}

FT_TEST(test_card_game_engine_field_replay_draw_target_instance)
{
    card_game_replay owner;
    card_game_replay_event event = replay_event(3U);

    FT_ASSERT_EQ(1, populate_replay(owner));
    event.command_type = CARD_GAME_INTENT_DRAW_CARD;
    event.draw_count = 1U;
    event.target_instance = 41U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    event.target_instance = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(event));
    FT_ASSERT_EQ(2U, owner.event_count());
    return (1);
}
