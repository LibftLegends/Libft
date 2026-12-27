#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/game_economy_table.hpp"
#include "../../Modules/Template/move.hpp"

template <typename Operation>
static int32_t run_price_lock_failure(Operation operation)
{
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = operation();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    return (result);
}

FT_TEST(test_game_price_definition_read_item_id_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t failed_value = run_price_lock_failure([&]()
    {
        return (price.get_item_id());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, price.get_error());
    FT_ASSERT_EQ(0, failed_value);
    FT_ASSERT_EQ(7, price.get_item_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_write_item_id_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t result = run_price_lock_failure([&]()
    {
        price.set_item_id(8);
        return (price.get_error());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(7, price.get_item_id());
    price.set_item_id(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    FT_ASSERT_EQ(8, price.get_item_id());
    return (1);
}

FT_TEST(test_game_price_definition_read_rarity_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t failed_value = run_price_lock_failure([&]()
    {
        return (price.get_rarity());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, price.get_error());
    FT_ASSERT_EQ(0, failed_value);
    FT_ASSERT_EQ(2, price.get_rarity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_write_rarity_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t result = run_price_lock_failure([&]()
    {
        price.set_rarity(3);
        return (price.get_error());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(2, price.get_rarity());
    price.set_rarity(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    FT_ASSERT_EQ(3, price.get_rarity());
    return (1);
}

FT_TEST(test_game_price_definition_read_base_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t failed_value = run_price_lock_failure([&]()
    {
        return (price.get_base_value());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, price.get_error());
    FT_ASSERT_EQ(0, failed_value);
    FT_ASSERT_EQ(60, price.get_base_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_write_base_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t result = run_price_lock_failure([&]()
    {
        price.set_base_value(61);
        return (price.get_error());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(60, price.get_base_value());
    price.set_base_value(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    FT_ASSERT_EQ(61, price.get_base_value());
    return (1);
}

FT_TEST(test_game_price_definition_read_minimum_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t failed_value = run_price_lock_failure([&]()
    {
        return (price.get_minimum_value());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, price.get_error());
    FT_ASSERT_EQ(0, failed_value);
    FT_ASSERT_EQ(42, price.get_minimum_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_write_minimum_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t result = run_price_lock_failure([&]()
    {
        price.set_minimum_value(43);
        return (price.get_error());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(42, price.get_minimum_value());
    price.set_minimum_value(43);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    FT_ASSERT_EQ(43, price.get_minimum_value());
    return (1);
}

FT_TEST(test_game_price_definition_read_maximum_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t failed_value = run_price_lock_failure([&]()
    {
        return (price.get_maximum_value());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, price.get_error());
    FT_ASSERT_EQ(0, failed_value);
    FT_ASSERT_EQ(99, price.get_maximum_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_write_maximum_value_lock)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    const int32_t result = run_price_lock_failure([&]()
    {
        price.set_maximum_value(100);
        return (price.get_error());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(99, price.get_maximum_value());
    price.set_maximum_value(100);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.get_error());
    FT_ASSERT_EQ(100, price.get_maximum_value());
    return (1);
}

FT_TEST(test_game_price_definition_copy_source_lock)
{
    game_price_definition price;
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(3, 1, 25, 10, 30));
    const int32_t result = run_price_lock_failure([&]()
    {
        return (destination.initialize(price));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, price._initialised_state);
    FT_ASSERT_EQ(7, price.get_item_id());
    FT_ASSERT_EQ(60, price.get_base_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(price));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, price._initialised_state);
    FT_ASSERT_EQ(7, destination.get_item_id());
    FT_ASSERT_EQ(60, destination.get_base_value());
    return (1);
}

FT_TEST(test_game_price_definition_move_source_lock)
{
    game_price_definition price;
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(3, 1, 25, 10, 30));
    const int32_t result = run_price_lock_failure([&]()
    {
        return (destination.move(price));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, price._initialised_state);
    FT_ASSERT_EQ(7, price.get_item_id());
    FT_ASSERT_EQ(60, price.get_base_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(price));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, price._initialised_state);
    FT_ASSERT_EQ(7, destination.get_item_id());
    FT_ASSERT_EQ(60, destination.get_base_value());
    return (1);
}

FT_TEST(test_game_price_definition_move_initialize_source_lock)
{
    game_price_definition price;
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(3, 1, 25, 10, 30));
    const int32_t result = run_price_lock_failure([&]()
    {
        return (destination.initialize(ft_move(price)));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, price._initialised_state);
    FT_ASSERT_EQ(7, price.get_item_id());
    FT_ASSERT_EQ(60, price.get_base_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(price)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, price._initialised_state);
    FT_ASSERT_EQ(7, destination.get_item_id());
    FT_ASSERT_EQ(60, destination.get_base_value());
    return (1);
}

FT_TEST(test_game_price_definition_register_source_lock)
{
    game_price_definition price;
    game_economy_table table;
    game_price_definition output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    const int32_t result = run_price_lock_failure([&]()
    {
        return (table.register_price_definition(price));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0U, table.get_price_definitions().size());
    FT_ASSERT_EQ(7, price.get_item_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.register_price_definition(price));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.fetch_price_definition(7, output));
    FT_ASSERT_EQ(60, output.get_base_value());
    return (1);
}
