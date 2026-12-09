#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Template/move.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#define INIT_BIG_NUMBER(number) FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize())

static void big_number_assign_uninitialised(ft_big_number &number)
{
    number.assign("1");
    return ;
}

static void big_number_append_uninitialised(ft_big_number &number)
{
    number.append("1");
    return ;
}

static void big_number_c_str_uninitialised(ft_big_number &number)
{
    (void)number.c_str();
    return ;
}

static void big_number_size_uninitialised(ft_big_number &number)
{
    (void)number.size();
    return ;
}

static ft_big_number g_big_number_inactive_value;

static void big_number_query_inactive_error()
{
    (void)g_big_number_inactive_value.get_error();
    return ;
}

static void big_number_query_inactive_error_string()
{
    (void)g_big_number_inactive_value.get_error_str();
    return ;
}

static void big_number_read_destroyed_value()
{
    (void)g_big_number_inactive_value.c_str();
    return ;
}

FT_TEST(test_big_number_error_state_is_per_initialized_receiver)
{
    ft_big_number initialized_number;
    INIT_BIG_NUMBER(initialized_number);
    initialized_number.assign("invalid");
    const char *error_string = initialized_number.get_error_str();

    {
        ft_big_number unrelated_default_number;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, initialized_number.get_error());
        FT_ASSERT_EQ(0, std::strcmp(error_string, initialized_number.get_error_str()));
    }

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, initialized_number.get_error());
    FT_ASSERT_EQ(0, std::strcmp(error_string, initialized_number.get_error_str()));
    {
        ft_big_number unrelated_initialized_number;
        INIT_BIG_NUMBER(unrelated_initialized_number);
        initialized_number.assign("invalid");
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, initialized_number.get_error());
    return (1);
}

FT_TEST(test_big_number_default_destroy_is_safe)
{
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, number._initialised_state);
    INIT_BIG_NUMBER(number);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, number._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.get_error());
    return (1);
}

FT_TEST(test_big_number_data_access_aborts_when_uninitialised)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_big_number>(
        big_number_assign_uninitialised));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_big_number>(
        big_number_append_uninitialised));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_big_number>(
        big_number_c_str_uninitialised));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_big_number>(
        big_number_size_uninitialised));
    return (1);
}

FT_TEST(test_big_number_error_queries_and_destroyed_access_follow_receiver_state)
{
    ft_big_number active;
    INIT_BIG_NUMBER(active);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(big_number_query_inactive_error));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(big_number_query_inactive_error_string));
    INIT_BIG_NUMBER(g_big_number_inactive_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_big_number_inactive_value.destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(big_number_read_destroyed_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_big_number_inactive_value.get_error());
    return (1);
}

FT_TEST(test_big_number_copy_initialize_releases_storage_and_retries)
{
    const char *digits = "1234567890123456789012345678901234567890";
    ft_big_number source;
    ft_big_number destination;
    test_cma_failure_controller controller = {};
    INIT_BIG_NUMBER(source);
    source.assign(digits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t first_initialize = destination.initialize();
    destination.assign("17");
    const ft_size_t slots_before = controller.allocation_slots;
    const int32_t inject_status = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    const ft_size_t attempts_before = controller.allocation_attempts;
    const int32_t copy_status = destination.initialize(source);
    const int32_t copy_error = destination.get_error();
    const uint8_t failed_state = destination._initialised_state;
    const ft_size_t copy_attempts = controller.allocation_attempts - attempts_before;
    const ft_size_t slots_after_failure = controller.allocation_slots;
    const ft_bool source_kept_digits = (std::strcmp(source.c_str(), digits) == 0);
    const int32_t retry_status = destination.initialize(source);
    ft_bool retry_kept_digits = FT_FALSE;
    if (retry_status == FT_ERR_SUCCESS)
        retry_kept_digits = (std::strcmp(destination.c_str(), digits) == 0);
    const int32_t destroy_status = destination.destroy();
    const ft_size_t slots_after_cleanup = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_initialize);
    FT_ASSERT_EQ(1U, slots_before);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inject_status);
    FT_ASSERT_EQ(1U, copy_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy_status);
    FT_ASSERT_EQ(copy_status, copy_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, failed_state);
    FT_ASSERT_EQ(0U, slots_after_failure);
    FT_ASSERT_EQ(FT_TRUE, source_kept_digits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(FT_TRUE, retry_kept_digits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_status);
    FT_ASSERT_EQ(0U, slots_after_cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_big_number_errno_resets_construction_and_assignment)
{
    {
        ft_big_number default_number;

        INIT_BIG_NUMBER(default_number);
    }

    ft_big_number seeded_number;
    INIT_BIG_NUMBER(seeded_number);

    seeded_number.assign("123");
    ft_big_number copied_number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied_number.initialize(seeded_number));

    ft_big_number moved_number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_number.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_number.move(copied_number));

    ft_big_number assign_target;
    INIT_BIG_NUMBER(assign_target);

    assign_target = seeded_number;

    assign_target = ft_move(moved_number);
    return (1);
}

