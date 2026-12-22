#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_resolution_stack.hpp"

#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t populate(card_game_resolution_stack &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, CARD_GAME_RESOLUTION_FIFO,
        CARD_GAME_RESOLUTION_OPEN_DEFERRED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(11U, 1U, 3U, 101U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(12U, 2U, 3U, 102U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin_resolution());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(13U, 3U, 4U, 103U));
    return (1);
}

static int32_t check_batch(card_game_resolution_stack &owner)
{
    card_game_resolution_entry entry{};

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4U, owner._capacity);
    FT_ASSERT_EQ(CARD_GAME_RESOLUTION_FIFO, owner._order);
    FT_ASSERT_EQ(CARD_GAME_RESOLUTION_OPEN_DEFERRED, owner._admission);
    FT_ASSERT_EQ(FT_TRUE, owner.is_resolving());
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(1U, owner.deferred_size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.pop_next(&entry));
    FT_ASSERT_EQ(11U, entry.entry_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.pop_next(&entry));
    FT_ASSERT_EQ(12U, entry.entry_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.end_resolution());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin_resolution());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.pop_next(&entry));
    FT_ASSERT_EQ(13U, entry.entry_id);
    FT_ASSERT_EQ(103U, entry.argument_data);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_clear_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_clear_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_push_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push(1U, 1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_push_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push(1U, 1U, 1U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_begin_resolution_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.begin_resolution();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_begin_resolution_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.begin_resolution();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_end_resolution_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.end_resolution();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_end_resolution_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.end_resolution();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_pop_next_fresh)
{
    card_game_resolution_stack owner;

    card_game_resolution_entry entry{};
    entry.entry_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_next(&entry);
        return ;
    }));
    FT_ASSERT_EQ(71U, entry.entry_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_pop_next_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_resolution_entry entry{};
    entry.entry_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_next(&entry);
        return ;
    }));
    FT_ASSERT_EQ(71U, entry.entry_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_size_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_size_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_deferred_size_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.deferred_size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_deferred_size_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.deferred_size();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_is_resolving_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_resolving();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_is_resolving_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_resolving();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_duplicate_initialize)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(2U, CARD_GAME_RESOLUTION_LIFO,
            CARD_GAME_RESOLUTION_CLOSED);
        return ;
    }));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_destroy_fresh)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_destroy_twice)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_fresh_source)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_resolution_stack source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_destroyed_into_live)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_resolution_stack source;

    FT_ASSERT_EQ(1, populate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._entries == ft_nullptr);
    FT_ASSERT(source._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_destroyed_into_fresh)
{
    card_game_resolution_stack owner;

    card_game_resolution_stack source;

    FT_ASSERT_EQ(1, populate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._entries == ft_nullptr);
    FT_ASSERT(source._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_destroyed_into_destroyed)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_resolution_stack source;

    FT_ASSERT_EQ(1, populate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._entries == ft_nullptr);
    FT_ASSERT(source._deferred == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_self)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_move_replaces_active)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2U, CARD_GAME_RESOLUTION_LIFO,
        CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(90U, 1U, 1U, 0U));
    card_game_resolution_stack source;
    FT_ASSERT_EQ(1, populate(source));
    const auto *entries = source._entries;
    const auto *deferred = source._deferred;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner._entries == entries);
    FT_ASSERT(owner._deferred == deferred);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._entries == ft_nullptr);
    FT_ASSERT(source._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_zero_capacity)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(0U,
        CARD_GAME_RESOLUTION_FIFO, CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_excess_capacity)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(FT_CARD_GAME_MAX_RESOLUTION_ENTRIES + 1U,
        CARD_GAME_RESOLUTION_FIFO, CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_invalid_order)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(4U,
        static_cast<card_game_resolution_order>(5U), CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_invalid_admission)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(4U,
        CARD_GAME_RESOLUTION_FIFO, static_cast<card_game_resolution_admission>(5U)));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_entries_allocation_failure)
{
    card_game_resolution_stack owner;

    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = owner.initialize(4U, CARD_GAME_RESOLUTION_FIFO,
        CARD_GAME_RESOLUTION_OPEN_DEFERRED);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_resolution_entry) * 4U, controller.denied_size);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_deferred_allocation_failure)
{
    card_game_resolution_stack owner;

    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = owner.initialize(4U, CARD_GAME_RESOLUTION_FIFO,
        CARD_GAME_RESOLUTION_OPEN_DEFERRED);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(2U, controller.allocation_attempts);
    FT_ASSERT_EQ(sizeof(card_game_resolution_entry) * 4U, controller.denied_size);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(owner._entries == ft_nullptr);
    FT_ASSERT(owner._deferred == ft_nullptr);
    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_zero_entry)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2U, CARD_GAME_RESOLUTION_LIFO,
        CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.push(0U, 1U, 2U, 3U));
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(1U, 1U, 2U, 3U));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_invalid_effect)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2U, CARD_GAME_RESOLUTION_LIFO,
        CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.push(1U, UINT32_MAX, 2U, 3U));
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(1U, 1U, 2U, 3U));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_clear_deferred)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.clear());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(0U, owner.deferred_size());
    FT_ASSERT_EQ(FT_FALSE, owner.is_resolving());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(13U, 3U, 4U, 103U));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_begin_twice)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.begin_resolution());
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

FT_TEST(test_card_game_resolution_stack_end_before_begin)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2U, CARD_GAME_RESOLUTION_LIFO,
        CARD_GAME_RESOLUTION_CLOSED));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.end_resolution());
    FT_ASSERT_EQ(FT_FALSE, owner.is_resolving());
    return (1);
}

FT_TEST(test_card_game_resolution_stack_pop_null)
{
    card_game_resolution_stack owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.pop_next(ft_nullptr));
    FT_ASSERT_EQ(1, check_batch(owner));
    return (1);
}

#endif
