#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"

#ifdef LIBFT_TEST_BUILD
FT_TEST(test_scma_initial_heap_allocation_failure_allows_retry)
{
    scma_test_reset();
    scma_test_fail_allocations_at(scma_allocation_site::initial_heap);
    const int32_t status = scma_initialize(64U);
    const ft_size_t failed_attempts = scma_test_stop_failing_allocations();
    const int32_t initialized_after_failure = scma_is_initialised();
    const int32_t retry_status = scma_initialize(64U);
    scma_shutdown();

    FT_ASSERT_EQ(1U, failed_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0, initialized_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    return (1);
}

FT_TEST(test_scma_resize_heap_allocation_failure_preserves_size_and_contents)
{
    constexpr ft_size_t CAPACITY = 16U;
    constexpr uint32_t PAYLOAD = 0x1234ABCDU;
    uint32_t observed = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(CAPACITY));
    const scma_handle handle = scma_allocate(CAPACITY);
    const int32_t write_status = scma_write(handle, 0U, &PAYLOAD, sizeof(PAYLOAD));
    scma_test_fail_allocations_at(scma_allocation_site::grow_heap);
    const int32_t resize_status = scma_resize(handle, CAPACITY + 1U);
    const ft_size_t failed_attempts = scma_test_stop_failing_allocations();
    const ft_size_t original_size = scma_get_size(handle);
    const int32_t read_status = scma_read(handle, 0U, &observed, sizeof(observed));
    const int32_t retry_status = scma_resize(handle, CAPACITY + 1U);
    scma_shutdown();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status);
    FT_ASSERT_EQ(1U, failed_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, resize_status);
    FT_ASSERT_EQ(CAPACITY, original_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(PAYLOAD, observed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    return (1);
}

FT_TEST(test_scma_block_table_growth_checks_both_failed_attempts)
{
    constexpr ft_size_t CAPACITY = 64U;
    constexpr uint32_t PAYLOAD = 0x12ABCDEFU;
    uint32_t observed = 0U;
    scma_stats before = {};
    scma_stats after = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(CAPACITY));
    const scma_handle first = scma_allocate(sizeof(PAYLOAD));
    const int32_t write_status = scma_write(first, 0U, &PAYLOAD, sizeof(PAYLOAD));
    scma_allocate(1U);
    scma_allocate(1U);
    scma_allocate(1U);
    const int32_t before_status = scma_get_stats(&before);
    scma_test_fail_allocations_at(scma_allocation_site::grow_block_table);
    const scma_handle failed = scma_allocate(CAPACITY);
    const ft_size_t failed_attempts = scma_test_stop_failing_allocations();
    const int32_t failed_valid = scma_handle_is_valid(failed);
    const int32_t after_status = scma_get_stats(&after);
    const int32_t read_status = scma_read(first, 0U, &observed, sizeof(observed));
    const scma_handle retry = scma_allocate(CAPACITY);
    const int32_t retry_valid = scma_handle_is_valid(retry);
    scma_shutdown();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, before_status);
    FT_ASSERT_EQ(4U, before.block_count);
    FT_ASSERT_EQ(2U, failed_attempts);
    FT_ASSERT_EQ(0, failed_valid);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, after_status);
    FT_ASSERT_EQ(before.block_count, after.block_count);
    FT_ASSERT_EQ(before.used_size, after.used_size);
    FT_ASSERT_EQ(before.heap_capacity, after.heap_capacity);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(PAYLOAD, observed);
    FT_ASSERT_EQ(1, retry_valid);
    return (1);
}
#endif
