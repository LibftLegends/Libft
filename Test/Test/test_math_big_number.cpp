#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Math/math_interval.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#define INIT_BIG_NUMBER(number) FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize())

static void destroy_big_number_result(ft_big_number *number)
{
    if (number == ft_nullptr)
        return ;
    (void)number->destroy();
    delete number;
    return ;
}

// MATH-IC-01
FT_TEST(test_math_big_gcd_both_zero_status)
{
    ft_big_number left;
    ft_big_number right;
    INIT_BIG_NUMBER(left);
    INIT_BIG_NUMBER(right);
    int32_t status = FT_ERR_INTERNAL;
    ft_big_number *result = math_big_gcd(left, right, status);
    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = std::strcmp(result->c_str(), "0");
    destroy_big_number_result(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_math_big_gcd_large_operands)
{
    ft_big_number first_number;
    ft_big_number second_number;

    INIT_BIG_NUMBER(first_number);
    INIT_BIG_NUMBER(second_number);

    first_number.assign("123456789012345678901234567890");
    second_number.assign("987654321098765432109876543210");

    ft_big_number *gcd_value;

    gcd_value = math_big_gcd(first_number, second_number);
    FT_ASSERT(gcd_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(gcd_value->c_str(), "9000000000900000000090"));

    ft_big_number negative_first_number;
    ft_big_number negative_second_number;

    INIT_BIG_NUMBER(negative_first_number);
    INIT_BIG_NUMBER(negative_second_number);

    negative_first_number.assign("-123456789012345678901234567890");
    negative_second_number.assign("-987654321098765432109876543210");

    ft_big_number *negative_gcd_value;

    negative_gcd_value = math_big_gcd(negative_first_number,
        negative_second_number);
    FT_ASSERT(negative_gcd_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(negative_gcd_value->c_str(),
        "9000000000900000000090"));
    destroy_big_number_result(gcd_value);
    destroy_big_number_result(negative_gcd_value);
    return (1);
}

FT_TEST(test_math_big_lcm_large_operands)
{
    ft_big_number first_number;
    ft_big_number second_number;

    INIT_BIG_NUMBER(first_number);
    INIT_BIG_NUMBER(second_number);

    first_number.assign("123456789012345678901234567890");
    second_number.assign("987654321098765432109876543210");

    ft_big_number *lcm_value;

    lcm_value = math_big_lcm(first_number, second_number);
    FT_ASSERT(lcm_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(lcm_value->c_str(),
        "13548070124980948012498094801236261410"));

    ft_big_number negative_second_number;
    INIT_BIG_NUMBER(negative_second_number);

    negative_second_number.assign("-987654321098765432109876543210");

    ft_big_number *mixed_lcm_value;

    mixed_lcm_value = math_big_lcm(first_number, negative_second_number);
    FT_ASSERT(mixed_lcm_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(mixed_lcm_value->c_str(),
        "13548070124980948012498094801236261410"));

    ft_big_number zero_number;
    INIT_BIG_NUMBER(zero_number);

    ft_big_number *zero_lcm_value;

    zero_lcm_value = math_big_lcm(first_number, zero_number);
    FT_ASSERT(zero_lcm_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(zero_lcm_value->c_str(), "0"));
    destroy_big_number_result(lcm_value);
    destroy_big_number_result(mixed_lcm_value);
    destroy_big_number_result(zero_lcm_value);
    return (1);
}

FT_TEST(test_math_big_gcd_and_lcm_normalize_signed_results)
{
    ft_big_number first;
    ft_big_number second;
    ft_big_number zero;
    INIT_BIG_NUMBER(first);
    INIT_BIG_NUMBER(second);
    INIT_BIG_NUMBER(zero);
    first.assign("-3647175416613920351978753101033344378685538538950467392342133666030");
    second.assign("5901253787014381058843742121224782001416869458843457462882945365313");
    ft_big_number *gcd = math_big_gcd(first, second);
    ft_big_number *lcm = math_big_lcm(first, second);
    ft_big_number *zero_gcd = math_big_gcd(zero, first);
    FT_ASSERT(gcd != ft_nullptr && lcm != ft_nullptr && zero_gcd != ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, gcd->is_negative());
    FT_ASSERT_EQ(FT_FALSE, lcm->is_negative());
    FT_ASSERT_EQ(FT_FALSE, zero_gcd->is_negative());
    FT_ASSERT_EQ(0, std::strcmp(gcd->c_str(), "928409183745670123450005432109876543219999111"));
    FT_ASSERT_EQ(0, std::strcmp(lcm->c_str(),
        "23182566605345719782496645043740923659288683912476847898713444982039038628515401016323490"));
    FT_ASSERT_EQ(0, std::strcmp(zero_gcd->c_str(), first.c_str()));
    destroy_big_number_result(gcd);
    destroy_big_number_result(lcm);
    destroy_big_number_result(zero_gcd);
    return (1);
}

FT_TEST(test_math_big_gcd_and_lcm_retry_after_failed_operand_copy)
{
    ft_big_number first;
    ft_big_number second;
    INIT_BIG_NUMBER(first);
    INIT_BIG_NUMBER(second);
    first.assign("3");
    char large_digits[161];
    std::memset(large_digits, '9', sizeof(large_digits) - 1U);
    large_digits[160] = '\0';
    second.assign(large_digits);
    ft_big_number *(*const calculate[])(const ft_big_number &,
        const ft_big_number &, int32_t &) = {math_big_gcd, math_big_lcm};
    ft_size_t index = 0;
    while (index < sizeof(calculate) / sizeof(calculate[0]))
    {
        test_cma_failure_controller controller = {};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
        int32_t object_error = FT_ERR_SUCCESS;
        const int32_t fail_object = test_cma_failure_controller_fail_next(controller,
            TEST_CMA_FAILURE_ALLOCATE);
        ft_big_number *missing = calculate[index](first, second, object_error);
        const ft_bool no_result = (missing == ft_nullptr);
        delete missing;
        const ft_size_t object_attempts = controller.allocation_attempts;
        const int32_t injection_status = test_cma_failure_controller_fail_after(controller,
            TEST_CMA_FAILURE_ALLOCATE, 2U);
        int32_t operation_error = FT_ERR_SUCCESS;
        ft_big_number *failed = calculate[index](first, second, operation_error);
        const ft_size_t attempts = controller.allocation_attempts - object_attempts;
        const ft_size_t failed_size = g_cma_malloc_failure_for_test.size;
        int32_t reported_error = FT_ERR_SUCCESS;
        ft_bool zero_result = FT_FALSE;
        if (failed != ft_nullptr)
        {
            reported_error = failed->get_error();
            zero_result = (std::strcmp(failed->c_str(), "0") == 0);
        }
        delete failed;
        const ft_size_t remaining_slots = controller.allocation_slots;
        const int32_t end_status = test_cma_failure_controller_end(controller);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_object);
        FT_ASSERT_EQ(FT_TRUE, no_result);
        FT_ASSERT_EQ(1U, object_attempts);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, object_error);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, injection_status);
        FT_ASSERT_EQ(3U, attempts);
        FT_ASSERT_EQ(sizeof(large_digits), failed_size);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, operation_error);
        FT_ASSERT_EQ(operation_error, reported_error);
        FT_ASSERT_EQ(FT_TRUE, zero_result);
        FT_ASSERT_EQ(0U, remaining_slots);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
        ++index;
    }
    ft_big_number *gcd = math_big_gcd(first, second);
    ft_big_number *lcm = math_big_lcm(first, second);
    FT_ASSERT(gcd != ft_nullptr && lcm != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(gcd->c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(lcm->c_str(), second.c_str()));
    destroy_big_number_result(gcd);
    destroy_big_number_result(lcm);
    return (1);
}

#undef INIT_BIG_NUMBER
