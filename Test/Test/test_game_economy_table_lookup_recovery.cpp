#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/game_economy_table.hpp"

enum lookup_failure
{
    MISSING_RECORD,
    TABLE_LOCK,
    MAP_LOCK,
    RECORD_LOCK,
    OUTPUT_LOCK
};

template <typename Record, typename Fetch>
static int32_t check_lookup_failure(game_economy_table &owner,
    ft_map<int32_t, Record> &records, Record &output, lookup_failure failure,
    Fetch fetch)
{
    auto *entry = records.find(7);
    FT_ASSERT(entry != records.end());
    if (failure == TABLE_LOCK)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    if (failure == MAP_LOCK)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, records.enable_thread_safety());
    if (failure == RECORD_LOCK)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, entry->value.enable_thread_safety());
    if (failure == OUTPUT_LOCK || failure == MISSING_RECORD)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const auto *mutex = output._mutex;
    if (failure == MISSING_RECORD)
    {
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND, fetch(8));
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    }
    else
    {
        const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
            FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t result = fetch(7);
        pt_recursive_mutex_lock_override_error_code.store(previous);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT_EQ(1U, records.size());
    return (1);
}

static int32_t check_vendor_profile_retry(lookup_failure failure)
{
    game_economy_table owner;
    game_vendor_profile source;
    game_vendor_profile output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.25, 0.75, 0.125));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 1.5, 0.5, 0.25));
    FT_ASSERT_EQ(1, check_lookup_failure(owner, owner.get_vendor_profiles(),
        output, failure, [&](int32_t key)
    {
        return (owner.fetch_vendor_profile(key, output));
    }));
    FT_ASSERT_EQ(3, output.get_vendor_id());
    FT_ASSERT_DOUBLE_EQ(1.5, output.get_buy_markup());
    FT_ASSERT_DOUBLE_EQ(0.5, output.get_sell_multiplier());
    FT_ASSERT_DOUBLE_EQ(0.25, output.get_tax_rate());
    const auto *mutex = output._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_vendor_profile(7, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_vendor_id());
    FT_ASSERT_DOUBLE_EQ(1.25, output.get_buy_markup());
    FT_ASSERT_DOUBLE_EQ(0.75, output.get_sell_multiplier());
    FT_ASSERT_DOUBLE_EQ(0.125, output.get_tax_rate());
    return (1);
}

FT_TEST(test_game_economy_vendor_profile_retry_missing_record)
{
    FT_ASSERT_EQ(1, check_vendor_profile_retry(MISSING_RECORD));
    return (1);
}

FT_TEST(test_game_economy_vendor_profile_retry_table_lock)
{
    FT_ASSERT_EQ(1, check_vendor_profile_retry(TABLE_LOCK));
    return (1);
}

FT_TEST(test_game_economy_vendor_profile_retry_map_lock)
{
    FT_ASSERT_EQ(1, check_vendor_profile_retry(MAP_LOCK));
    return (1);
}

FT_TEST(test_game_economy_vendor_profile_retry_record_lock)
{
    FT_ASSERT_EQ(1, check_vendor_profile_retry(RECORD_LOCK));
    return (1);
}

static int32_t check_currency_rate_retry(lookup_failure failure)
{
    game_economy_table owner;
    game_currency_rate source;
    game_currency_rate output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.5, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 0.25, 2));
    FT_ASSERT_EQ(1, check_lookup_failure(owner, owner.get_currency_rates(),
        output, failure, [&](int32_t key)
    {
        return (owner.fetch_currency_rate(key, output));
    }));
    FT_ASSERT_EQ(3, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(0.25, output.get_rate_to_base());
    FT_ASSERT_EQ(2, output.get_display_precision());
    const auto *mutex = output._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_currency_rate(7, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(1.5, output.get_rate_to_base());
    FT_ASSERT_EQ(3, output.get_display_precision());
    return (1);
}

FT_TEST(test_game_economy_currency_rate_retry_missing_record)
{
    FT_ASSERT_EQ(1, check_currency_rate_retry(MISSING_RECORD));
    return (1);
}

FT_TEST(test_game_economy_currency_rate_retry_table_lock)
{
    FT_ASSERT_EQ(1, check_currency_rate_retry(TABLE_LOCK));
    return (1);
}

FT_TEST(test_game_economy_currency_rate_retry_map_lock)
{
    FT_ASSERT_EQ(1, check_currency_rate_retry(MAP_LOCK));
    return (1);
}

FT_TEST(test_game_economy_currency_rate_retry_record_lock)
{
    FT_ASSERT_EQ(1, check_currency_rate_retry(RECORD_LOCK));
    return (1);
}

static int32_t check_price_definition_retry(lookup_failure failure)
{
    game_economy_table owner;
    game_price_definition source;
    game_price_definition output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 1, 25, 10, 30));
    FT_ASSERT_EQ(1, check_lookup_failure(owner, owner.get_price_definitions(),
        output, failure, [&](int32_t key)
    {
        return (owner.fetch_price_definition(key, output));
    }));
    FT_ASSERT_EQ(3, output.get_item_id());
    FT_ASSERT_EQ(1, output.get_rarity());
    FT_ASSERT_EQ(25, output.get_base_value());
    FT_ASSERT_EQ(10, output.get_minimum_value());
    FT_ASSERT_EQ(30, output.get_maximum_value());
    const auto *mutex = output._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_price_definition(7, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_item_id());
    FT_ASSERT_EQ(2, output.get_rarity());
    FT_ASSERT_EQ(60, output.get_base_value());
    FT_ASSERT_EQ(42, output.get_minimum_value());
    FT_ASSERT_EQ(99, output.get_maximum_value());
    return (1);
}

