#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"

// TIME-OWN-01
FT_TEST(test_time_owner_point_null_enable)
{
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_monotonic_point_enable_thread_safety(ft_nullptr);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    return (1);
}

// TIME-OWN-04
FT_TEST(test_time_owner_point_repeat_enable)
{
    auto value = time_monotonic_point_create(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_monotonic_point_enable_thread_safety(&value));
    auto *original = value.mutex;
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_monotonic_point_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    const ft_bool retained = original != ft_nullptr && value.mutex == original;
    const ft_bool enabled = time_monotonic_point_is_thread_safe(&value);
    time_monotonic_point_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-07
FT_TEST(test_time_owner_point_disabled_lock)
{
    auto value = time_monotonic_point_create(73);
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_monotonic_point_lock(&value, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT(value.mutex == ft_nullptr);
    return (1);
}

// TIME-OWN-10
FT_TEST(test_time_owner_point_lock_failure)
{
    auto value = time_monotonic_point_create(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_monotonic_point_enable_thread_safety(&value));
    ft_bool acquired = FT_TRUE;
    const auto saved = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = time_monotonic_point_lock(&value, &acquired);
    pt_mutex_lock_override_error_code.store(saved);
    ft_bool retry = FT_FALSE;
    const auto recovered = time_monotonic_point_lock(&value, &retry);
    time_monotonic_point_unlock(&value, retry);
    time_monotonic_point_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, recovered);
    FT_ASSERT_EQ(FT_TRUE, retry);
    return (1);
}

// TIME-OWN-13
FT_TEST(test_time_owner_point_native_failure)
{
    auto value = time_monotonic_point_create(73);
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_monotonic_point_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_monotonic_point_enable_thread_safety(&value));
    const ft_bool enabled = time_monotonic_point_is_thread_safe(&value);
    time_monotonic_point_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-16
FT_TEST(test_time_owner_point_null_safety)
{
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_point_is_thread_safe(ft_nullptr));
    return (1);
}

