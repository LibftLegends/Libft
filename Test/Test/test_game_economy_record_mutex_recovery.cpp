#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_economy_table.hpp"
#include "../../Modules/Template/move.hpp"

enum record_operation
{
    DISABLE_MUTEX,
    DESTROY_RECORD,
    MOVE_RECORD,
    MOVE_INITIALIZE_RECORD,
    COPY_RECORD
};

template <typename Record>
static int32_t run_record_operation(Record &source, Record &destination,
    record_operation operation)
{
    if (operation == DISABLE_MUTEX)
        return (source.disable_thread_safety());
    if (operation == DESTROY_RECORD)
        return (source.destroy());
    if (operation == MOVE_RECORD)
        return (destination.move(source));
    if (operation == MOVE_INITIALIZE_RECORD)
        return (destination.initialize(ft_move(source)));
    return (destination.initialize(source));
}

template <typename Record>
static int32_t check_busy_record(record_operation operation)
{
    Record source;
    Record destination;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock(&acquired));
    FT_ASSERT_EQ(FT_TRUE, acquired);
    const auto *mutex = source._mutex;
    const int32_t result = run_record_operation(source, destination, operation);
    const ft_bool retained = source._mutex == mutex
        && source._initialised_state == FT_CLASS_STATE_INITIALISED;
    if (retained)
        source.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_record_operation(source, destination, operation));
    FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
    if (operation == DISABLE_MUTEX)
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    else
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    return (1);
}

template <typename Record>
static int32_t check_record_read_retry(record_operation operation)
{
    Record source;
    Record destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *mutex = source._mutex;
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = run_record_operation(source, destination, operation);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex == source._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_record_operation(source, destination, operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_thread_safe());
    if (operation == COPY_RECORD)
        FT_ASSERT(mutex == source._mutex);
    else
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

template <typename Record>
static int32_t check_record_sibling(ft_bool active)
{
    Record source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    Record::set_error(FT_ERR_FULL);
    {
        Record sibling;

        if (active)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.initialize());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.enable_thread_safety());
            Record::set_error(FT_ERR_FULL);
        }
        FT_ASSERT_EQ(FT_ERR_FULL, source.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_FULL, source.get_error());
    return (1);
}

FT_TEST(test_game_vendor_profile_busy_disable_mutex)
{
    FT_ASSERT_EQ(1, check_busy_record<game_vendor_profile>(DISABLE_MUTEX));
    return (1);
}

FT_TEST(test_game_vendor_profile_busy_destroy_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_vendor_profile>(DESTROY_RECORD));
    return (1);
}

FT_TEST(test_game_vendor_profile_busy_move_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_vendor_profile>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_vendor_profile_busy_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_vendor_profile>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_vendor_profile_mutex_storage_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_vendor_profile>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_vendor_profile_fresh_sibling_constructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_vendor_profile>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_vendor_profile_native_mutex_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_vendor_profile>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_vendor_profile_active_sibling_destructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_vendor_profile>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_vendor_profile_retry_read_move_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_vendor_profile>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_vendor_profile_retry_read_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_vendor_profile>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_vendor_profile_retry_read_copy_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_vendor_profile>(COPY_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_busy_disable_mutex)
{
    FT_ASSERT_EQ(1, check_busy_record<game_currency_rate>(DISABLE_MUTEX));
    return (1);
}

FT_TEST(test_game_currency_rate_busy_destroy_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_currency_rate>(DESTROY_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_busy_move_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_currency_rate>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_busy_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_currency_rate>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_mutex_storage_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_currency_rate>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_currency_rate_fresh_sibling_constructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_currency_rate>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_currency_rate_native_mutex_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_currency_rate>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_currency_rate_active_sibling_destructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_currency_rate>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_currency_rate_retry_read_move_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_currency_rate>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_retry_read_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_currency_rate>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_currency_rate_retry_read_copy_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_currency_rate>(COPY_RECORD));
    return (1);
}

FT_TEST(test_game_price_definition_busy_disable_mutex)
{
    FT_ASSERT_EQ(1, check_busy_record<game_price_definition>(DISABLE_MUTEX));
    return (1);
}

FT_TEST(test_game_price_definition_busy_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_price_definition>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_price_definition_mutex_storage_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_price_definition>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_price_definition_native_mutex_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_price_definition>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_rarity_band_busy_disable_mutex)
{
    FT_ASSERT_EQ(1, check_busy_record<game_rarity_band>(DISABLE_MUTEX));
    return (1);
}

FT_TEST(test_game_rarity_band_busy_destroy_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_rarity_band>(DESTROY_RECORD));
    return (1);
}

FT_TEST(test_game_rarity_band_busy_move_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_rarity_band>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_rarity_band_busy_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_busy_record<game_rarity_band>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_rarity_band_mutex_storage_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_rarity_band>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_rarity_band_fresh_sibling_constructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_rarity_band>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_rarity_band_native_mutex_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_rarity_band>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_rarity_band_active_sibling_destructor)
{
    FT_ASSERT_EQ(1, check_record_sibling<game_rarity_band>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_rarity_band_retry_read_move_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_rarity_band>(MOVE_RECORD));
    return (1);
}

FT_TEST(test_game_rarity_band_retry_read_move_initialize_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_rarity_band>(MOVE_INITIALIZE_RECORD));
    return (1);
}

FT_TEST(test_game_rarity_band_retry_read_copy_record)
{
    FT_ASSERT_EQ(1, check_record_read_retry<game_rarity_band>(COPY_RECORD));
    return (1);
}
