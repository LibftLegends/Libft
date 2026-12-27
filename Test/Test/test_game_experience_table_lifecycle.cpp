#include "../test_internal.hpp"

#include "../../Modules/Game/game_experience_table.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_game_experience_table_thread_safe_lifecycle)
{
    game_experience_table table;
    const int32_t levels[] = {10, 30, 60};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(0, table.get_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.set_levels(levels, 3));
    FT_ASSERT_EQ(3, table.get_count());
    FT_ASSERT_EQ(10, table.get_value(0));
    FT_ASSERT_EQ(30, table.get_value(1));
    FT_ASSERT_EQ(60, table.get_value(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.resize(5));
    FT_ASSERT_EQ(5, table.get_count());
    table.set_value(3, 110);
    table.set_value(4, 170);
    FT_ASSERT_EQ(110, table.get_value(3));
    FT_ASSERT_EQ(170, table.get_value(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.enable_thread_safety());
    FT_ASSERT(table.is_thread_safe() == FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.destroy());
    return (1);
}

FT_TEST(test_game_experience_table_busy_move_is_retryable)
{
    game_experience_table source;
    game_experience_table destination;
    const int32_t source_levels[] = {10, 30, 20};
    const int32_t destination_levels[] = {25, 50};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, source.set_levels(source_levels, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_levels(destination_levels, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._mutex->lock());
    const int32_t move_status = destination.move(source);
    const ft_bool kept_lock = source._mutex != ft_nullptr;
    if (kept_lock)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source._mutex->unlock());
    FT_ASSERT_EQ(FT_TRUE, kept_lock);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, move_status);

    FT_ASSERT_EQ(25, destination.get_value(0));
    FT_ASSERT_EQ(30, source.get_value(1));
    FT_ASSERT_EQ(20, source.check_for_error());
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(20, destination.check_for_error());
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, destination.get_error());
    FT_ASSERT_EQ(FT_FALSE, destination.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_game_experience_table_busy_destroy_is_retryable)
{
    game_experience_table source;
    const int32_t levels[] = {10, 30, 20};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, source.set_levels(levels, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._mutex->lock());
    const int32_t result = source.destroy();
    if (source._mutex != ft_nullptr)
        (void)source._mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(30, source.get_value(1));
    FT_ASSERT_EQ(20, source.check_for_error());
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
