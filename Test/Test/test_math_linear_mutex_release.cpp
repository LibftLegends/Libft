#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>

#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "test_api_mutex_failure.hpp"

namespace
{
thread_local const pt_recursive_mutex *linear_target = ft_nullptr;
thread_local int32_t linear_releases = 0;

int32_t linear_release_error(const pt_recursive_mutex *mutex)
{
    if (mutex != linear_target)
        return (FT_ERR_SUCCESS);
    ++linear_releases;
    return (FT_ERR_INTERNAL);
}
}

// MLAG-146
FT_TEST(test_math_vector2_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    return (1);
}

// MLAG-147
FT_TEST(test_math_vector2_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-148
FT_TEST(test_math_vector2_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._x_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._y_component);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-150
FT_TEST(test_math_vector3_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    return (1);
}

// MLAG-151
FT_TEST(test_math_vector3_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-152
FT_TEST(test_math_vector3_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._x_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._y_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._z_component);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-154
FT_TEST(test_math_vector4_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    return (1);
}

// MLAG-155
FT_TEST(test_math_vector4_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-156
FT_TEST(test_math_vector4_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._x_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._y_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._z_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._w_component);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-158
FT_TEST(test_math_matrix2_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 2));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    return (1);
}

// MLAG-159
FT_TEST(test_math_matrix2_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-160
FT_TEST(test_math_matrix2_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[1][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-162
FT_TEST(test_math_matrix3_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 2, 0, 0, 0, 2));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    return (1);
}

// MLAG-163
FT_TEST(test_math_matrix3_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 2, 0, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-164
FT_TEST(test_math_matrix3_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 2, 0, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[2][2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-166
FT_TEST(test_math_matrix4_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[3][3]);
    return (1);
}

// MLAG-167
FT_TEST(test_math_matrix4_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[3][3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-168
FT_TEST(test_math_matrix4_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(1, owner._m[3][3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-170
FT_TEST(test_math_quaternion_mutex_native_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    return (1);
}

// MLAG-171
FT_TEST(test_math_quaternion_mutex_disable_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// MLAG-172
FT_TEST(test_math_quaternion_mutex_destroy_reported_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1, 2, 2, 4));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    linear_target = owner._mutex;
    linear_releases = 0;
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    pt_recursive_mutex_after_destroy_for_test = linear_release_error;
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    linear_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1, linear_releases);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, owner._w_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._x_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._y_component);
    FT_ASSERT_DOUBLE_EQ(0.0, owner._z_component);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}
