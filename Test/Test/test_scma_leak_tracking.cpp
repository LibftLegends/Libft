#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include <cstring>

template <typename Scenario>
static int32_t check_scma_leaks(Scenario scenario)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(128U));
    const int32_t result = scenario();
    scma_shutdown();
    return (result);
}

static ft_bool listed_as(const scma_leak_entry &entry, scma_handle handle,
    ft_size_t offset, ft_size_t size)
{
    return (entry.handle.index == handle.index
        && entry.handle.generation == handle.generation
        && entry.generation == handle.generation
        && entry.offset == offset && entry.size == size);
}

static int32_t check_single_leak(scma_handle handle, ft_bool ignored)
{
    scma_leak_entry entry = {};
    scma_leak_summary summary = {};
    ft_size_t count = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_get_leak_summary(&summary));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_get_leak_entries(&entry, 1U, &count));
    if (ignored)
    {
        FT_ASSERT_EQ(0U, count);
        FT_ASSERT_EQ(0U, summary.live_block_count);
        FT_ASSERT_EQ(0U, summary.live_bytes);
        FT_ASSERT_EQ(1U, summary.ignored_block_count);
        FT_ASSERT_EQ(8U, summary.ignored_bytes);
    }
    else
    {
        FT_ASSERT_EQ(1U, count);
        FT_ASSERT(listed_as(entry, handle, 0U, 8U));
        FT_ASSERT_EQ(1U, summary.live_block_count);
        FT_ASSERT_EQ(8U, summary.live_bytes);
        FT_ASSERT_EQ(0U, summary.ignored_block_count);
        FT_ASSERT_EQ(0U, summary.ignored_bytes);
    }
    return (1);
}

// SCMA-LH-01
FT_TEST(test_scma_leak_summary_partition)
{
    return (check_scma_leaks([]()
    {
        FT_ASSERT(scma_handle_is_valid(scma_allocate(8U)));
        const scma_handle ignored = scma_allocate(16U);
        FT_ASSERT(scma_handle_is_valid(scma_allocate(24U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_untrack_leak(ignored));
        scma_leak_summary summary = {};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_get_leak_summary(&summary));
        FT_ASSERT_EQ(2U, summary.live_block_count);
        FT_ASSERT_EQ(32U, summary.live_bytes);
        FT_ASSERT_EQ(1U, summary.ignored_block_count);
        FT_ASSERT_EQ(16U, summary.ignored_bytes);
        return (1);
    }));
}

// SCMA-LH-03
FT_TEST(test_scma_leak_entries_filter)
{
    return (check_scma_leaks([]()
    {
        const scma_handle first = scma_allocate(8U);
        const scma_handle ignored = scma_allocate(16U);
        const scma_handle last = scma_allocate(24U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_untrack_leak(ignored));
        scma_leak_entry entries[2] = {};
        ft_size_t count = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_get_leak_entries(entries, 2U, &count));
        FT_ASSERT_EQ(2U, count);
        FT_ASSERT(listed_as(entries[0], first, 0U, 8U));
        FT_ASSERT(listed_as(entries[1], last, 24U, 24U));
        return (1);
    }));
}

// SCMA-LH-04
FT_TEST(test_scma_leak_entries_short)
{
    return (check_scma_leaks([]()
    {
        FT_ASSERT(scma_handle_is_valid(scma_allocate(8U)));
        FT_ASSERT(scma_handle_is_valid(scma_allocate(16U)));
        scma_leak_entry entry = {};
        ft_size_t count = 0;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, scma_get_leak_entries(&entry, 1U, &count));
        FT_ASSERT_EQ(2U, count);
        return (1);
    }));
}

// SCMA-LH-02
FT_TEST(test_scma_leak_null_summary)
{
    return (check_scma_leaks([]()
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scma_get_leak_summary(ft_nullptr));
        return (1);
    }));
}

// SCMA-LH-05
FT_TEST(test_scma_leak_null_count)
{
    return (check_scma_leaks([]()
    {
        scma_leak_entry entry = {};
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scma_get_leak_entries(&entry, 1U, ft_nullptr));
        return (1);
    }));
}

// SCMA-LH-06
FT_TEST(test_scma_leak_null_entries)
{
    return (check_scma_leaks([]()
    {
        ft_size_t count = 0;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scma_get_leak_entries(ft_nullptr, 1U, &count));
        return (1);
    }));
}

