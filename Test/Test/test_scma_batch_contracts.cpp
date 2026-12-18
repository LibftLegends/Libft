#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include <cstring>

struct batch_handles
{
    scma_handle first;
    scma_handle second;
    scma_handle stale;
};

template <typename Scenario>
static int32_t check_batch(Scenario scenario, const char *expected = "abcd")
{
    batch_handles handles = {};
    char first[4] = {};
    char second[4] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(128U));
    handles.first = scma_allocate(4U);
    handles.stale = scma_allocate(4U);
    const ft_bool live = scma_handle_is_valid(handles.stale);
    const int32_t released = scma_free(handles.stale);
    handles.second = scma_allocate(4U);
    const ft_bool ready = live && released == FT_ERR_SUCCESS
        && handles.second.index == handles.stale.index
        && handles.second.generation != handles.stale.generation
        && !scma_handle_is_valid(handles.stale)
        && scma_handle_is_valid(handles.second)
        && scma_write(handles.first, 0U, "abcd", 4U) == FT_ERR_SUCCESS
        && scma_write(handles.second, 0U, "efgh", 4U) == FT_ERR_SUCCESS;
    const int32_t result = ready && scenario(handles);
    const int32_t first_status = scma_read(handles.first, 0U, first, 4U);
    const int32_t second_status = scma_read(handles.second, 0U, second, 4U);
    scma_shutdown();
    FT_ASSERT(ready);
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_status);
    FT_ASSERT_EQ(0, std::memcmp(first, expected, 4U));
    FT_ASSERT_EQ(0, std::memcmp(second, "efgh", 4U));
    return (1);
}

// SCMA-51a
FT_TEST(test_scma_batch_read_null_positive)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const int32_t status = scma_read_batch(ft_nullptr, 1U);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, status);
    return (1);
}

// SCMA-51b
FT_TEST(test_scma_batch_write_null_positive)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const int32_t status = scma_write_batch(ft_nullptr, 1U);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, status);
    return (1);
}

// SCMA-51c
FT_TEST(test_scma_batch_read_null_empty)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const int32_t status = scma_read_batch(ft_nullptr, 0U);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    return (1);
}

// SCMA-51d
FT_TEST(test_scma_batch_write_null_empty)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const int32_t status = scma_write_batch(ft_nullptr, 0U);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    return (1);
}

// SCMA-50b
FT_TEST(test_scma_batch_read_invalid_handle)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.stale, 0U, output, 1U};
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_read_batch(&request, 1U));
        FT_ASSERT_EQ(0, std::memcmp(output, "----", sizeof(output)));
        return (1);
    }));
}

// SCMA-BIO-07
FT_TEST(test_scma_batch_write_null_zero)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request request = {handles.first, 0U, ft_nullptr, 0U};
        FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, scma_write_batch(&request, 1U));
        return (1);
    }));
}

// SCMA-BIO-08
FT_TEST(test_scma_batch_read_null_zero)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_read_request request = {handles.first, 0U, ft_nullptr, 0U};
        FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, scma_read_batch(&request, 1U));
        return (1);
    }));
}

// SCMA-BIO-09
FT_TEST(test_scma_batch_write_past_end)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request request = {handles.first, 5U, "X", 1U};
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, scma_write_batch(&request, 1U));
        return (1);
    }));
}

// SCMA-BIO-10
FT_TEST(test_scma_batch_read_past_end)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.first, 5U, output, 1U};
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, scma_read_batch(&request, 1U));
        FT_ASSERT_EQ(0, std::memcmp(output, "----", sizeof(output)));
        return (1);
    }));
}

// SCMA-BIO-13
FT_TEST(test_scma_batch_write_end_empty)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request request = {handles.first, 4U, "X", 0U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write_batch(&request, 1U));
        return (1);
    }));
}

// SCMA-BIO-14
FT_TEST(test_scma_batch_read_end_empty)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.first, 4U, output, 0U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read_batch(&request, 1U));
        FT_ASSERT_EQ(0, std::memcmp(output, "----", sizeof(output)));
        return (1);
    }));
}

// SCMA-BIO-16R
FT_TEST(test_scma_batch_read_cross_block)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.first, 3U, output, 2U};
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, scma_read_batch(&request, 1U));
        FT_ASSERT_EQ(0, std::memcmp(output, "----", sizeof(output)));
        return (1);
    }));
}

// SCB-O07
FT_TEST(test_scma_batch_write_zero_count)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request request = {handles.first, 0U, "XY", 2U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write_batch(&request, 0U));
        return (1);
    }));
}

