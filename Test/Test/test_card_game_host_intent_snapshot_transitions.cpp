#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CardGame/card_game.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t populate(card_game_host_intent_snapshot &owner, uint32_t value)
{
    card_game_host_intent_record record{};

    record.sequence = value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&record, 1U));
    return (1);
}

static int32_t check_live(const card_game_host_intent_snapshot &owner, uint32_t value)
{
    card_game_host_intent_record record{};

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._records != ft_nullptr);
    FT_ASSERT_EQ(1U, owner._count);
    FT_ASSERT_EQ(1U, owner._capacity);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_record(0U, &record));
    FT_ASSERT_EQ(value, record.sequence);
    return (1);
}

static int32_t check_empty(const card_game_host_intent_snapshot &owner, uint8_t state)
{
    FT_ASSERT_EQ(state, owner._initialised_state);
    FT_ASSERT(owner._records == ft_nullptr);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_get_count_fresh)
{
    card_game_host_intent_snapshot owner;

    uint32_t count = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_count(&count);
        return ;
    }));
    FT_ASSERT_EQ(71U, count);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_get_record_fresh)
{
    card_game_host_intent_snapshot owner;

    card_game_host_intent_record record{};
    record.sequence = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_record(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.sequence);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_destroy_fresh)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_get_count_destroyed)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    uint32_t count = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_count(&count);
        return ;
    }));
    FT_ASSERT_EQ(71U, count);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_get_record_destroyed)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    card_game_host_intent_record record{};
    record.sequence = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_record(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.sequence);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_destroy_destroyed)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_duplicate_initialize)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._records;
    card_game_host_intent_record record{};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(&record, 1U);
        return ;
    }));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_reinitialize)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, populate(owner, 42U));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_fresh_source)
{
    card_game_host_intent_snapshot source;
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._records;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_self)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_destroyed_into_fresh)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_destroyed_into_destroyed)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_destroyed_into_live)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_live_into_fresh)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_live_into_destroyed)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_move_live_into_live)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_fresh_source)
{
    card_game_host_intent_snapshot source;
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._records;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_self)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(owner._records == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_destroyed_into_fresh)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_destroyed_into_destroyed)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_destroyed_into_live)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_live_into_fresh)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records != storage);
    FT_ASSERT_EQ(1, check_live(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_live_into_destroyed)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records != storage);
    FT_ASSERT_EQ(1, check_live(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_live_into_live)
{
    card_game_host_intent_snapshot source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = source._records;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._records != storage);
    FT_ASSERT_EQ(1, check_live(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_null_records)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ft_nullptr, 1U));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_null_count)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 42U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_count(ft_nullptr));
    uint32_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_count(&count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_null_record)
{
    card_game_host_intent_snapshot owner;

    FT_ASSERT_EQ(1, populate(owner, 42U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_record(0U, ft_nullptr));
    uint32_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_count(&count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_past_end)
{
    card_game_host_intent_snapshot owner;
    card_game_host_intent_record record{};
    record.sequence = 82U;

    FT_ASSERT_EQ(1, populate(owner, 42U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_record(1U, &record));
    FT_ASSERT_EQ(82U, record.sequence);
    uint32_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_count(&count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_initialize_allocation_failure)
{
    card_game_host_intent_snapshot owner;
    test_cma_failure_controller controller;
    card_game_host_intent_record record{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = owner.initialize(&record, 1U);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_host_intent_record),
        controller.denied_size);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, populate(owner, 19U));
    FT_ASSERT_EQ(1, check_live(owner, 19U));
    return (1);
}

FT_TEST(test_card_game_host_intent_snapshot_copy_allocation_failure)
{
    card_game_host_intent_snapshot owner;
    test_cma_failure_controller controller;
    card_game_host_intent_record record{};
    card_game_host_intent_snapshot source;
    FT_ASSERT_EQ(1, populate(source, 42U));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t setup = owner.initialize(&record, 1U);
    const int32_t status = owner.initialize(source);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(1, check_live(source, 42U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(2U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_host_intent_record),
        controller.denied_size);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, populate(owner, 19U));
    FT_ASSERT_EQ(1, check_live(owner, 19U));
    return (1);
}

#endif
