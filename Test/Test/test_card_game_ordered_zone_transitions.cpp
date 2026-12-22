#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_ordered_zone.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t populate(card_game_ordered_zone &owner, uint32_t id)
{
    const card_game_zone_entry first{id + 1U, 101U};
    const card_game_zone_entry second{id + 2U, 102U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_bottom_entry(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_top_entry(second));
    return (1);
}

static int32_t check_zone(const card_game_ordered_zone &owner, uint32_t id)
{
    card_game_zone_entry entry{};

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4U, owner.capacity());
    FT_ASSERT_EQ(FT_FALSE, owner._allow_duplicates);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_entry(0U, &entry));
    FT_ASSERT_EQ(id + 2U, entry.instance_id);
    FT_ASSERT_EQ(102U, entry.card_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_entry(1U, &entry));
    FT_ASSERT_EQ(id + 1U, entry.instance_id);
    FT_ASSERT_EQ(101U, entry.card_id);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_duplicate_initialize)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(5U, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_destroy_fresh)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_destroy_twice)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_reinitialize_after_destroy)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U, FT_TRUE));
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_bottom(11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_top(13U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_bottom(11U));
    uint32_t id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(0U, &id));
    FT_ASSERT_EQ(13U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(2U, &id));
    FT_ASSERT_EQ(11U, id);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_self)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_fresh_source)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_live_into_fresh)
{
    card_game_ordered_zone owner;
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_live_into_live)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_live_into_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_destroyed_into_fresh)
{
    card_game_ordered_zone owner;
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_destroyed_into_live)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_move_destroyed_into_destroyed)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_ordered_zone source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(0U, source._capacity);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_ordered_zone_zero_initial_capacity)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize(0U, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_ordered_zone_excess_initial_capacity)
{
    card_game_ordered_zone owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize(FT_CARD_GAME_MAX_CARDS + 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

#endif
