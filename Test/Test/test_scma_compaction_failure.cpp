#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"

#ifdef LIBFT_TEST_BUILD
FT_TEST(test_scma_compaction_order_allocation_failure_falls_back)
{
    const uint32_t payloads[3] = {11U, 22U, 33U};
    uint32_t readback[3] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const scma_handle gap = scma_allocate(16U);
    const scma_handle middle = scma_allocate(8U);
    const scma_handle tail = scma_allocate(8U);
    const int32_t free_status = scma_free(gap);
    const scma_handle reused = scma_allocate(8U);
    const scma_handle handles[] = {reused, middle, tail};
    int32_t write_status[3];
    ft_size_t index = 0U;
    while (index < 3U)
    {
        write_status[index] = scma_write(handles[index], 0U,
            &payloads[index], sizeof(payloads[index]));
        ++index;
    }

    scma_test_fail_allocations_at(scma_allocation_site::compaction_order);
    const int32_t compaction_status = scma_compact();
    const ft_size_t failed_attempts = scma_test_stop_failing_allocations();
    const ft_size_t compacted_size = scma_used_size_ref();
    int32_t read_status[3];
    index = 0U;
    while (index < 3U)
    {
        read_status[index] = scma_read(handles[index], 0U,
            &readback[index], sizeof(readback[index]));
        ++index;
    }
    scma_shutdown();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, free_status);
    FT_ASSERT_EQ(gap.index, reused.index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, compaction_status);
    FT_ASSERT_EQ(1U, failed_attempts);
    FT_ASSERT_EQ(24U, compacted_size);
    index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status[index]);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status[index]);
        FT_ASSERT_EQ(payloads[index], readback[index]);
        ++index;
    }
    return (1);
}
#endif
