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

FT_TEST(test_card_game_allowance_ledger_get_snapshot_fresh)
{
    card_game_allowance_ledger owner;

    card_game_allowance_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_get_snapshot_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_allowance_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_apply_snapshot_fresh)
{
    card_game_allowance_ledger owner;

    card_game_allowance_snapshot snapshot{};
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_apply_snapshot_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_allowance_snapshot snapshot{};
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_matches_snapshot_fresh)
{
    card_game_allowance_ledger owner;

    card_game_allowance_snapshot snapshot{};
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_matches_snapshot_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_allowance_snapshot snapshot{};
    card_game_allowance_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_allowance_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_append_state_hash_fresh)
{
    card_game_allowance_ledger owner;

    uint64_t hash{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_append_state_hash_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint64_t hash{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_register_predicate_fresh)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_predicate(7U, allow_action, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_register_predicate_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_predicate(7U, allow_action, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_grant_fresh)
{
    card_game_allowance_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.grant(1U, 2U, 4U, 3U, 9U, 0U, 0U, 0U, 0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_grant_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.grant(1U, 2U, 4U, 3U, 9U, 0U, 0U, 0U, 0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_get_fresh)
{
    card_game_allowance_ledger owner;

    card_game_action_allowance allowance{};
    allowance.allowance_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &allowance);
        return ;
    }));
    FT_ASSERT_EQ(79U, allowance.allowance_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_get_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_action_allowance allowance{};
    allowance.allowance_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &allowance);
        return ;
    }));
    FT_ASSERT_EQ(79U, allowance.allowance_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_count_eligible_fresh)
{
    card_game_allowance_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.count_eligible(1U, 2U, 4U, 1U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_count_eligible_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.count_eligible(1U, 2U, 4U, 1U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_consume_fresh)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1U, 1U, 2U, 4U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_consume_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1U, 1U, 2U, 4U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_consume_first_fresh)
{
    card_game_allowance_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume_first(1U, 2U, 4U, 1U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_consume_first_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume_first(1U, 2U, 4U, 1U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_reset_epoch_fresh)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_epoch(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_reset_epoch_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_epoch(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_size_fresh)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_allowance_ledger_size_destroyed)
{
    card_game_allowance_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

#endif