// SCB-O08
FT_TEST(test_scma_batch_read_zero_count)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.first, 0U, output, 2U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read_batch(&request, 0U));
        FT_ASSERT_EQ(0, std::memcmp(output, "----", sizeof(output)));
        return (1);
    }));
}

// SCB-O09
FT_TEST(test_scma_batch_write_exact_suffix)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request request = {handles.first, 2U, "XY", 2U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write_batch(&request, 1U));
        return (1);
    }, "abXY"));
}

// SCB-O10
FT_TEST(test_scma_batch_read_exact_suffix)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "----";
        const scma_read_request request = {handles.first, 2U, output + 1, 2U};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read_batch(&request, 1U));
        FT_ASSERT_EQ(0, std::memcmp(output, "-cd-", sizeof(output)));
        return (1);
    }));
}

// SCMA-50a
FT_TEST(test_scma_batch_read_atomic_range)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "12345678";
        const scma_read_request requests[] = {
            {handles.first, 0U, output, 4U},
            {handles.second, 1U, output + 4, 4U}
        };
        const int32_t status = scma_read_batch(requests, 2U);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
        FT_ASSERT_EQ(0, std::memcmp(output, "12345678", sizeof(output)));
        return (1);
    }));
}

// SCB-O01
FT_TEST(test_scma_batch_write_atomic_stale)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request requests[] = {
            {handles.first, 0U, "WXYZ", 4U},
            {handles.stale, 0U, "QRST", 4U}
        };
        const int32_t status = scma_write_batch(requests, 2U);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, status);
        return (1);
    }));
}

// SCB-O02
FT_TEST(test_scma_batch_read_atomic_stale)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "12345678";
        const scma_read_request requests[] = {
            {handles.first, 0U, output, 4U},
            {handles.stale, 0U, output + 4, 4U}
        };
        const int32_t status = scma_read_batch(requests, 2U);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, status);
        FT_ASSERT_EQ(0, std::memcmp(output, "12345678", sizeof(output)));
        return (1);
    }));
}

// SCB-O03
FT_TEST(test_scma_batch_write_atomic_null_buffer)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request requests[] = {
            {handles.first, 0U, "WXYZ", 4U},
            {handles.second, 0U, ft_nullptr, 4U}
        };
        const int32_t status = scma_write_batch(requests, 2U);
        FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, status);
        return (1);
    }));
}

// SCB-O04
FT_TEST(test_scma_batch_read_atomic_null_buffer)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "12345678";
        const scma_read_request requests[] = {
            {handles.first, 0U, output, 4U},
            {handles.second, 0U, ft_nullptr, 4U}
        };
        const int32_t status = scma_read_batch(requests, 2U);
        FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, status);
        FT_ASSERT_EQ(0, std::memcmp(output, "12345678", sizeof(output)));
        return (1);
    }));
}

// SCB-O11
FT_TEST(test_scma_batch_write_atomic_lock_failure)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request requests[] = {
            {handles.first, 0U, "WXYZ", 4U},
            {handles.second, 0U, "QRST", 4U}
        };
        FT_ASSERT_EQ(FT_TRUE, scma_is_thread_safe_enabled());
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_write_batch(requests, 2U);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        return (1);
    }));
}

// SCB-O12
FT_TEST(test_scma_batch_read_atomic_lock_failure)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "12345678";
        const scma_read_request requests[] = {
            {handles.first, 0U, output, 4U},
            {handles.second, 0U, output + 4, 4U}
        };
        FT_ASSERT_EQ(FT_TRUE, scma_is_thread_safe_enabled());
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t status = scma_read_batch(requests, 2U);
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(0, std::memcmp(output, "12345678", sizeof(output)));
        return (1);
    }));
}

// SCB-O05
FT_TEST(test_scma_batch_overlapping_writes)
{
    return (check_batch([](const batch_handles &handles)
    {
        const scma_write_request requests[] = {
            {handles.first, 1U, "XY", 2U},
            {handles.first, 2U, "ZW", 2U}
        };
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write_batch(requests, 2U));
        return (1);
    }, "aXZW"));
}

// SCB-O06
FT_TEST(test_scma_batch_overlapping_reads)
{
    return (check_batch([](const batch_handles &handles)
    {
        char output[] = "-----";
        const scma_read_request requests[] = {
            {handles.first, 1U, output + 1, 2U},
            {handles.second, 2U, output + 2, 2U}
        };
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read_batch(requests, 2U));
        FT_ASSERT_EQ(0, std::memcmp(output, "-bgh-", sizeof(output)));
        return (1);
    }));
}
