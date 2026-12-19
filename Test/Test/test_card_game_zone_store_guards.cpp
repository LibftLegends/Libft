#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_zone_store.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t destroy_zone(card_game_zone_store &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

FT_TEST(test_card_game_zone_store_get_snapshot_fresh)
{
    card_game_zone_store owner;

    card_game_zone_store_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_get_snapshot_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_store_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_apply_snapshot_fresh)
{
    card_game_zone_store owner;

    card_game_zone_store_snapshot snapshot{};
    card_game_zone_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_apply_snapshot_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_store_snapshot snapshot{};
    card_game_zone_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_matches_snapshot_fresh)
{
    card_game_zone_store owner;

    card_game_zone_store_snapshot snapshot{};
    card_game_zone_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_matches_snapshot_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_store_snapshot snapshot{};
    card_game_zone_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_zone_store::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_append_state_hash_fresh)
{
    card_game_zone_store owner;

    uint64_t hash = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_append_state_hash_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint64_t hash = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_register_zone_fresh)
{
    card_game_zone_store owner;

    card_game_zone_store_definition definition{10U, 4U, 1U, FT_TRUE};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_zone(definition);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_register_zone_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_store_definition definition{10U, 4U, 1U, FT_TRUE};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_zone(definition);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_get_zone_fresh)
{
    card_game_zone_store owner;

    card_game_zone_store_definition definition{10U, 4U, 1U, FT_TRUE};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_zone(10U, &definition);
        return ;
    }));
    FT_ASSERT_EQ(10U, definition.zone_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_get_zone_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_store_definition definition{10U, 4U, 1U, FT_TRUE};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_zone(10U, &definition);
        return ;
    }));
    FT_ASSERT_EQ(10U, definition.zone_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_top_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_top(0U, 10U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_top_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_top(0U, 10U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_bottom_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_bottom(0U, 10U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_bottom_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_bottom(0U, 10U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_at_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_at(0U, 10U, 0U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_insert_at_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_at(0U, 10U, 0U, entry, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_peek_top_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_peek_top_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_peek_bottom_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_bottom(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_peek_bottom_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_bottom(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_pop_top_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_pop_top_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_pop_bottom_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_pop_bottom_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom(0U, 10U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_remove_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove(0U, 10U, 11U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_remove_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove(0U, 10U, 11U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_move_instance_fresh)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move_instance(0U, 10U, 12U, 11U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_move_instance_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move_instance(0U, 10U, 12U, 11U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_inspect_fresh)
{
    card_game_zone_store owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.inspect(0U, 10U, 0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_inspect_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.inspect(0U, 10U, 0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_contains_fresh)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.contains(0U, 10U, 11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_contains_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.contains(0U, 10U, 11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_shuffle_fresh)
{
    card_game_zone_store owner;

    uint64_t seed = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle(0U, 10U, &seed);
        return ;
    }));
    FT_ASSERT_EQ(19U, seed);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_shuffle_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint64_t seed = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle(0U, 10U, &seed);
        return ;
    }));
    FT_ASSERT_EQ(19U, seed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_size_fresh)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size(0U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_size_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size(0U, 10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

#endif
