#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

enum deck_step
{
    STEP_PUSH_TOP,
    STEP_PUSH_BOTTOM,
    STEP_INSERT,
    STEP_DRAW_TOP,
    STEP_DRAW_BOTTOM,
    STEP_TAKE_MIDDLE,
    STEP_DRAW_HAND,
    STEP_RELEASE,
    STEP_DISCARD,
    STEP_PLAY,
    STEP_POP_ZONE,
    STEP_TAKE_ZONE
};

// Card definitions are unique in this fixture. Physical deck, hand and discard
// IDs are the definition ID plus 100. Board instances receive new engine IDs.
struct expected_cards
{
    std::vector<uint32_t> deck{7U, 8U, 9U, 10U, 11U, 12U};
    std::vector<uint32_t> hand{1U, 2U, 3U};
    std::vector<uint32_t> discard{6U, 5U, 4U};
    std::vector<uint32_t> board;
};

static int32_t start_deck_sequence(card_game_engine &engine)
{
    uint32_t id = 1U;
    card_game_deck_card card{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 6U, 20U, 5U, 10U, 10U}));
    while (id <= 14U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
            {id, CARD_GAME_CREATURE, 1U, 2, 3, CARD_GAME_NO_EFFECT}));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_zone({41U, 8U, 1U, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    id = 1U;
    while (id <= 12U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_bottom_instance(0U, 100U + id, id));
        ++id;
    }
    id = 1U;
    while (id <= 6U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(0U, &card));
        if (id > 3U)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.discard_hand_instance(0U, 100U + id, 41U));
        ++id;
    }
    return (1);
}

static int32_t apply_deck_step(card_game_engine &engine, expected_cards &cards,
    deck_step step, uint32_t added)
{
    card_game_deck_card out{};
    uint32_t taken = 0U;

    if (step == STEP_PUSH_TOP)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top_instance(0U, 100U + added, added));
        cards.deck.insert(cards.deck.begin(), added);
    }
    else if (step == STEP_PUSH_BOTTOM)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_bottom_instance(0U, 100U + added, added));
        cards.deck.push_back(added);
    }
    else if (step == STEP_INSERT)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_insert_instance_at(0U, 1U, 100U + added, added));
        cards.deck.insert(cards.deck.begin() + 1, added);
    }
    else if (step == STEP_DRAW_TOP || step == STEP_DRAW_HAND)
    {
        taken = cards.deck.front();
        if (step == STEP_DRAW_HAND)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(0U, &out));
            cards.hand.push_back(taken);
        }
        else
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_draw_top(0U, &out));
        cards.deck.erase(cards.deck.begin());
    }
    else if (step == STEP_DRAW_BOTTOM)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_draw_bottom(0U, &out.card_id));
        FT_ASSERT_EQ(cards.deck.back(), out.card_id);
        cards.deck.pop_back();
    }
    else if (step == STEP_TAKE_MIDDLE)
    {
        taken = cards.deck[1];
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_draw_instance(0U, 100U + taken, &out));
        cards.deck.erase(cards.deck.begin() + 1);
    }
    else if (step == STEP_POP_ZONE)
    {
        taken = cards.discard.back();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.zone_pop_bottom(0U, 41U, &out));
        cards.discard.pop_back();
    }
    else if (step == STEP_TAKE_ZONE)
    {
        taken = cards.discard.front();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.zone_remove_instance(0U, 41U, 100U + taken, &out));
        cards.discard.erase(cards.discard.begin());
    }
    else
    {
        const uint32_t id = cards.hand[1];
        if (step == STEP_RELEASE)
        {
            taken = id;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.hand_remove_instance(0U, 100U + id, &out));
        }
        else if (step == STEP_DISCARD)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.discard_hand_instance(0U, 100U + id, 41U));
            cards.discard.insert(cards.discard.begin(), id);
        }
        else
        {
            FT_ASSERT_EQ(STEP_PLAY, step);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.play_card_from_hand(0U, 100U + id, 0U, ft_nullptr));
            cards.board.push_back(id);
        }
        cards.hand.erase(cards.hand.begin() + 1);
    }
    if (taken != 0U)
    {
        FT_ASSERT_EQ(taken, out.card_id);
        FT_ASSERT_EQ(100U + taken, out.instance_id);
    }
    return (1);
}

