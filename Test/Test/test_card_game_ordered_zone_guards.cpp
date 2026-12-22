#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_ordered_zone.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t destroy_zone(card_game_ordered_zone &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

FT_TEST(test_card_game_ordered_zone_clear_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_clear_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_top_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_top(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_top_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_top(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_bottom_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_bottom(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_bottom_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_bottom(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_insert_at_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_at(0U, 11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_insert_at_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_at(0U, 11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_top_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_top_entry(entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_top_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_top_entry(entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_bottom_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_bottom_entry(entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_push_bottom_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_bottom_entry(entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_insert_entry_at_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_entry_at(0U, entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_insert_entry_at_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_entry_at(0U, entry);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_peek_top_fresh)
{
    card_game_ordered_zone owner;

    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_peek_top_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_peek_bottom_fresh)
{
    card_game_ordered_zone owner;

    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_bottom(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_peek_bottom_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_bottom(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_top_fresh)
{
    card_game_ordered_zone owner;

    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_top_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_bottom_fresh)
{
    card_game_ordered_zone owner;

    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_bottom_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom(&id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_remove_instance_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_instance(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_remove_instance_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_instance(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_get_fresh)
{
    card_game_ordered_zone owner;

    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_get_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint32_t id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(0U, &id);
        return ;
    }));
    FT_ASSERT_EQ(73U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_top_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top_entry(&entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_top_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_top_entry(&entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_bottom_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom_entry(&entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_pop_bottom_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_bottom_entry(&entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_remove_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_entry(11U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_remove_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_entry(11U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_get_entry_fresh)
{
    card_game_ordered_zone owner;

    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_entry(0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_get_entry_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    card_game_zone_entry entry{11U, 104U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_entry(0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(11U, entry.instance_id);
    FT_ASSERT_EQ(104U, entry.card_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_contains_instance_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.contains_instance(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_contains_instance_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.contains_instance(11U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_shuffle_fresh)
{
    card_game_ordered_zone owner;

    uint64_t seed = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle(&seed);
        return ;
    }));
    FT_ASSERT_EQ(19U, seed);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_shuffle_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    uint64_t seed = 19U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle(&seed);
        return ;
    }));
    FT_ASSERT_EQ(19U, seed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_size_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_size_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_capacity_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_capacity_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, destroy_zone(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

#endif