// TIME-OWN-19
FT_TEST(test_time_owner_point_null_lock)
{
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_monotonic_point_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// TIME-OWN-37
FT_TEST(test_time_owner_point_repeat_disable)
{
    auto value = time_monotonic_point_create(73);
    time_monotonic_point_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_point_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    time_monotonic_point_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_point_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    return (1);
}

// TIME-OWN-02
FT_TEST(test_time_owner_duration_null_enable)
{
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_duration_ms_enable_thread_safety(ft_nullptr);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    return (1);
}

// TIME-OWN-05
FT_TEST(test_time_owner_duration_repeat_enable)
{
    auto value = time_duration_ms_create(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_duration_ms_enable_thread_safety(&value));
    auto *original = value.mutex;
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_duration_ms_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    const ft_bool retained = original != ft_nullptr && value.mutex == original;
    const ft_bool enabled = time_duration_ms_is_thread_safe(&value);
    time_duration_ms_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-08
FT_TEST(test_time_owner_duration_disabled_lock)
{
    auto value = time_duration_ms_create(73);
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_duration_ms_lock(&value, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT(value.mutex == ft_nullptr);
    return (1);
}

// TIME-OWN-11
FT_TEST(test_time_owner_duration_lock_failure)
{
    auto value = time_duration_ms_create(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_duration_ms_enable_thread_safety(&value));
    ft_bool acquired = FT_TRUE;
    const auto saved = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = time_duration_ms_lock(&value, &acquired);
    pt_mutex_lock_override_error_code.store(saved);
    ft_bool retry = FT_FALSE;
    const auto recovered = time_duration_ms_lock(&value, &retry);
    time_duration_ms_unlock(&value, retry);
    time_duration_ms_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, recovered);
    FT_ASSERT_EQ(FT_TRUE, retry);
    return (1);
}

// TIME-OWN-14
FT_TEST(test_time_owner_duration_native_failure)
{
    auto value = time_duration_ms_create(73);
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_duration_ms_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_duration_ms_enable_thread_safety(&value));
    const ft_bool enabled = time_duration_ms_is_thread_safe(&value);
    time_duration_ms_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-17
FT_TEST(test_time_owner_duration_null_safety)
{
    FT_ASSERT_EQ(FT_FALSE, time_duration_ms_is_thread_safe(ft_nullptr));
    return (1);
}

// TIME-OWN-20
FT_TEST(test_time_owner_duration_null_lock)
{
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_duration_ms_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// TIME-OWN-38
FT_TEST(test_time_owner_duration_repeat_disable)
{
    auto value = time_duration_ms_create(73);
    time_duration_ms_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_duration_ms_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    time_duration_ms_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_duration_ms_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    return (1);
}

// TIME-OWN-03
FT_TEST(test_time_owner_info_null_enable)
{
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_info_enable_thread_safety(ft_nullptr);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    return (1);
}

// TIME-OWN-06
FT_TEST(test_time_owner_info_repeat_enable)
{
    t_time_info value{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_enable_thread_safety(&value));
    auto *original = value.mutex;
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_info_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    const ft_bool retained = original != ft_nullptr && value.mutex == original;
    const ft_bool enabled = time_info_is_thread_safe(&value);
    time_info_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, pending);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-09
FT_TEST(test_time_owner_info_disabled_lock)
{
    t_time_info value{};
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_lock(&value, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT(value.mutex == ft_nullptr);
    return (1);
}

// TIME-OWN-12
FT_TEST(test_time_owner_info_lock_failure)
{
    t_time_info value{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_enable_thread_safety(&value));
    ft_bool acquired = FT_TRUE;
    const auto saved = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = time_info_lock(&value, &acquired);
    pt_mutex_lock_override_error_code.store(saved);
    ft_bool retry = FT_FALSE;
    const auto recovered = time_info_lock(&value, &retry);
    time_info_unlock(&value, retry);
    time_info_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, recovered);
    FT_ASSERT_EQ(FT_TRUE, retry);
    return (1);
}

// TIME-OWN-15
FT_TEST(test_time_owner_info_native_failure)
{
    t_time_info value{};
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = time_info_enable_thread_safety(&value);
    const ft_bool pending = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_enable_thread_safety(&value));
    const ft_bool enabled = time_info_is_thread_safe(&value);
    time_info_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    return (1);
}

// TIME-OWN-18
FT_TEST(test_time_owner_info_null_safety)
{
    FT_ASSERT_EQ(FT_FALSE, time_info_is_thread_safe(ft_nullptr));
    return (1);
}

// TIME-OWN-21
FT_TEST(test_time_owner_info_null_lock)
{
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_info_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// TIME-OWN-39
FT_TEST(test_time_owner_info_repeat_disable)
{
    t_time_info value{};
    time_info_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_info_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    time_info_disable_thread_safety(&value);
    FT_ASSERT_EQ(FT_FALSE, time_info_is_thread_safe(&value));
    FT_ASSERT(value.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, value.thread_safe_enabled);
    return (1);
}

// TIME-SYNC-01
FT_TEST(test_time_owner_local_lock_failure)
{
    t_time_info info{ft_nullptr, FT_FALSE, 12, 13, 14, 15, 6, 105, 5, 194, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_info_enable_thread_safety(&info));
    auto *original = info.mutex;
    const auto saved = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    time_local(1700000000, &info);
    pt_mutex_lock_override_error_code.store(saved);
    const ft_bool enabled = time_info_is_thread_safe(&info);
    const ft_bool retained = original == info.mutex;
    ft_bool acquired = FT_FALSE;
    const auto result = time_info_lock(&info, &acquired);
    time_info_unlock(&info, acquired);
    time_info_disable_thread_safety(&info);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_TRUE, acquired);
    FT_ASSERT_EQ(12, info.seconds);
    FT_ASSERT_EQ(13, info.minutes);
    FT_ASSERT_EQ(14, info.hours);
    FT_ASSERT_EQ(15, info.month_day);
    FT_ASSERT_EQ(6, info.month);
    FT_ASSERT_EQ(105, info.year);
    FT_ASSERT_EQ(5, info.week_day);
    FT_ASSERT_EQ(194, info.year_day);
    FT_ASSERT_EQ(1, info.is_daylight_saving);
    return (1);
}