static int32_t check_deck_state(const card_game_engine &engine,
    const expected_cards &cards)
{
    uint32_t count = 0U;
    uint32_t index = 0U;
    card_game_deck_card card{};
    card_game_card_instance creature{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_deck_count(0U, &count));
    FT_ASSERT_EQ(cards.deck.size(), count);
    while (index < count)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_inspect(0U, index, &card));
        FT_ASSERT_EQ(cards.deck[index], card.card_id);
        FT_ASSERT_EQ(100U + cards.deck[index], card.instance_id);
        ++index;
    }
    index = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_hand_count(0U, &count));
    FT_ASSERT_EQ(cards.hand.size(), count);
    while (index < count)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.hand_inspect(0U, index, &card));
        FT_ASSERT_EQ(cards.hand[index], card.card_id);
        FT_ASSERT_EQ(100U + cards.hand[index], card.instance_id);
        ++index;
    }
    index = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_zone_count(0U, 41U, &count));
    FT_ASSERT_EQ(cards.discard.size(), count);
    while (index < count)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.zone_inspect(0U, 41U, index, &card));
        FT_ASSERT_EQ(cards.discard[index], card.card_id);
        FT_ASSERT_EQ(100U + cards.discard[index], card.instance_id);
        ++index;
    }
    index = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_board_count(0U, &count));
    FT_ASSERT_EQ(cards.board.size(), count);
    while (index < count)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_instance(0U, index, &creature));
        FT_ASSERT_EQ(cards.board[index], creature.definition_id);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_player_mana(0U, &count));
    FT_ASSERT_EQ(5U - cards.board.size(), count);
    return (1);
}

static int32_t check_sequence(deck_step first, deck_step second)
{
    card_game_engine engine;
    card_game_engine replica;
    card_game_snapshot baseline{};
    card_game_delta delta{};
    expected_cards cards;
    uint64_t expected_hash = 0U;
    uint64_t actual_hash = 0U;

    FT_ASSERT_EQ(1, start_deck_sequence(engine));
    FT_ASSERT_EQ(1, start_deck_sequence(replica));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&baseline));
    FT_ASSERT_EQ(1, apply_deck_step(engine, cards, first, 13U));
    FT_ASSERT_EQ(1, check_deck_state(engine, cards));
    FT_ASSERT_EQ(1, apply_deck_step(engine, cards, second, 14U));
    FT_ASSERT_EQ(1, check_deck_state(engine, cards));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.create_delta(baseline, &delta));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.apply_delta(delta));
    FT_ASSERT_EQ(1, check_deck_state(replica, cards));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&expected_hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.get_state_hash(&actual_hash));
    FT_ASSERT_EQ(expected_hash, actual_hash);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica.apply_delta(delta));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.get_state_hash(&actual_hash));
    FT_ASSERT_EQ(expected_hash, actual_hash);
    card_game_deck_card next{};
    card_game_deck_card replicated{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.deck_push_top(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_inspect(0U, 0U, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.deck_inspect(0U, 0U, &replicated));
    FT_ASSERT_EQ(next.instance_id, replicated.instance_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&expected_hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica.get_state_hash(&actual_hash));
    FT_ASSERT_EQ(expected_hash, actual_hash);
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_top_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_TOP, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_push_bottom_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PUSH_BOTTOM, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_insert_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_INSERT, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_top_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_TOP, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_bottom_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_BOTTOM, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_middle_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_MIDDLE, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_draw_hand_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DRAW_HAND, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_release_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_RELEASE, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_discard_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_DISCARD, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_play_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_PLAY, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_pop_zone_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_POP_ZONE, STEP_TAKE_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_push_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_PUSH_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_push_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_PUSH_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_insert)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_INSERT));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_draw_top)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_DRAW_TOP));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_draw_bottom)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_DRAW_BOTTOM));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_take_middle)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_TAKE_MIDDLE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_draw_hand)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_DRAW_HAND));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_release)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_RELEASE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_discard)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_DISCARD));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_play)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_PLAY));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_pop_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_POP_ZONE));
    return (1);
}

FT_TEST(test_card_game_engine_pair_take_zone_then_take_zone)
{
    FT_ASSERT_EQ(1, check_sequence(STEP_TAKE_ZONE, STEP_TAKE_ZONE));
    return (1);
}
