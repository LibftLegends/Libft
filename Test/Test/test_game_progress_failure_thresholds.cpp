#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_progress_tracker.hpp"
#include "../../Modules/Game/game_reputation.hpp"
#include "../../Modules/Game/game_experience_table.hpp"

template <typename Grow>
static int32_t check_level_growth(Grow grow, int32_t expected_last)
{
    test_cma_failure_controller controller;
    game_experience_table table;
    const int32_t levels[] = {10, 20, 40};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    // The reallocation hook only sees memory originally allocated by this backend.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t seeded = table.set_levels(levels, 3);
    const int32_t *buffer = table._levels;
    const ft_size_t before = controller.reallocation_attempts;
    const int32_t armed = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_REALLOCATE);
    const int32_t result = grow(table);
    const ft_size_t denied = controller.denied_size;
    const ft_size_t attempts = controller.reallocation_attempts - before;
    const ft_bool unchanged = buffer == table._levels && table._invalid_pairs == 0
        && table.get_count() == 3 && table.get_value(0) == 10
        && table.get_value(1) == 20 && table.get_value(2) == 40
        && table.get_level(23) == 2;
    const int32_t retry = grow(table);
    const int32_t count = table.get_count();
    const int32_t last = table.get_value(5);
    const int32_t destroyed = table.destroy();
    const ft_size_t live = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seeded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1U, attempts);
    FT_ASSERT_EQ(6U * sizeof(int32_t), denied);
    FT_ASSERT_EQ(FT_TRUE, unchanged);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(6, count);
    if (expected_last < 0)
        FT_ASSERT(last > 10);
    else
        FT_ASSERT_EQ(expected_last, last);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

// GAME-PRE-136
FT_TEST(test_game_progress_failure_resize)
{
    FT_ASSERT_EQ(1, check_level_growth([](game_experience_table &table)
    {
        return (table.resize(6));
    }, 0));
    return (1);
}

// GAME-PRE-137
FT_TEST(test_game_progress_failure_set_levels)
{
    FT_ASSERT_EQ(1, check_level_growth([](game_experience_table &table)
    {
        const int32_t larger[] = {5, 15, 25, 35, 45, 55};

        return (table.set_levels(larger, 6));
    }, 55));
    return (1);
}

// GAME-PRE-138
FT_TEST(test_game_progress_failure_generate_levels_total)
{
    FT_ASSERT_EQ(1, check_level_growth([](game_experience_table &table)
    {
        return (table.generate_levels_total(6, 10, 1.5));
    }, -1));
    return (1);
}

// GAME-PRE-139
FT_TEST(test_game_progress_failure_generate_levels_scaled)
{
    FT_ASSERT_EQ(1, check_level_growth([](game_experience_table &table)
    {
        return (table.generate_levels_scaled(6, 10, 1.5));
    }, -1));
    return (1);
}

// GAME-PRE-142
FT_TEST(test_game_progress_failure_experience_destroy_lock)
{
    game_experience_table table;
    const int32_t levels[] = {11, 33, 99};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.set_levels(levels, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.enable_thread_safety());
    const int32_t *buffer = table._levels;
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = table.destroy();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, table._initialised_state);
    FT_ASSERT_EQ(buffer, table._levels);
    FT_ASSERT_EQ(99, table.get_value(2));
    FT_ASSERT_EQ(FT_TRUE, table.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, table._initialised_state);
    FT_ASSERT(table._levels == ft_nullptr);
    return (1);
}
