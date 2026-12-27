#include "../test_internal.hpp"
#include "../../Modules/Geometry/geometry.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Geometry/geometry_lock_tracker.hpp"
#include "../../Modules/Geometry/geometry_pair_lock.hpp"
#include <atomic>

extern std::atomic<int32_t> pt_recursive_mutex_lock_override_error_code;

static int32_t check_released(pt_recursive_mutex &mutex)
{
    FT_ASSERT_EQ(0U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(0U, mutex._lock_depth.load());
    return (1);
}

FT_TEST(test_geometry_tracker_same_object)
{
    pt_recursive_mutex mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        geometry_lock_tracker_lock_pair(&mutex, &mutex, mutex, mutex));
    const ft_size_t depth = mutex._lock_depth.load();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(1U, depth);
    return (check_released(mutex));
}

static int32_t check_tracker_order(ft_size_t first, ft_size_t second)
{
    pt_recursive_mutex mutexes[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutexes[0].initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutexes[1].initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, geometry_lock_tracker_lock_pair(
        &mutexes[first], &mutexes[second], mutexes[first], mutexes[second]));
    const ft_size_t lower_depth = mutexes[0]._lock_depth.load();
    const ft_size_t upper_depth = mutexes[1]._lock_depth.load();
    const int32_t upper_status = mutexes[1].unlock();
    const int32_t lower_status = mutexes[0].unlock();
    FT_ASSERT_EQ(1U, lower_depth);
    FT_ASSERT_EQ(1U, upper_depth);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lower_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, upper_status);
    FT_ASSERT(check_released(mutexes[0]));
    return (check_released(mutexes[1]));
}

FT_TEST(test_geometry_tracker_ascending)
{
    return (check_tracker_order(0, 1));
}

FT_TEST(test_geometry_tracker_descending)
{
    return (check_tracker_order(1, 0));
}

FT_TEST(test_geometry_pair_both_null)
{
    const pt_recursive_mutex *lower = ft_nullptr;
    const pt_recursive_mutex *upper = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, geometry_lock_pair(lower, upper));
    geometry_unlock_pair(lower, upper);
    FT_ASSERT(lower == ft_nullptr);
    FT_ASSERT(upper == ft_nullptr);
    return (1);
}

static int32_t check_single_mutex(pt_recursive_mutex &mutex,
    const pt_recursive_mutex *lower, const pt_recursive_mutex *upper)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, geometry_lock_pair(lower, upper));
    const ft_size_t depth = mutex._lock_depth.load();
    geometry_unlock_pair(lower, upper);
    FT_ASSERT(lower == &mutex);
    FT_ASSERT(upper == ft_nullptr);
    FT_ASSERT_EQ(1U, depth);
    return (check_released(mutex));
}

FT_TEST(test_geometry_pair_null_lower)
{
    pt_recursive_mutex mutex;

    return (check_single_mutex(mutex, ft_nullptr, &mutex));
}

FT_TEST(test_geometry_pair_null_upper)
{
    pt_recursive_mutex mutex;

    return (check_single_mutex(mutex, &mutex, ft_nullptr));
}

FT_TEST(test_geometry_pair_same_mutex)
{
    pt_recursive_mutex mutex;

    return (check_single_mutex(mutex, &mutex, &mutex));
}

static int32_t check_pair_order(ft_size_t first, ft_size_t second)
{
    pt_recursive_mutex mutexes[2];
    const pt_recursive_mutex *lower = &mutexes[first];
    const pt_recursive_mutex *upper = &mutexes[second];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutexes[0].initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutexes[1].initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, geometry_lock_pair(lower, upper));
    const ft_size_t lower_depth = mutexes[0]._lock_depth.load();
    const ft_size_t upper_depth = mutexes[1]._lock_depth.load();
    geometry_unlock_pair(lower, upper);
    FT_ASSERT(lower == &mutexes[0]);
    FT_ASSERT(upper == &mutexes[1]);
    FT_ASSERT_EQ(1U, lower_depth);
    FT_ASSERT_EQ(1U, upper_depth);
    FT_ASSERT(check_released(mutexes[0]));
    return (check_released(mutexes[1]));
}

FT_TEST(test_geometry_pair_ascending)
{
    return (check_pair_order(0, 1));
}

FT_TEST(test_geometry_pair_descending)
{
    return (check_pair_order(1, 0));
}

FT_TEST(test_geometry_pair_same_mutex_lock_error)
{
    pt_recursive_mutex mutex;
    const pt_recursive_mutex *lower = &mutex;
    const pt_recursive_mutex *upper = &mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    const int32_t previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_INTERNAL);
    const uint32_t status = geometry_lock_pair(lower, upper);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_INTERNAL), status);
    return (check_released(mutex));
}

#include "test_isolated_case.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

extern thread_local ft_bool geometry_fail_wait_insert;

static int32_t check_tracker_denial(ft_bool native)
{
    pt_recursive_mutex locks[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, locks[0].initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, locks[1].initialize());
    FT_ASSERT(check_released(locks[0]));
    FT_ASSERT(check_released(locks[1]));
    const auto prior_native = pt_mutex_fail_native_allocation_for_test;
    const auto prior_insert = geometry_fail_wait_insert;
    pt_mutex_fail_native_allocation_for_test = native;
    geometry_fail_wait_insert = !native;
    const int32_t result = geometry_lock_tracker_lock_pair(
        &locks[0], &locks[1], locks[0], locks[1]);
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test && !geometry_fail_wait_insert;
    pt_mutex_fail_native_allocation_for_test = prior_native;
    geometry_fail_wait_insert = prior_insert;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(check_released(locks[0]));
    FT_ASSERT(check_released(locks[1]));
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, geometry_lock_tracker_lock_pair(
            &locks[0], &locks[1], locks[0], locks[1]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, locks[1].unlock());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, locks[0].unlock());
    }
    return (1);
}

int32_t geometry_child(int32_t id)
{
    if (id == 9 && check_tracker_denial(FT_TRUE) == 1)
        return (0);
    return (1);
}

// GPL-09
FT_TEST(test_geometry_tracker_initial_mutex_failure)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_geometry));
    return (1);
}

// GPL-10
FT_TEST(test_geometry_tracker_wait_insert_failure)
{
    return (check_tracker_denial(FT_FALSE));
}
