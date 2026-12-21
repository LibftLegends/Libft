#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_usage_limits.hpp"

#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t add_record(card_game_usage_limit_ledger &owner, uint32_t key)
{
    uint32_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_limit(key, 1U, CARD_GAME_USAGE_TURN,
        1U, 3U, CARD_GAME_USAGE_ON_ATTEMPT, 0U, &id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.consume(id, 1U, 1U));
    return (1);
}

static int32_t check_record(const card_game_usage_limit_ledger &owner, uint32_t key)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    card_game_usage_limit limit{};
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &limit));
    FT_ASSERT_EQ(key, limit.key_id);
    FT_ASSERT_EQ(1U, limit.used_uses);
    FT_ASSERT_EQ(3U, limit.maximum_uses);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_duplicate_initialize)
{
    card_game_usage_limit_ledger owner;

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

FT_TEST(test_card_game_usage_limit_ledger_destroy_fresh)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_destroy_twice)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_reinitialize_after_destroy)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_self)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_fresh_source)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_live_into_fresh)
{
    card_game_usage_limit_ledger owner;
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    const auto *storage = source._limits;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT(owner._limits == storage);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_live_into_live)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    const auto *storage = source._limits;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT(owner._limits == storage);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_live_into_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    const auto *storage = source._limits;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT(owner._limits == storage);
    FT_ASSERT_EQ(1, check_record(owner, 20U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_destroyed_into_fresh)
{
    card_game_usage_limit_ledger owner;
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_destroyed_into_live)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_move_destroyed_into_destroyed)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_usage_limit_ledger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, add_record(source, 20U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT(source._limits == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_zero_consume)
{
    card_game_usage_limit_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, add_record(owner, 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.consume(1U, 0U, 1U));
    FT_ASSERT_EQ(1, check_record(owner, 10U));
    return (1);
}

FT_TEST(test_card_game_usage_limit_ledger_initialize_allocation_failure)
{
    card_game_usage_limit_ledger owner;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = owner.initialize();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(sizeof(card_game_usage_limit) * FT_CARD_GAME_MAX_USAGE_LIMITS,
        controller.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT(owner._limits == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

#endif
