#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>

// TDB-01
FT_TEST(test_time_display_null_calendar)
{
    char buffer[] = "xyz";
    FT_ASSERT_EQ(0U, time_strftime(buffer, sizeof(buffer), "%d", ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "xyz", sizeof(buffer)));
    return (1);
}

// TDB-02
FT_TEST(test_time_display_lock_failure)
{
    t_time_info calendar{};
    calendar.month_day = 12;
    char buffer[] = "xyz";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_enable_thread_safety(&calendar));
    const auto saved = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto length = time_strftime(buffer, sizeof(buffer), "%d", &calendar);
    pt_mutex_lock_override_error_code.store(saved);
    ft_bool acquired = FT_FALSE;
    const auto status = time_info_lock(&calendar, &acquired);
    if (acquired)
        time_info_unlock(&calendar, acquired);
    time_info_disable_thread_safety(&calendar);
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "xyz", sizeof(buffer)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, acquired);
    return (1);
}

// TDB-03
FT_TEST(test_time_display_empty_format)
{
    t_time_info calendar{};
    char buffer[] = "xyz";
    FT_ASSERT_EQ(0U, time_strftime(buffer, sizeof(buffer), "", &calendar));
    FT_ASSERT_EQ(0, buffer[0]);
    FT_ASSERT_EQ(0, std::memcmp(buffer + 1, "yz", 3));
    return (1);
}

// TDB-04
FT_TEST(test_time_display_day_truncated)
{
    t_time_info calendar{};
    calendar.month_day = 12;
    char buffer[] = "xyz";
    FT_ASSERT_EQ(1U, time_strftime(buffer, 2, "%d", &calendar));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "1", 2));
    FT_ASSERT_EQ('z', buffer[2]);
    return (1);
}

// TDB-05
FT_TEST(test_time_display_null_offset_buffer)
{
    FT_ASSERT_EQ(0U, time_format_timezone_offset(ft_nullptr, 7, -330));
    return (1);
}

// TDB-06
FT_TEST(test_time_display_zero_offset_capacity)
{
    char buffer[] = "abcdef";
    FT_ASSERT_EQ(0U, time_format_timezone_offset(buffer, 0, -330));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abcdef", sizeof(buffer)));
    return (1);
}

// TDB-07
FT_TEST(test_time_display_short_offset_buffer)
{
    char buffer[] = "abcdefg";
    FT_ASSERT_EQ(0U, time_format_timezone_offset(buffer, 6, -330));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "-05:3", 6));
    FT_ASSERT_EQ('g', buffer[6]);
    return (1);
}

static int32_t check_interval_failure(t_time endpoint, int32_t utc_error,
    ft_size_t fail_call)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    if (fail_call != 0U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
            control, TEST_CMA_FAILURE_ALLOCATE, fail_call));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto saved = cmp_gmtime_override_for_test;
    cmp_gmtime_override_for_test = utc_error;
    ft_string *result = time_format_interval(0, endpoint);
    const auto pending = cmp_gmtime_override_for_test;
    cmp_gmtime_override_for_test = saved;
    const auto attempts = control.allocation_attempts;
    const auto denied = control.denied_size;
    const auto live = control.allocation_slots;
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pending);
    FT_ASSERT_EQ(fail_call, attempts);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    FT_ASSERT_EQ(0U, control.aligned_allocation_attempts);
    if (fail_call == 1U)
        FT_ASSERT_EQ(sizeof(ft_string), denied);
    if (fail_call == 2U)
        FT_ASSERT(denied >= 42U);
    return (1);
}

// TDB-08
FT_TEST(test_time_display_first_endpoint_failure)
{
    return (check_interval_failure(3600, FT_ERR_IO, 0));
}

// TDB-09
FT_TEST(test_time_display_second_endpoint_failure)
{
    const std::time_t first = 0;
    const std::time_t last = INT64_MAX;
    std::tm calendar{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_gmtime(&first, &calendar));
    FT_ASSERT(cmp_gmtime(&last, &calendar) != FT_ERR_SUCCESS);
    return (check_interval_failure(INT64_MAX, FT_ERR_SUCCESS, 0));
}

// TDB-10
FT_TEST(test_time_display_interval_wrapper_failure)
{
    return (check_interval_failure(3600, FT_ERR_SUCCESS, 1));
}

// TDB-11
FT_TEST(test_time_display_interval_buffer_failure)
{
    return (check_interval_failure(3600, FT_ERR_SUCCESS, 2));
}

// TIME-FMT-01
FT_TEST(test_time_display_rfc3339_wrapper_retry)
{
    const ft_size_t cap = sizeof(ft_string) - 1U;
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(cap);
    ft_string *result = time_format_rfc3339(0);
    const auto failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(sizeof(ft_string), failure.size);
    FT_ASSERT_EQ(cap, failure.allocation_limit);
    FT_ASSERT_STR_EQ("allocation limit", failure.phase);
    result = time_format_rfc3339(0);
    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = std::strcmp(result->c_str(), "1970-01-01T00:00:00Z");
    const auto destroyed = result->destroy();
    delete result;
    FT_ASSERT_EQ(0, comparison);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    return (1);
}

// TIME-FMT-02
FT_TEST(test_time_display_duration_buffer_retry)
{
    const auto duration = time_duration_ms_create(0);
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        control, TEST_CMA_FAILURE_ALLOCATE, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto baseline = control.allocation_slots;
    ft_string *result = time_format_duration(duration);
    const auto attempts = control.allocation_attempts;
    const auto live = control.allocation_slots;
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    result = time_format_duration(duration);
    int32_t comparison = -1;
    int32_t destroyed = FT_ERR_INTERNAL;
    if (result != ft_nullptr)
    {
        comparison = std::strcmp(result->c_str(), "PT0S");
        destroyed = result->destroy();
        delete result;
    }
    const auto remaining = control.allocation_slots;
    const auto total = control.allocation_attempts;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(2U, attempts);
    FT_ASSERT_EQ(9U, control.denied_size);
    FT_ASSERT_EQ(baseline, live);
    FT_ASSERT_EQ(0, comparison);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(4U, total);
    FT_ASSERT_EQ(baseline, remaining);
    return (1);
}
