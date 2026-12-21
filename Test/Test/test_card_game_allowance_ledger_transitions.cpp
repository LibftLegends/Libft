#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_resources.hpp"

#ifdef LIBFT_TEST_BUILD

static ft_bool allow_action(uint32_t action, uint32_t tags, uint32_t context,
    void *) noexcept
{
    if (action == 2U && tags == 4U && context == 8U)
        return (FT_TRUE);
    return (FT_FALSE);
}

static int32_t add_record(card_game_allowance_ledger &owner, uint32_t key)
{
    uint32_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_predicate(key, allow_action, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.grant(1U, 2U, 4U, 3U, 9U,
        0U, 0U, key, 8U, &id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.consume(id, 1U, 2U, 4U, 1U));
    return (1);
}

static int32_t check_record(const card_game_allowance_ledger &owner, uint32_t key)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    card_game_action_allowance allowance{};
    uint32_t count = 0U;
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(1U, owner._predicate_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &allowance));
    FT_ASSERT_EQ(key, allowance.predicate_id);
    FT_ASSERT_EQ(2U, allowance.remaining_uses);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.count_eligible(1U, 2U, 4U, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_duplicate_initialize)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_destroy_fresh)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._predicate_count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_destroy_twice)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._predicate_count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_reinitialize_after_destroy)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_self)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_fresh_source)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_live_into_fresh)
{
    card_game_allowance_ledger owner;
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_live_into_live)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_live_into_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_destroyed_into_fresh)
{
    card_game_allowance_ledger owner;
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._predicate_count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_destroyed_into_live)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._predicate_count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_move_destroyed_into_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._predicate_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._predicate_count);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_unknown_predicate)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t id = 91U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.grant(1U, 2U, 4U, 3U, 9U,
        0U, 0U, 7U, 8U, &id));
    FT_ASSERT_EQ(91U, id);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

#endif
