#include "test_card_game_choice_ledger_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_choice_ledger_get_snapshot_fresh)
{
    card_game_choice_ledger owner;

    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_snapshot_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_snapshot_fresh)
{
    card_game_choice_ledger owner;

    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_snapshot_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_matches_snapshot_fresh)
{
    card_game_choice_ledger owner;

    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_matches_snapshot_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice_snapshot snapshot{0U, 1U, ft_nullptr};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_append_state_hash_fresh)
{
    card_game_choice_ledger owner;

    uint64_t hash{};
    hash = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(77U, hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_append_state_hash_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint64_t hash{};
    hash = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(77U, hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_fresh)
{
    card_game_choice_ledger owner;

    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.open(1U, CARD_GAME_CHOICE_TARGET, 7U, 2U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_open_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.open(1U, CARD_GAME_CHOICE_TARGET, 7U, 2U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_add_option_fresh)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_option(1U, {3U, 11U, 22U});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_add_option_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_option(1U, {3U, 11U, 22U});
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_fresh)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.choose(1U, 1U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_choose_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.choose(1U, 1U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_expired_fresh)
{
    card_game_choice_ledger owner;

    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resolve_expired(7U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_expired_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resolve_expired(7U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_all_pending_to_default_fresh)
{
    card_game_choice_ledger owner;

    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resolve_all_pending_to_default(&count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_resolve_all_pending_to_default_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resolve_all_pending_to_default(&count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_fresh)
{
    card_game_choice_ledger owner;

    card_game_choice choice{};
    choice.choice_id = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &choice);
        return ;
    }));
    FT_ASSERT_EQ(77U, choice.choice_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_get_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice choice{};
    choice.choice_id = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(1U, &choice);
        return ;
    }));
    FT_ASSERT_EQ(77U, choice.choice_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_query_pending_for_player_fresh)
{
    card_game_choice_ledger owner;

    std::vector<card_game_pending_choice_view> views(1U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.query_pending_for_player(1U, views);
        return ;
    }));
    FT_ASSERT_EQ(1U, views.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_query_pending_for_player_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    std::vector<card_game_pending_choice_view> views(1U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.query_pending_for_player(1U, views);
        return ;
    }));
    FT_ASSERT_EQ(1U, views.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_pending_count_for_player_fresh)
{
    card_game_choice_ledger owner;

    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pending_count_for_player(1U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_pending_count_for_player_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pending_count_for_player(1U, &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_pending_count_fresh)
{
    card_game_choice_ledger owner;

    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pending_count(&count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_pending_count_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pending_count(&count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_fresh)
{
    card_game_choice_ledger owner;

    uint8_t wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES]{};
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize(wire, sizeof(wire), &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES]{};
    uint32_t count{};
    count = 77U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize(wire, sizeof(wire), &count);
        return ;
    }));
    FT_ASSERT_EQ(77U, count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_fresh)
{
    card_game_choice_ledger owner;

    uint8_t wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES]{};
    card_game_choice_ledger source;
    uint32_t length = 0U;
    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(wire, sizeof(wire), &length));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.deserialize(wire, length);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES]{};
    card_game_choice_ledger source;
    uint32_t length = 0U;
    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(wire, sizeof(wire), &length));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.deserialize(wire, length);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_size_fresh)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_size_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_duplicate_initialize)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_destroy_fresh)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_destroy_twice)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_self)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_fresh_source)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice_ledger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_destroyed_into_fresh)
{
    card_game_choice_ledger owner;

    card_game_choice_ledger source;

    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_destroyed_into_live)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice_ledger source;

    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_destroyed_into_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice_ledger source;

    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._pending_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._pending_count);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_move_live_into_destroyed)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_choice_ledger source;

    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._pending_count);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

#endif
