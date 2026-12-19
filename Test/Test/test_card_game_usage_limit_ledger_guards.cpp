#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_usage_limits.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_usage_limit_ledger_get_snapshot_fresh)
{
    card_game_usage_limit_ledger owner;

    card_game_usage_limit_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_get_snapshot_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_usage_limit_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_apply_snapshot_fresh)
{
    card_game_usage_limit_ledger owner;

    card_game_usage_limit_snapshot snapshot{};
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_apply_snapshot_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_usage_limit_snapshot snapshot{};
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_matches_snapshot_fresh)
{
    card_game_usage_limit_ledger owner;

    card_game_usage_limit_snapshot snapshot{};
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_matches_snapshot_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_usage_limit_snapshot snapshot{};
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_usage_limit_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_append_state_hash_fresh)
{
    card_game_usage_limit_ledger owner;

    uint64_t hash{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_append_state_hash_destroyed)
{
    card_game_usage_limit_ledger owner;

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

FT_TEST(test_card_game_usage_limit_ledger_register_limit_fresh)
{
    card_game_usage_limit_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_limit(11U, 1U, CARD_GAME_USAGE_TURN, 1U,
            3U, CARD_GAME_USAGE_ON_ATTEMPT, 0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_register_limit_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_limit(11U, 1U, CARD_GAME_USAGE_TURN, 1U,
            3U, CARD_GAME_USAGE_ON_ATTEMPT, 0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_get_fresh)
{
    card_game_usage_limit_ledger owner;

    card_game_usage_limit limit{};
    limit.limit_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &limit);
        return ;
    }));
    FT_ASSERT_EQ(79U, limit.limit_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_get_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_usage_limit limit{};
    limit.limit_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &limit);
        return ;
    }));
    FT_ASSERT_EQ(79U, limit.limit_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_can_consume_fresh)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.can_consume(1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_can_consume_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.can_consume(1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_consume_fresh)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_consume_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_reset_epoch_fresh)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_epoch(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_reset_epoch_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_epoch(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_size_fresh)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_size_destroyed)
{
    card_game_usage_limit_ledger owner;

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
