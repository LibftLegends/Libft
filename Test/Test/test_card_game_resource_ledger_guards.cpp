#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_resources.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_resource_ledger_get_snapshot_fresh)
{
    card_game_resource_ledger owner;

    card_game_resource_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_get_snapshot_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_resource_snapshot snapshot{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_snapshot(&snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_apply_snapshot_fresh)
{
    card_game_resource_ledger owner;

    card_game_resource_snapshot snapshot{};
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_apply_snapshot_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_resource_snapshot snapshot{};
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.apply_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_matches_snapshot_fresh)
{
    card_game_resource_ledger owner;

    card_game_resource_snapshot snapshot{};
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_matches_snapshot_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_resource_snapshot snapshot{};
    card_game_resource_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(&snapshot));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.matches_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_resource_ledger::release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_append_state_hash_fresh)
{
    card_game_resource_ledger owner;

    uint64_t hash{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_state_hash(hash);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_append_state_hash_destroyed)
{
    card_game_resource_ledger owner;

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

FT_TEST(test_card_game_resource_ledger_register_pool_fresh)
{
    card_game_resource_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_pool(1U, 2U, 10U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_register_pool_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_pool(1U, 2U, 10U, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_get_pool_fresh)
{
    card_game_resource_ledger owner;

    card_game_resource_pool pool{};
    pool.pool_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_pool(1U, 2U, &pool);
        return ;
    }));
    FT_ASSERT_EQ(79U, pool.pool_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_get_pool_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_resource_pool pool{};
    pool.pool_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_pool(1U, 2U, &pool);
        return ;
    }));
    FT_ASSERT_EQ(79U, pool.pool_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_get_unit_fresh)
{
    card_game_resource_ledger owner;

    card_game_resource_unit unit{};
    unit.unit_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_unit(1U, &unit);
        return ;
    }));
    FT_ASSERT_EQ(79U, unit.unit_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_get_unit_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_resource_unit unit{};
    unit.unit_id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_unit(1U, &unit);
        return ;
    }));
    FT_ASSERT_EQ(79U, unit.unit_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_set_maximum_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_maximum(1U, 2U, 8U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_set_maximum_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_maximum(1U, 2U, 8U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_add_units_fresh)
{
    card_game_resource_ledger owner;

    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_add_units_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint32_t id{};
    id = 79U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id);
        return ;
    }));
    FT_ASSERT_EQ(79U, id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_lock_units_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock_units(1U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_lock_units_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock_units(1U, 2U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_lock_units_until_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock_units_until(1U, 2U, 1U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_lock_units_until_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock_units_until(1U, 2U, 1U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_refresh_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.refresh(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_refresh_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.refresh(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_create_payment_plan_fresh)
{
    card_game_resource_ledger owner;

    card_game_payment_plan payment{};
    payment.count = 79U;
    const card_game_resource_requirement requirement{2U, 1U, 0U, 0U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_payment_plan(1U, requirement, &payment);
        return ;
    }));
    FT_ASSERT_EQ(79U, payment.count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_create_payment_plan_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_payment_plan payment{};
    payment.count = 79U;
    const card_game_resource_requirement requirement{2U, 1U, 0U, 0U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_payment_plan(1U, requirement, &payment);
        return ;
    }));
    FT_ASSERT_EQ(79U, payment.count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_spend_fresh)
{
    card_game_resource_ledger owner;

    card_game_payment_plan payment{};
    const card_game_resource_requirement requirement{2U, 1U, 0U, 0U};
    card_game_resource_ledger source;
    uint32_t id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_pool(1U, 2U, 10U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_payment_plan(1U, requirement, &payment));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.spend(payment);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_spend_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_payment_plan payment{};
    const card_game_resource_requirement requirement{2U, 1U, 0U, 0U};
    card_game_resource_ledger source;
    uint32_t id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_pool(1U, 2U, 10U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_payment_plan(1U, requirement, &payment));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.spend(payment);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_create_cost_plan_fresh)
{
    card_game_resource_ledger owner;

    card_game_cost_plan plan{};
    plan.component_count = 79U;
    card_game_cost cost{};
    cost.component_count = 1U;
    cost.components[0] = {2U, 1U, 0U, 0U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_cost_plan(1U, cost, 0U, &plan);
        return ;
    }));
    FT_ASSERT_EQ(79U, plan.component_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_create_cost_plan_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_cost_plan plan{};
    plan.component_count = 79U;
    card_game_cost cost{};
    cost.component_count = 1U;
    cost.components[0] = {2U, 1U, 0U, 0U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_cost_plan(1U, cost, 0U, &plan);
        return ;
    }));
    FT_ASSERT_EQ(79U, plan.component_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_spend_cost_fresh)
{
    card_game_resource_ledger owner;

    card_game_cost_plan plan{};
    card_game_cost cost{};
    cost.component_count = 1U;
    cost.components[0] = {2U, 1U, 0U, 0U};
    card_game_resource_ledger source;
    uint32_t id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_pool(1U, 2U, 10U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_cost_plan(1U, cost, 0U, &plan));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.spend_cost(plan);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_spend_cost_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    card_game_cost_plan plan{};
    card_game_cost cost{};
    cost.component_count = 1U;
    cost.components[0] = {2U, 1U, 0U, 0U};
    card_game_resource_ledger source;
    uint32_t id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_pool(1U, 2U, 10U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_units(1U, 2U, 3U, 0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_cost_plan(1U, cost, 0U, &plan));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.spend_cost(plan);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_pool_count_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pool_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_pool_count_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pool_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_unit_count_fresh)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unit_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_resource_ledger_unit_count_destroyed)
{
    card_game_resource_ledger owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unit_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

#endif
