#ifndef TEST_CARD_GAME_CHOICE_LEDGER_FIXTURE_HPP
# define TEST_CARD_GAME_CHOICE_LEDGER_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_choices.hpp"

static int32_t populate_choice(card_game_choice_ledger &owner)
{
    uint32_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(1U, CARD_GAME_CHOICE_MODE, 7U, 2U, &id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_option(id, {2U, 10U, 20U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_option(id, {3U, 30U, 40U}));
    return (1);
}

static int32_t check_pending_choice(const card_game_choice_ledger &owner)
{
    card_game_choice choice{};
    uint32_t pending = 0U;

    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.pending_count(&pending));
    FT_ASSERT_EQ(1U, pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.pending_count_for_player(1U, &pending));
    FT_ASSERT_EQ(1U, pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    FT_ASSERT_EQ(FT_FALSE, choice.resolved);
    FT_ASSERT_EQ(0U, choice.selected_option_id);
    FT_ASSERT_EQ(2U, choice.default_option_id);
    FT_ASSERT_EQ(2U, choice.option_count);
    FT_ASSERT_EQ(2U, choice.options[0].option_id);
    FT_ASSERT_EQ(3U, choice.options[1].option_id);
    FT_ASSERT_EQ(7U, choice.deadline_epoch);
    return (1);
}

#endif
