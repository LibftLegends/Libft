#include "test_card_game_engine_guard_fixture.hpp"

static ft_bool guard_predicate(uint32_t, uint32_t, uint32_t,
    void *user_data) noexcept
{
    *static_cast<uint32_t *>(user_data) += 1U;
    return (FT_TRUE);
}

static int32_t check_register_usage_limit(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_usage_limit(
        7U, 9U, CARD_GAME_USAGE_MATCH, 0U, 2U,
        CARD_GAME_USAGE_ON_ATTEMPT, 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_usage_limit_uninitialised)
{
    return (check_register_usage_limit(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_usage_limit_destroyed)
{
    return (check_register_usage_limit(FT_TRUE));
}

static int32_t check_get_usage_limit(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_usage_limit limit{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    limit.limit_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_usage_limit(1U, &limit);
        return ;
    }));
    FT_ASSERT_EQ(99U, limit.limit_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_usage_limit_uninitialised)
{
    return (check_get_usage_limit(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_usage_limit_destroyed)
{
    return (check_get_usage_limit(FT_TRUE));
}

static int32_t check_consume_usage_limit(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.consume_usage_limit(1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_consume_usage_limit_uninitialised)
{
    return (check_consume_usage_limit(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_consume_usage_limit_destroyed)
{
    return (check_consume_usage_limit(FT_TRUE));
}

static int32_t check_reset_usage_limits(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.reset_usage_limits(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_reset_usage_limits_uninitialised)
{
    return (check_reset_usage_limits(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_reset_usage_limits_destroyed)
{
    return (check_reset_usage_limits(FT_TRUE));
}

static int32_t check_register_resource_pool(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_resource_pool(0U, 7U, 10U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_resource_pool_uninitialised)
{
    return (check_register_resource_pool(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_resource_pool_destroyed)
{
    return (check_register_resource_pool(FT_TRUE));
}

static int32_t check_add_resource_units(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.add_resource_units(
        0U, 7U, 2U, 0U, 0U, FT_FALSE, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_add_resource_units_uninitialised)
{
    return (check_add_resource_units(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_add_resource_units_destroyed)
{
    return (check_add_resource_units(FT_TRUE));
}

static int32_t check_get_resource_pool(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_resource_pool pool{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    pool.pool_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_resource_pool(0U, 7U, &pool);
        return ;
    }));
    FT_ASSERT_EQ(99U, pool.pool_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_resource_pool_uninitialised)
{
    return (check_get_resource_pool(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_resource_pool_destroyed)
{
    return (check_get_resource_pool(FT_TRUE));
}

static int32_t check_lock_resource_units(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.lock_resource_units(0U, 7U, 1U, 5U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_lock_resource_units_uninitialised)
{
    return (check_lock_resource_units(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_lock_resource_units_destroyed)
{
    return (check_lock_resource_units(FT_TRUE));
}

static int32_t check_create_resource_payment_plan(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_payment_plan payment{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    payment.count = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.create_resource_payment_plan(
        0U, {7U, 1U, 0U, 0U}, &payment);
        return ;
    }));
    FT_ASSERT_EQ(99U, payment.count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_create_resource_payment_plan_uninitialised)
{
    return (check_create_resource_payment_plan(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_create_resource_payment_plan_destroyed)
{
    return (check_create_resource_payment_plan(FT_TRUE));
}

static int32_t check_spend_resource_payment(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_engine source;
    uint32_t pool_id = 0U;
    uint32_t unit_id = 0U;
    card_game_payment_plan payment{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_resource_pool(0U, 7U, 10U, &pool_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_resource_units(0U, 7U, 2U,
        0U, 0U, FT_FALSE, &unit_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_resource_payment_plan(0U,
        {7U, 1U, 0U, 0U}, &payment));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.spend_resource_payment(payment);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_spend_resource_payment_uninitialised)
{
    return (check_spend_resource_payment(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_spend_resource_payment_destroyed)
{
    return (check_spend_resource_payment(FT_TRUE));
}

static int32_t check_create_resource_cost_plan(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_cost_plan plan{};
    card_game_cost cost{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    plan.component_count = 99U;
    cost.component_count = 1U;
    cost.components[0] = {7U, 1U, 0U, 0U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.create_resource_cost_plan(0U, cost, 0U, &plan);
        return ;
    }));
    FT_ASSERT_EQ(99U, plan.component_count);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_create_resource_cost_plan_uninitialised)
{
    return (check_create_resource_cost_plan(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_create_resource_cost_plan_destroyed)
{
    return (check_create_resource_cost_plan(FT_TRUE));
}

static int32_t check_spend_resource_cost(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_cost cost{};
    card_game_engine source;
    uint32_t pool_id = 0U;
    uint32_t unit_id = 0U;
    card_game_cost_plan plan{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    cost.component_count = 1U;
    cost.components[0] = {7U, 1U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_resource_pool(0U, 7U, 10U, &pool_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_resource_units(0U, 7U, 2U,
        0U, 0U, FT_FALSE, &unit_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create_resource_cost_plan(0U, cost, 0U, &plan));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.spend_resource_cost(plan);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_spend_resource_cost_uninitialised)
{
    return (check_spend_resource_cost(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_spend_resource_cost_destroyed)
{
    return (check_spend_resource_cost(FT_TRUE));
}

static int32_t check_register_allowance_predicate(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_allowance_predicate(
        7U, guard_predicate, &calls);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_allowance_predicate_uninitialised)
{
    return (check_register_allowance_predicate(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_allowance_predicate_destroyed)
{
    return (check_register_allowance_predicate(FT_TRUE));
}

static int32_t check_grant_action_allowance(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.grant_action_allowance(
        0U, 7U, 1U, 2U, 10U, 1U, 1U, 7U, 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_grant_action_allowance_uninitialised)
{
    return (check_grant_action_allowance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_grant_action_allowance_destroyed)
{
    return (check_grant_action_allowance(FT_TRUE));
}

static int32_t check_consume_action_allowance(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.consume_action_allowance(0U, 7U, 1U, 2U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_consume_action_allowance_uninitialised)
{
    return (check_consume_action_allowance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_consume_action_allowance_destroyed)
{
    return (check_consume_action_allowance(FT_TRUE));
}
