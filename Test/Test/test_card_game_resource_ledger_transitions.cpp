#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_resources.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t add_record(card_game_resource_ledger &owner, uint32_t key)
{
    uint32_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_pool(1U, key, 9U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_units(1U, key, 4U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock_units_until(1U, key, 2U, 4U));
    return (1);
}

static int32_t check_record(const card_game_resource_ledger &owner, uint32_t key)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    card_game_resource_pool pool{};
    card_game_resource_unit unit{};
    FT_ASSERT_EQ(1U, owner.pool_count());
    FT_ASSERT_EQ(1U, owner.unit_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_pool(1U, key, &pool));
    FT_ASSERT_EQ(9U, pool.maximum_amount);
    FT_ASSERT_EQ(4U, pool.current_amount);
    FT_ASSERT_EQ(2U, pool.locked_amount);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_unit(1U, &unit));
    FT_ASSERT_EQ(key, unit.resource_type_id);
    FT_ASSERT_EQ(4U, unit.amount);
    FT_ASSERT_EQ(2U, unit.locked_amount);
    FT_ASSERT_EQ(4U, unit.unlock_epoch);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_duplicate_initialize)
{
    card_game_resource_ledger owner;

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

FT_TEST(test_card_game_resource_ledger_destroy_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._pool_count);
    FT_ASSERT_EQ(0U, owner._unit_count);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_destroy_twice)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._pool_count);
    FT_ASSERT_EQ(0U, owner._unit_count);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_reinitialize_after_destroy)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.pool_count());
    FT_ASSERT_EQ(0U, owner.unit_count());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_self)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_fresh_source)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    card_game_resource_ledger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_live_into_fresh)
{
    card_game_resource_ledger owner;
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_live_into_live)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_live_into_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_destroyed_into_fresh)
{
    card_game_resource_ledger owner;
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._pool_count);
    FT_ASSERT_EQ(0U, owner._unit_count);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_destroyed_into_live)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._pool_count);
    FT_ASSERT_EQ(0U, owner._unit_count);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_move_destroyed_into_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._pool_count);
    FT_ASSERT_EQ(0U, source._unit_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._pool_count);
    FT_ASSERT_EQ(0U, owner._unit_count);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_reduce_maximum_below_balance)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_maximum(1U, 10U, 3U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_resource_ledger_zero_unlock_epoch)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t id = 0U;
    card_game_resource_pool pool{};
    card_game_resource_unit unit{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_pool(1U, 2U, 9U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_units(1U, 2U, 4U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.lock_units_until(1U, 2U, 2U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_pool(1U, 2U, &pool));
    FT_ASSERT_EQ(0U, pool.locked_amount);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_unit(id, &unit));
    FT_ASSERT_EQ(0U, unit.locked_amount);
    FT_ASSERT_EQ(0U, unit.unlock_epoch);
    FT_ASSERT_EQ(FT_FALSE, unit.locked);
    return (1);
}

#endif
