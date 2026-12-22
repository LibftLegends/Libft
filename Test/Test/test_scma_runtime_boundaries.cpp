#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include <cstring>

// SCMA-01
FT_TEST(test_scma_invalid_handle_sentinels)
{
    const scma_handle invalid = scma_invalid_handle();
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, invalid.index);
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, invalid.generation);
    return (1);
}

// SCMA-03a
FT_TEST(test_scma_default_heap_capacity)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(0U));
    scma_stats stats = {};
    const int32_t status = scma_get_stats(&stats);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(1024U, stats.heap_capacity);
    FT_ASSERT_EQ(0U, stats.used_size);
    FT_ASSERT_EQ(0U, stats.block_count);
    return (1);
}

// SCMA-08a
FT_TEST(test_scma_shutdown_offline)
{
    scma_test_reset();
    FT_ASSERT_EQ(0, scma_is_initialised());
    scma_shutdown();
    FT_ASSERT_EQ(0, scma_is_initialised());
    FT_ASSERT_EQ(ft_nullptr, scma_heap_data_ref());
    FT_ASSERT_EQ(ft_nullptr, scma_blocks_data_ref());
    return (1);
}

// SCMA-08b
FT_TEST(test_scma_shutdown_twice)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const scma_handle handle = scma_allocate(8U);
    const int32_t valid = scma_handle_is_valid(handle);
    scma_shutdown();
    const int32_t first = scma_is_initialised();
    scma_shutdown();
    FT_ASSERT(valid);
    FT_ASSERT_EQ(0, first);
    FT_ASSERT_EQ(0, scma_is_initialised());
    FT_ASSERT_EQ(ft_nullptr, scma_heap_data_ref());
    FT_ASSERT_EQ(ft_nullptr, scma_blocks_data_ref());
    return (1);
}

// SCMA-52U
FT_TEST(test_scma_stats_offline)
{
    scma_stats stats = {11U, 22U, 33U};
    scma_test_reset();
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, scma_get_stats(&stats));
    FT_ASSERT_EQ(11U, stats.block_count);
    FT_ASSERT_EQ(22U, stats.used_size);
    FT_ASSERT_EQ(33U, stats.heap_capacity);
    return (1);
}

// SCMA-53
FT_TEST(test_scma_stats_null)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const int32_t status = scma_get_stats(ft_nullptr);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    return (1);
}

// SCMA-59a
FT_TEST(test_scma_try_enable)
{
    scma_test_reset();
    const ft_bool initial = scma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    const int32_t status = scma_try_set_thread_safety(FT_TRUE);
    const ft_bool enabled = scma_is_thread_safe_enabled();
    const ft_bool has_mutex = scma_runtime_mutex() != ft_nullptr;
    const int32_t restored = scma_try_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(FT_TRUE, has_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// SCMA-59b
FT_TEST(test_scma_try_disable)
{
    scma_test_reset();
    const ft_bool initial = scma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety_timed(1000U));
    const int32_t status = scma_try_set_thread_safety(FT_FALSE);
    const ft_bool enabled = scma_is_thread_safe_enabled();
    const ft_bool has_mutex = scma_runtime_mutex() != ft_nullptr;
    const int32_t restored = scma_try_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_FALSE, has_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// SCMA-59c
FT_TEST(test_scma_try_disable_inside_operation)
{
    scma_test_reset();
    const ft_bool initial = scma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety_timed(1000U));
    const int32_t locked = scma_mutex_lock();
    int32_t status = FT_ERR_INVALID_STATE;
    int32_t released = FT_ERR_INVALID_STATE;
    if (locked == FT_ERR_SUCCESS)
    {
        status = scma_try_set_thread_safety(FT_FALSE);
        released = scma_mutex_unlock();
    }
    const ft_bool enabled = scma_is_thread_safe_enabled();
    const int32_t restored = scma_try_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, locked);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}