// SCMA-LH-10
FT_TEST(test_scma_leak_invalid_untrack)
{
    return (check_scma_leaks([]()
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_untrack_leak(scma_invalid_handle()));
        return (1);
    }));
}

// SCMA-LH-11
FT_TEST(test_scma_leak_invalid_track)
{
    return (check_scma_leaks([]()
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_track_leak(scma_invalid_handle()));
        return (1);
    }));
}

// SCMA-LH-07
FT_TEST(test_scma_leak_zero_entries)
{
    return (check_scma_leaks([]()
    {
        ft_size_t count = 42U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_get_leak_entries(ft_nullptr, 0U, &count));
        FT_ASSERT_EQ(0U, count);
        return (1);
    }));
}

// SCMA-LH-12a
FT_TEST(test_scma_leak_offline_summary)
{
    scma_test_reset();
    scma_leak_summary summary = {};
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, scma_get_leak_summary(&summary));
    return (1);
}

// SCMA-LH-12b
FT_TEST(test_scma_leak_offline_entries)
{
    scma_test_reset();
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, scma_get_leak_entries(ft_nullptr, 0U, &count));
    return (1);
}

// SCMA-LH-12c
FT_TEST(test_scma_leak_offline_report)
{
    scma_test_reset();
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, scma_report_leaks());
    return (1);
}

// SCMA-LH-08
FT_TEST(test_scma_leak_untrack)
{
    return (check_scma_leaks([]()
    {
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        const int32_t status = scma_untrack_leak(handle);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        return (1);
    }));
}

// SCMA-LH-09
FT_TEST(test_scma_leak_track)
{
    return (check_scma_leaks([]()
    {
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_untrack_leak(handle));
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        const int32_t status = scma_track_leak(handle);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_FALSE));
        return (1);
    }));
}

// SCB-T04
FT_TEST(test_scma_leak_untrack_lock)
{
    return (check_scma_leaks([]()
    {
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_untrack_leak(handle);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_FALSE));
        return (1);
    }));
}

// SCB-T05
FT_TEST(test_scma_leak_track_lock)
{
    return (check_scma_leaks([]()
    {
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_untrack_leak(handle));
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_track_leak(handle);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        return (1);
    }));
}

// SCB-T06
FT_TEST(test_scma_leak_untrack_stale)
{
    return (check_scma_leaks([]()
    {
        const scma_handle old = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(old));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(old));
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(old.index, handle.index);
        FT_ASSERT(old.generation != handle.generation);
        const int32_t status = scma_untrack_leak(old);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_FALSE));
        return (1);
    }));
}

// SCB-T07
FT_TEST(test_scma_leak_track_stale)
{
    return (check_scma_leaks([]()
    {
        const scma_handle old = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(old));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(old));
        const scma_handle handle = scma_allocate(8U);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(old.index, handle.index);
        FT_ASSERT(old.generation != handle.generation);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_untrack_leak(handle));
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        const int32_t status = scma_track_leak(old);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, status);
        FT_ASSERT_EQ(1, check_single_leak(handle, FT_TRUE));
        return (1);
    }));
}

// SCB-T01
FT_TEST(test_scma_leak_summary_lock)
{
    return (check_scma_leaks([]()
    {
        scma_leak_summary summary = {1U, 2U, 3U, 4U};
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_get_leak_summary(&summary);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(1U, summary.live_block_count);
        FT_ASSERT_EQ(2U, summary.live_bytes);
        FT_ASSERT_EQ(3U, summary.ignored_block_count);
        FT_ASSERT_EQ(4U, summary.ignored_bytes);
        return (1);
    }));
}

// SCB-T02
FT_TEST(test_scma_leak_entries_lock)
{
    return (check_scma_leaks([]()
    {
        scma_leak_entry entry = {{1U, 2U}, 3U, 4U, 5U};
        ft_size_t count = 6U;
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_get_leak_entries(&entry, 1U, &count);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(1U, entry.handle.index);
        FT_ASSERT_EQ(2U, entry.handle.generation);
        FT_ASSERT_EQ(3U, entry.offset);
        FT_ASSERT_EQ(4U, entry.size);
        FT_ASSERT_EQ(5U, entry.generation);
        FT_ASSERT_EQ(6U, count);
        return (1);
    }));
}
