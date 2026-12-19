#include "test_card_game_choice_ledger_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_choice_ledger_open_invalid_kind)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint32_t id = 81U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.open(1U,
        static_cast<card_game_choice_kind>(0U), 7U, 2U, &id));
    FT_ASSERT_EQ(81U, id);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_null_output)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.open(1U,
        CARD_GAME_CHOICE_MODE, 7U, 2U, ft_nullptr));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_full)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t id = 0U;
    while (id < FT_CARD_GAME_MAX_CHOICES)
    {
        const uint32_t previous = id;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open(1U, CARD_GAME_CHOICE_MODE, 7U, 0U, &id));
        FT_ASSERT_EQ(previous + 1U, id);
    }
    FT_ASSERT_EQ(FT_ERR_FULL, owner.open(1U, CARD_GAME_CHOICE_MODE, 7U, 0U, &id));
    FT_ASSERT_EQ(FT_CARD_GAME_MAX_CHOICES, id);
    FT_ASSERT_EQ(FT_CARD_GAME_MAX_CHOICES, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_exhausted_next_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    owner._next_id = UINT32_MAX;
    uint32_t id = 71U;
    FT_ASSERT_EQ(FT_ERR_FULL, owner.open(1U, CARD_GAME_CHOICE_MODE, 7U, 0U, &id));
    FT_ASSERT_EQ(71U, id);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_zero_next_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    owner._next_id = 0U;
    uint32_t id = 71U;
    FT_ASSERT_EQ(FT_ERR_FULL, owner.open(1U, CARD_GAME_CHOICE_MODE, 7U, 0U, &id));
    FT_ASSERT_EQ(71U, id);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_option_unknown_choice)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.add_option(91U, {3U, 1U, 2U}));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_zero_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.add_option(1U, {0U, 1U, 2U}));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_at_deadline)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, owner.choose(1U, 1U, 2U, 7U));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_after_deadline)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, owner.choose(1U, 1U, 3U, 8U));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_unknown_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.choose(91U, 1U, 2U, 1U));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_zero_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.choose(1U, 1U, 0U, 1U));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_all_null)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.resolve_all_pending_to_default(ft_nullptr));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_null)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get(1U, ft_nullptr));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_option_already_resolved)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.choose(1U, 1U, 3U, 1U));
    FT_ASSERT_EQ(FT_ERR_FULL, owner.add_option(1U, {4U, 5U, 6U}));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    FT_ASSERT_EQ(2U, choice.option_count);
    FT_ASSERT_EQ(3U, choice.selected_option_id);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_option_full)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint32_t id = 4U;
    while (id <= FT_CARD_GAME_MAX_CHOICE_OPTIONS + 1U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_option(1U, {id, 1U, 2U}));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, owner.add_option(1U, {id, 1U, 2U}));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    FT_ASSERT_EQ(FT_CARD_GAME_MAX_CHOICE_OPTIONS, choice.option_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_expire_optional_count)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.resolve_expired(7U, ft_nullptr));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    FT_ASSERT_EQ(FT_TRUE, choice.resolved);
    FT_ASSERT_EQ(2U, choice.selected_option_id);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_all_none_pending)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.choose(1U, 1U, 3U, 1U));
    uint32_t count = 71U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.resolve_all_pending_to_default(&count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_query_clears_previous_output)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    std::vector<card_game_pending_choice_view> views;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.query_pending_for_player(1U, views));
    FT_ASSERT_EQ(1U, views.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.query_pending_for_player(2U, views));
    FT_ASSERT_EQ(0U, views.size());
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_zero_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    card_game_choice choice{};
    choice.choice_id = 31U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get(0U, &choice));
    FT_ASSERT_EQ(31U, choice.choice_id);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_zero_populated)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    choice.choice_id = 31U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get(0U, &choice));
    FT_ASSERT_EQ(31U, choice.choice_id);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_unknown_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    card_game_choice choice{};
    choice.choice_id = 31U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get(87U, &choice));
    FT_ASSERT_EQ(31U, choice.choice_id);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_unknown_populated)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    choice.choice_id = 31U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get(87U, &choice));
    FT_ASSERT_EQ(31U, choice.choice_id);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

#endif
