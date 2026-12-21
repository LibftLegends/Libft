#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/ft_cubic_spline.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"

static int32_t check_spline_build_failure(ft_size_t failure_call,
    ft_size_t expected_size)
{
    ft_vector<double> knots;
    ft_vector<double> samples;
    test_cma_failure_controller controller;
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.initialize());
    while (index < 64)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(static_cast<double>(index)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(static_cast<double>(2 * index + 1)));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, failure_call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    ft_cubic_spline *spline = ft_cubic_spline_build(knots, samples);
    const ft_bool rejected = spline == ft_nullptr;
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t remaining = controller.allocation_slots;
    delete spline;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(rejected);
    FT_ASSERT_EQ(failure_call, controller.allocation_attempts);
    FT_ASSERT_EQ(expected_size, failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(0U, remaining);

    spline = ft_cubic_spline_build(knots, samples);
    FT_ASSERT(spline != ft_nullptr);
    const double result = ft_cubic_spline_evaluate(*spline, 0.5);
    delete spline;
    FT_ASSERT_DOUBLE_EQ(2.0, result);
    return (1);
}

FT_TEST(test_math_spline_rollback_owner)
{
    return (check_spline_build_failure(1, sizeof(ft_cubic_spline)));
}

FT_TEST(test_math_spline_rollback_knot_copy)
{
    return (check_spline_build_failure(2, 64 * sizeof(double)));
}

FT_TEST(test_math_spline_rollback_sample_copy)
{
    return (check_spline_build_failure(3, 64 * sizeof(double)));
}

FT_TEST(test_math_spline_rollback_first_order)
{
    return (check_spline_build_failure(4, 63 * sizeof(double)));
}

FT_TEST(test_math_spline_rollback_second_order)
{
    return (check_spline_build_failure(5, 64 * sizeof(double)));
}

FT_TEST(test_math_spline_rollback_third_order)
{
    return (check_spline_build_failure(6, 63 * sizeof(double)));
}

FT_TEST(test_math_spline_rollback_workspace)
{
    return (check_spline_build_failure(7, 192 * sizeof(double)));
}

FT_TEST(test_math_bezier_rollback_working_copy)
{
    ft_vector<double> controls;
    test_cma_failure_controller controller;
    ft_size_t index = 0;
    double result = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.initialize());
    while (index < 16)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.push_back(static_cast<double>(index)));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    const int32_t status = math_bezier_evaluate(controls, 0.5, result);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(16 * sizeof(double), failure.size);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_DOUBLE_EQ(0.0, result);
    FT_ASSERT_EQ(16U, controls.size());
    index = 0;
    while (index < 16)
    {
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index), controls[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_bezier_evaluate(controls, 0.5, result));
    FT_ASSERT_DOUBLE_EQ(7.5, result);
    return (1);
}