FT_TEST(test_game_economy_price_definition_retry_missing_record)
{
    FT_ASSERT_EQ(1, check_price_definition_retry(MISSING_RECORD));
    return (1);
}

FT_TEST(test_game_economy_price_definition_retry_table_lock)
{
    FT_ASSERT_EQ(1, check_price_definition_retry(TABLE_LOCK));
    return (1);
}

FT_TEST(test_game_economy_price_definition_retry_map_lock)
{
    FT_ASSERT_EQ(1, check_price_definition_retry(MAP_LOCK));
    return (1);
}

FT_TEST(test_game_economy_price_definition_retry_record_lock)
{
    FT_ASSERT_EQ(1, check_price_definition_retry(RECORD_LOCK));
    return (1);
}

FT_TEST(test_game_economy_price_definition_retry_output_lock)
{
    FT_ASSERT_EQ(1, check_price_definition_retry(OUTPUT_LOCK));
    return (1);
}

static int32_t check_rarity_band_retry(lookup_failure failure)
{
    game_economy_table owner;
    game_rarity_band source;
    game_rarity_band output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.25));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 0.5));
    FT_ASSERT_EQ(1, check_lookup_failure(owner, owner.get_rarity_bands(),
        output, failure, [&](int32_t key)
    {
        return (owner.fetch_rarity_band(key, output));
    }));
    FT_ASSERT_EQ(3, output.get_rarity());
    FT_ASSERT_DOUBLE_EQ(0.5, output.get_value_multiplier());
    const auto *mutex = output._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_rarity_band(7, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_rarity());
    FT_ASSERT_DOUBLE_EQ(1.25, output.get_value_multiplier());
    return (1);
}

FT_TEST(test_game_economy_rarity_band_retry_missing_record)
{
    FT_ASSERT_EQ(1, check_rarity_band_retry(MISSING_RECORD));
    return (1);
}

FT_TEST(test_game_economy_rarity_band_retry_table_lock)
{
    FT_ASSERT_EQ(1, check_rarity_band_retry(TABLE_LOCK));
    return (1);
}

FT_TEST(test_game_economy_rarity_band_retry_map_lock)
{
    FT_ASSERT_EQ(1, check_rarity_band_retry(MAP_LOCK));
    return (1);
}

FT_TEST(test_game_economy_rarity_band_retry_record_lock)
{
    FT_ASSERT_EQ(1, check_rarity_band_retry(RECORD_LOCK));
    return (1);
}

FT_TEST(test_game_economy_rarity_band_retry_output_lock)
{
    FT_ASSERT_EQ(1, check_rarity_band_retry(OUTPUT_LOCK));
    return (1);
}

FT_TEST(test_game_economy_vendor_profile_reuse_output)
{
    game_economy_table owner;
    game_vendor_profile source;
    game_vendor_profile output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.25, 0.75, 0.125));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 1.5, 0.5, 0.25));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const auto *mutex = output._mutex;
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_vendor_profile(7, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_vendor_id());
    FT_ASSERT_DOUBLE_EQ(1.25, output.get_buy_markup());
    FT_ASSERT_DOUBLE_EQ(0.75, output.get_sell_multiplier());
    FT_ASSERT_DOUBLE_EQ(0.125, output.get_tax_rate());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_vendor_profile(3, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(3, output.get_vendor_id());
    FT_ASSERT_DOUBLE_EQ(1.5, output.get_buy_markup());
    FT_ASSERT_DOUBLE_EQ(0.5, output.get_sell_multiplier());
    FT_ASSERT_DOUBLE_EQ(0.25, output.get_tax_rate());
    return (1);
}

FT_TEST(test_game_economy_currency_rate_reuse_output)
{
    game_economy_table owner;
    game_currency_rate source;
    game_currency_rate output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.5, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 0.25, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const auto *mutex = output._mutex;
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_currency_rate(7, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(1.5, output.get_rate_to_base());
    FT_ASSERT_EQ(3, output.get_display_precision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_currency_rate(3, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(3, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(0.25, output.get_rate_to_base());
    FT_ASSERT_EQ(2, output.get_display_precision());
    return (1);
}

FT_TEST(test_game_economy_price_definition_reuse_output)
{
    game_economy_table owner;
    game_price_definition source;
    game_price_definition output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 2, 60, 42, 99));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 1, 25, 10, 30));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const auto *mutex = output._mutex;
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_price_definition(7, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_item_id());
    FT_ASSERT_EQ(2, output.get_rarity());
    FT_ASSERT_EQ(60, output.get_base_value());
    FT_ASSERT_EQ(42, output.get_minimum_value());
    FT_ASSERT_EQ(99, output.get_maximum_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_price_definition(3, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(3, output.get_item_id());
    FT_ASSERT_EQ(1, output.get_rarity());
    FT_ASSERT_EQ(25, output.get_base_value());
    FT_ASSERT_EQ(10, output.get_minimum_value());
    FT_ASSERT_EQ(30, output.get_maximum_value());
    return (1);
}

FT_TEST(test_game_economy_rarity_band_reuse_output)
{
    game_economy_table owner;
    game_rarity_band source;
    game_rarity_band output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7, 1.25));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(3, 0.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const auto *mutex = output._mutex;
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_rarity_band(7, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(7, output.get_rarity());
    FT_ASSERT_DOUBLE_EQ(1.25, output.get_value_multiplier());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_rarity_band(3, output));
    FT_ASSERT(mutex == output._mutex);
    FT_ASSERT_EQ(3, output.get_rarity());
    FT_ASSERT_DOUBLE_EQ(0.5, output.get_value_multiplier());
    return (1);
}