FT_TEST(test_big_number_errno_resets_mutators)
{
    ft_big_number number;
    INIT_BIG_NUMBER(number);

    number.assign("4567");

    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.assign_base("1111", 2));

    number.append_digit('8');

    number.append("90");

    number.append_unsigned(12);

    number.trim_leading_zeros();

    number.reduce_to(3);

    number.clear();
    return (1);
}

FT_TEST(test_big_number_errno_resets_accessors)
{
    ft_big_number left_number;
    ft_big_number right_number;
    ft_big_number zero_number;

    INIT_BIG_NUMBER(left_number);
    INIT_BIG_NUMBER(right_number);
    INIT_BIG_NUMBER(zero_number);

    left_number.assign("50");
    right_number.assign("25");

    FT_ASSERT(left_number == left_number);

    FT_ASSERT(left_number != right_number);

    FT_ASSERT(left_number > right_number);

    FT_ASSERT(left_number >= right_number);

    FT_ASSERT(left_number >= left_number);

    FT_ASSERT(!(left_number < zero_number));

    FT_ASSERT(right_number <= left_number);

    FT_ASSERT_EQ(2, right_number.size());

    FT_ASSERT(!right_number.empty());

    FT_ASSERT(!right_number.is_negative());

    FT_ASSERT(right_number.is_positive());

    FT_ASSERT_EQ(0, std::strcmp(right_number.c_str(), "25"));
    return (1);
}

FT_TEST(test_big_number_errno_resets_arithmetic)
{
    ft_big_number left_number;
    ft_big_number right_number;
    ft_big_number base_number;
    ft_big_number exponent_number;
    ft_big_number modulus_number;

    INIT_BIG_NUMBER(left_number);
    INIT_BIG_NUMBER(right_number);
    INIT_BIG_NUMBER(base_number);
    INIT_BIG_NUMBER(exponent_number);
    INIT_BIG_NUMBER(modulus_number);

    left_number.assign("20");
    right_number.assign("5");
    base_number.assign("4");
    exponent_number.assign("3");
    modulus_number.assign("7");

    ft_big_number sum_number;
    sum_number = left_number + right_number;
    FT_ASSERT_EQ(0, std::strcmp(sum_number.c_str(), "25"));

    ft_big_number difference_number;
    difference_number = left_number - right_number;
    FT_ASSERT_EQ(0, std::strcmp(difference_number.c_str(), "15"));

    ft_big_number product_number;
    product_number = left_number * right_number;
    FT_ASSERT_EQ(0, std::strcmp(product_number.c_str(), "100"));

    ft_big_number quotient_number;
    quotient_number = left_number / right_number;
    FT_ASSERT_EQ(0, std::strcmp(quotient_number.c_str(), "4"));

    ft_big_number remainder_number;
    remainder_number = left_number % right_number;
    FT_ASSERT_EQ(0, std::strcmp(remainder_number.c_str(), "0"));

    ft_big_number *power_number = base_number.mod_pow(exponent_number, modulus_number);
    FT_ASSERT(power_number != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(power_number->c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, power_number->destroy());
    delete power_number;

    ft_string *base16_string = left_number.to_string_base(16);
    FT_ASSERT(base16_string != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base16_string->get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base16_string->destroy());
    delete base16_string;
    ft_big_number error_divisor;
    INIT_BIG_NUMBER(error_divisor);

    error_divisor.assign("0");
    ft_big_number error_quotient;
    error_quotient = left_number / error_divisor;
    FT_ASSERT_EQ(0, std::strcmp(error_quotient.c_str(), "0"));
    return (1);
}

FT_TEST(test_big_number_errno_resets_hex_helpers)
{
    ft_big_number number_value;

    INIT_BIG_NUMBER(number_value);
    number_value.assign("255");

    ft_string *hex_digits = big_number_to_hex_string(number_value);
    FT_ASSERT(hex_digits != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hex_digits->get_error());
    FT_ASSERT(*hex_digits == "FF");

    ft_big_number *parsed_value = big_number_from_hex_string(hex_digits->c_str());
    FT_ASSERT(parsed_value != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(parsed_value->c_str(), "255"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parsed_value->destroy());
    delete parsed_value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hex_digits->destroy());
    delete hex_digits;
    return (1);
}

#undef INIT_BIG_NUMBER
