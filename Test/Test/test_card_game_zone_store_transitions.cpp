#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_zone_store.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t populate(card_game_zone_store &owner, uint32_t id)
{
    const card_game_zone_entry first{id + 1U, 101U};
    const card_game_zone_entry second{id + 2U, 102U};
    const card_game_zone_store_definition definition{id, 4U, 1U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_zone(definition));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert_bottom(0U, id, first, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert_top(0U, id, second, 0U));
    return (1);
}

static int32_t check_zone(const card_game_zone_store &owner, uint32_t id)
{
    card_game_zone_entry entry{};

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    card_game_zone_store_definition definition{};
    FT_ASSERT_EQ(1U, owner._definition_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_zone(id, &definition));
    FT_ASSERT_EQ(id, definition.zone_id);
    FT_ASSERT_EQ(4U, definition.capacity);
    FT_ASSERT_EQ(1U, definition.allowed_card_type_mask);
    FT_ASSERT_EQ(FT_TRUE, definition.owner_scoped);
    FT_ASSERT_EQ(2U, owner.size(0U, id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.inspect(0U, id, 0U, &entry));
    FT_ASSERT_EQ(id + 2U, entry.instance_id);
    FT_ASSERT_EQ(102U, entry.card_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.inspect(0U, id, 1U, &entry));
    FT_ASSERT_EQ(id + 1U, entry.instance_id);
    FT_ASSERT_EQ(101U, entry.card_id);
    return (1);
}

FT_TEST(test_card_game_zone_store_duplicate_initialize)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_destroy_fresh)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_destroy_twice)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_reinitialize_after_destroy)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_self)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_fresh_source)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_zone_store source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_live_into_fresh)
{
    card_game_zone_store owner;
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_live_into_live)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_live_into_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(1, check_zone(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_zone_store_move_destroyed_into_fresh)
{
    card_game_zone_store owner;
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_move_destroyed_into_live)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_move_destroyed_into_destroyed)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_zone_store source;
    FT_ASSERT_EQ(1, populate(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._definition_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._definition_count);
    return (1);
}

FT_TEST(test_card_game_zone_store_read_registered_definition)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_same_zone_move_keeps_order)
{
    card_game_zone_store owner;

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.move_instance(0U, 10U, 10U, 11U, 0U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_zone_store_missing_definition_preserves_output)
{
    card_game_zone_store owner;
    card_game_zone_store_definition definition{99U, 8U, 5U, FT_FALSE};

    FT_ASSERT_EQ(1, populate(owner, 10U));
    FT_ASSERT_EQ(1, check_zone(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_zone(18U, &definition));
    FT_ASSERT_EQ(99U, definition.zone_id);
    FT_ASSERT_EQ(8U, definition.capacity);
    FT_ASSERT_EQ(5U, definition.allowed_card_type_mask);
    FT_ASSERT_EQ(FT_FALSE, definition.owner_scoped);
    return (1);
}

#endif
