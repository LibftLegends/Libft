#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CardGame/card_game.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t populate(card_game_operation_buffer &owner, uint32_t value)
{
    card_game_operation record{};

    record.player_id = value;
    record.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(record));
    return (1);
}

static int32_t check_live(const card_game_operation_buffer &owner, uint32_t value)
{
    card_game_operation record{};

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._operations != ft_nullptr);
    FT_ASSERT_EQ(1U, owner._count);
    FT_ASSERT_EQ(FT_CARD_GAME_OPERATION_INITIAL_CAPACITY, owner._capacity);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(0U, &record));
    FT_ASSERT_EQ(value, record.player_id);
    return (1);
}

static int32_t check_empty(const card_game_operation_buffer &owner, uint8_t state)
{
    FT_ASSERT_EQ(state, owner._initialised_state);
    FT_ASSERT(owner._operations == ft_nullptr);
    FT_ASSERT_EQ(0U, owner._count);
    FT_ASSERT_EQ(0U, owner._capacity);
    return (1);
}

FT_TEST(test_card_game_operation_buffer_clear_fresh)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_size_fresh)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_get_fresh)
{
    card_game_operation_buffer owner;

    card_game_operation record{};
    record.player_id = 71U;
    record.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.player_id);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_append_fresh)
{
    card_game_operation_buffer owner;

    card_game_operation record{};
    record.player_id = 71U;
    record.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.player_id);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_append_host_intent_fresh)
{
    card_game_operation_buffer owner;

    card_game_host_intent intent{};
    intent.type_id = 1U;
    intent.version = 1U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_host_intent(intent);
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_destroy_fresh)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_clear_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_size_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_get_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    card_game_operation record{};
    record.player_id = 71U;
    record.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.player_id);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_append_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    card_game_operation record{};
    record.player_id = 71U;
    record.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(record);
        return ;
    }));
    FT_ASSERT_EQ(71U, record.player_id);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_append_host_intent_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    card_game_host_intent intent{};
    intent.type_id = 1U;
    intent.version = 1U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_host_intent(intent);
        return ;
    }));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_destroy_destroyed)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_duplicate_initialize)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._operations;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_reinitialize)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, populate(owner, 42U));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_fresh_source)
{
    card_game_operation_buffer source;
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._operations;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_self)
{
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = owner._operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_live(owner, 11U));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_destroyed_into_fresh)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_operation_buffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_destroyed_into_destroyed)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_destroyed_into_live)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_live_into_fresh)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_operation_buffer owner;
    const auto *storage = source._operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_live_into_destroyed)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto *storage = source._operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_move_live_into_live)
{
    card_game_operation_buffer source;

    FT_ASSERT_EQ(1, populate(source, 42U));
    card_game_operation_buffer owner;

    FT_ASSERT_EQ(1, populate(owner, 11U));
    const auto *storage = source._operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_live(owner, 42U));
    FT_ASSERT(owner._operations == storage);
    FT_ASSERT_EQ(1, check_empty(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_initialize_allocation_failure)
{
    card_game_operation_buffer owner;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = owner.initialize();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_operation) * FT_CARD_GAME_OPERATION_INITIAL_CAPACITY,
        controller.denied_size);
    FT_ASSERT_EQ(1, check_empty(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, populate(owner, 19U));
    FT_ASSERT_EQ(1, check_live(owner, 19U));
    return (1);
}

FT_TEST(test_card_game_operation_buffer_growth_allocation_failure)
{
    card_game_operation_buffer owner;
    card_game_operation operation{};
    test_cma_failure_controller controller;

    operation.type = CARD_GAME_OPERATION_HEALTH;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    int32_t status = owner.initialize();
    uint32_t index = 0U;
    while (status == FT_ERR_SUCCESS && index < FT_CARD_GAME_OPERATION_INITIAL_CAPACITY)
    {
        operation.player_id = index;
        status = owner.append(operation);
        ++index;
    }
    const auto *storage = owner._operations;
    int32_t growth = FT_ERR_INVALID_STATE;
    int32_t retry = FT_ERR_INVALID_STATE;
    int32_t read = FT_ERR_INVALID_STATE;
    ft_bool preserved = FT_FALSE;
    if (status == FT_ERR_SUCCESS)
    {
        operation.player_id = 901U;
        growth = owner.append(operation);
        if (owner._operations == storage && owner.size() == index
            && owner._capacity == index)
            preserved = FT_TRUE;
        retry = owner.append(operation);
        read = owner.get(index - 1U, &operation);
    }
    const int32_t release = owner.destroy();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, growth);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read);
    FT_ASSERT_EQ(index - 1U, operation.player_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, release);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(3U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_operation) * FT_CARD_GAME_OPERATION_INITIAL_CAPACITY * 2U,
        controller.denied_size);
    return (1);
}

#endif
