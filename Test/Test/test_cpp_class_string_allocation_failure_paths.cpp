#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static ft_bool test_cpp_class_string_controller_owns_pointer(
    const test_cma_failure_controller &controller, const void *memory_pointer)
{
    ft_size_t allocation_index;

    if (memory_pointer == ft_nullptr)
        return (FT_FALSE);
    allocation_index = 0U;
    while (allocation_index < controller.allocation_slots)
    {
        if (controller.allocations[allocation_index].memory_pointer
            == memory_pointer)
            return (FT_TRUE);
        allocation_index += 1U;
    }
    return (FT_FALSE);
}

FT_TEST(test_cpp_class_string_append_reports_allocation_failure)
{
    const char PRIOR_TEXT[] = "base";
    const char APPEND_TEXT[] = " + growth that requires allocation";
    const char EXPECTED_TEXT[] = "base + growth that requires allocation";
    test_cma_failure_controller controller = {};
    ft_string string_value;
    ft_size_t reallocations_before_failure;
    ft_size_t failed_reallocation_attempts;
    ft_size_t allocation_slots_before_end;
    int32_t controller_initialize_status;
    int32_t controller_begin_status;
    int32_t string_initialize_status;
    int32_t fail_next_status;
    int32_t append_error;
    int32_t error_after_failure;
    int32_t retry_error;
    int32_t string_destroy_status;
    int32_t controller_end_status;
    ft_bool setup_reached_controller_storage;
    ft_bool growth_was_required;
    ft_bool value_unchanged_after_failure;
    ft_bool retry_value_matches_expected;

    reallocations_before_failure = 0U;
    failed_reallocation_attempts = 0U;
    allocation_slots_before_end = 0U;
    controller_initialize_status =
        test_cma_failure_controller_initialize(controller);
    controller_begin_status = FT_ERR_INVALID_STATE;
    string_initialize_status = FT_ERR_INVALID_STATE;
    fail_next_status = FT_ERR_INVALID_STATE;
    append_error = FT_ERR_INVALID_STATE;
    error_after_failure = FT_ERR_INVALID_STATE;
    retry_error = FT_ERR_INVALID_STATE;
    string_destroy_status = FT_ERR_INVALID_STATE;
    setup_reached_controller_storage = FT_FALSE;
    growth_was_required = FT_FALSE;
    value_unchanged_after_failure = FT_FALSE;
    retry_value_matches_expected = FT_FALSE;
    if (controller_initialize_status == FT_ERR_SUCCESS)
        controller_begin_status = test_cma_failure_controller_begin(controller);
    if (controller_begin_status == FT_ERR_SUCCESS)
    {
        string_initialize_status = string_value.initialize(PRIOR_TEXT);
        if (string_initialize_status == FT_ERR_SUCCESS)
        {
            setup_reached_controller_storage =
                test_cpp_class_string_controller_owns_pointer(controller,
                    string_value._data);
            if (string_value._capacity < sizeof(EXPECTED_TEXT) - 1U)
                growth_was_required = FT_TRUE;
            if (setup_reached_controller_storage == FT_TRUE
                && growth_was_required == FT_TRUE)
            {
                fail_next_status = test_cma_failure_controller_fail_next(
                    controller, TEST_CMA_FAILURE_REALLOCATE);
                reallocations_before_failure =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE);
                append_error = string_value.append(APPEND_TEXT);
                failed_reallocation_attempts =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE)
                    - reallocations_before_failure;
                error_after_failure = string_value.get_error();
                value_unchanged_after_failure = (string_value == PRIOR_TEXT);
                retry_error = string_value.append(APPEND_TEXT);
                retry_value_matches_expected = (string_value == EXPECTED_TEXT);
            }
        }
    }
    string_destroy_status = string_value.destroy();
    allocation_slots_before_end = controller.allocation_slots;
    controller_end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_begin_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, string_initialize_status);
    FT_ASSERT_EQ(FT_TRUE, setup_reached_controller_storage);
    FT_ASSERT_EQ(FT_TRUE, growth_was_required);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_next_status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, append_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error_after_failure);
    FT_ASSERT_EQ(1U, failed_reallocation_attempts);
    FT_ASSERT_EQ(FT_TRUE, value_unchanged_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_error);
    FT_ASSERT_EQ(FT_TRUE, retry_value_matches_expected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, string_destroy_status);
    FT_ASSERT_EQ(0U, allocation_slots_before_end);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_end_status);
    return (1);
}

FT_TEST(test_cpp_class_string_assign_reports_allocation_failure)
{
    const char PRIOR_TEXT[] = "x";
    const char ASSIGNED_TEXT[] = "01234567890123456789";
    test_cma_failure_controller controller = {};
    ft_string string_value;
    ft_size_t reallocations_before_failure;
    ft_size_t failed_reallocation_attempts;
    ft_size_t allocation_slots_before_end;
    int32_t controller_initialize_status;
    int32_t controller_begin_status;
    int32_t string_initialize_status;
    int32_t fail_next_status;
    int32_t assign_error;
    int32_t error_after_failure;
    int32_t retry_error;
    int32_t string_destroy_status;
    int32_t controller_end_status;
    ft_bool setup_reached_controller_storage;
    ft_bool growth_was_required;
    ft_bool value_unchanged_after_failure;
    ft_bool retry_value_matches_expected;

    reallocations_before_failure = 0U;
    failed_reallocation_attempts = 0U;
    allocation_slots_before_end = 0U;
    controller_initialize_status =
        test_cma_failure_controller_initialize(controller);
    controller_begin_status = FT_ERR_INVALID_STATE;
    string_initialize_status = FT_ERR_INVALID_STATE;
    fail_next_status = FT_ERR_INVALID_STATE;
    assign_error = FT_ERR_INVALID_STATE;
    error_after_failure = FT_ERR_INVALID_STATE;
    retry_error = FT_ERR_INVALID_STATE;
    string_destroy_status = FT_ERR_INVALID_STATE;
    setup_reached_controller_storage = FT_FALSE;
    growth_was_required = FT_FALSE;
    value_unchanged_after_failure = FT_FALSE;
    retry_value_matches_expected = FT_FALSE;
    if (controller_initialize_status == FT_ERR_SUCCESS)
        controller_begin_status = test_cma_failure_controller_begin(controller);
    if (controller_begin_status == FT_ERR_SUCCESS)
    {
        string_initialize_status = string_value.initialize(PRIOR_TEXT);
        if (string_initialize_status == FT_ERR_SUCCESS)
        {
            setup_reached_controller_storage =
                test_cpp_class_string_controller_owns_pointer(controller,
                    string_value._data);
            if (string_value._capacity < sizeof(ASSIGNED_TEXT) - 1U)
                growth_was_required = FT_TRUE;
            if (setup_reached_controller_storage == FT_TRUE
                && growth_was_required == FT_TRUE)
            {
                fail_next_status = test_cma_failure_controller_fail_next(
                    controller, TEST_CMA_FAILURE_REALLOCATE);
                reallocations_before_failure =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE);
                assign_error = string_value.assign(ASSIGNED_TEXT,
                    sizeof(ASSIGNED_TEXT) - 1U);
                failed_reallocation_attempts =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE)
                    - reallocations_before_failure;
                error_after_failure = string_value.get_error();
                value_unchanged_after_failure = (string_value == PRIOR_TEXT);
                retry_error = string_value.assign(ASSIGNED_TEXT,
                    sizeof(ASSIGNED_TEXT) - 1U);
                retry_value_matches_expected = (string_value == ASSIGNED_TEXT);
            }
        }
    }
    string_destroy_status = string_value.destroy();
    allocation_slots_before_end = controller.allocation_slots;
    controller_end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_begin_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, string_initialize_status);
    FT_ASSERT_EQ(FT_TRUE, setup_reached_controller_storage);
    FT_ASSERT_EQ(FT_TRUE, growth_was_required);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_next_status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, assign_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error_after_failure);
    FT_ASSERT_EQ(1U, failed_reallocation_attempts);
    FT_ASSERT_EQ(FT_TRUE, value_unchanged_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_error);
    FT_ASSERT_EQ(FT_TRUE, retry_value_matches_expected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, string_destroy_status);
    FT_ASSERT_EQ(0U, allocation_slots_before_end);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_end_status);
    return (1);
}

FT_TEST(test_cpp_class_string_plus_proxy_failure_converts_to_string)
{
    const char LEFT_TEXT[] = "abcdefghijklmnopqrst";
    const char RIGHT_TEXT[] = "UVWXYZUVWXYZUVWXYZUVWXYZ";
    const char EXPECTED_TEXT[] =
        "abcdefghijklmnopqrstUVWXYZUVWXYZUVWXYZUVWXYZ";
    test_cma_failure_controller controller = {};
    ft_string left_value;
    ft_string right_value;
    ft_string result_value;
    ft_size_t reallocations_before_failure;
    ft_size_t failed_reallocation_attempts;
    ft_size_t allocation_slots_before_end;
    int32_t controller_initialize_status;
    int32_t controller_begin_status;
    int32_t left_initialize_status;
    int32_t right_initialize_status;
    int32_t fail_next_status;
    int32_t error_after_failure;
    int32_t retry_error;
    int32_t left_destroy_status;
    int32_t right_destroy_status;
    int32_t result_destroy_status;
    int32_t controller_end_status;
    ft_bool source_storage_is_controller_owned;
    ft_bool growth_was_required;
    ft_bool sources_unchanged_after_failure;
    ft_bool retry_value_matches_expected;

    reallocations_before_failure = 0U;
    failed_reallocation_attempts = 0U;
    allocation_slots_before_end = 0U;
    controller_initialize_status =
        test_cma_failure_controller_initialize(controller);
    controller_begin_status = FT_ERR_INVALID_STATE;
    left_initialize_status = FT_ERR_INVALID_STATE;
    right_initialize_status = FT_ERR_INVALID_STATE;
    fail_next_status = FT_ERR_INVALID_STATE;
    error_after_failure = FT_ERR_INVALID_STATE;
    retry_error = FT_ERR_INVALID_STATE;
    left_destroy_status = FT_ERR_INVALID_STATE;
    right_destroy_status = FT_ERR_INVALID_STATE;
    result_destroy_status = FT_ERR_INVALID_STATE;
    source_storage_is_controller_owned = FT_FALSE;
    growth_was_required = FT_FALSE;
    sources_unchanged_after_failure = FT_FALSE;
    retry_value_matches_expected = FT_FALSE;
    if (controller_initialize_status == FT_ERR_SUCCESS)
        controller_begin_status = test_cma_failure_controller_begin(controller);
    if (controller_begin_status == FT_ERR_SUCCESS)
    {
        left_initialize_status = left_value.initialize(LEFT_TEXT);
        right_initialize_status = right_value.initialize(RIGHT_TEXT);
        if (left_initialize_status == FT_ERR_SUCCESS
            && right_initialize_status == FT_ERR_SUCCESS)
        {
            source_storage_is_controller_owned =
                (test_cpp_class_string_controller_owns_pointer(controller,
                    left_value._data) == FT_TRUE
                    && test_cpp_class_string_controller_owns_pointer(controller,
                        right_value._data) == FT_TRUE);
            if (left_value._capacity < sizeof(EXPECTED_TEXT) - 1U)
                growth_was_required = FT_TRUE;
            if (source_storage_is_controller_owned == FT_TRUE
                && growth_was_required == FT_TRUE)
            {
                fail_next_status = test_cma_failure_controller_fail_next(
                    controller, TEST_CMA_FAILURE_REALLOCATE);
                reallocations_before_failure =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE);
                result_value = left_value + right_value;
                failed_reallocation_attempts =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE)
                    - reallocations_before_failure;
                error_after_failure = result_value.get_error();
                sources_unchanged_after_failure =
                    (left_value == LEFT_TEXT && right_value == RIGHT_TEXT);
                result_value = left_value + right_value;
                retry_error = result_value.get_error();
                retry_value_matches_expected = (result_value == EXPECTED_TEXT);
            }
        }
    }
    left_destroy_status = left_value.destroy();
    right_destroy_status = right_value.destroy();
    result_destroy_status = result_value.destroy();
    allocation_slots_before_end = controller.allocation_slots;
    controller_end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_begin_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right_initialize_status);
    FT_ASSERT_EQ(FT_TRUE, source_storage_is_controller_owned);
    FT_ASSERT_EQ(FT_TRUE, growth_was_required);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_next_status);
    FT_ASSERT_EQ(1U, failed_reallocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error_after_failure);
    FT_ASSERT_EQ(FT_TRUE, sources_unchanged_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_error);
    FT_ASSERT_EQ(FT_TRUE, retry_value_matches_expected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result_destroy_status);
    FT_ASSERT_EQ(0U, allocation_slots_before_end);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_end_status);
    return (1);
}

FT_TEST(test_cpp_class_string_substr_failure_returns_null)
{
    const char SOURCE_TEXT[] = "01234567890123456789";
    const char SUBSTRING_TEXT[] = "0123456789";
    test_cma_failure_controller controller = {};
    ft_string string_value;
    ft_string *substring;
    ft_size_t allocations_before_failure;
    ft_size_t failed_allocation_attempts;
    ft_size_t allocation_slots_before_end;
    int32_t controller_initialize_status;
    int32_t controller_begin_status;
    int32_t string_initialize_status;
    int32_t fail_next_status;
    int32_t error_after_failure;
    int32_t source_destroy_status;
    int32_t substring_destroy_status;
    int32_t controller_end_status;
    ft_bool source_storage_is_controller_owned;
    ft_bool failed_substring_was_null;
    ft_bool source_unchanged_after_failure;
    ft_bool retry_substring_matches_expected;

    substring = ft_nullptr;
    allocations_before_failure = 0U;
    failed_allocation_attempts = 0U;
    allocation_slots_before_end = 0U;
    controller_initialize_status =
        test_cma_failure_controller_initialize(controller);
    controller_begin_status = FT_ERR_INVALID_STATE;
    string_initialize_status = FT_ERR_INVALID_STATE;
    fail_next_status = FT_ERR_INVALID_STATE;
    error_after_failure = FT_ERR_INVALID_STATE;
    source_destroy_status = FT_ERR_INVALID_STATE;
    substring_destroy_status = FT_ERR_INVALID_STATE;
    controller_end_status = FT_ERR_INVALID_STATE;
    source_storage_is_controller_owned = FT_FALSE;
    failed_substring_was_null = FT_FALSE;
    source_unchanged_after_failure = FT_FALSE;
    retry_substring_matches_expected = FT_FALSE;
    if (controller_initialize_status == FT_ERR_SUCCESS)
        controller_begin_status = test_cma_failure_controller_begin(controller);
    if (controller_begin_status == FT_ERR_SUCCESS)
    {
        string_initialize_status = string_value.initialize(SOURCE_TEXT);
        if (string_initialize_status == FT_ERR_SUCCESS)
        {
            source_storage_is_controller_owned =
                test_cpp_class_string_controller_owns_pointer(controller,
                    string_value._data);
            if (source_storage_is_controller_owned == FT_TRUE)
            {
                fail_next_status = test_cma_failure_controller_fail_next(
                    controller, TEST_CMA_FAILURE_ALLOCATE);
                allocations_before_failure =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_ALLOCATE);
                substring = string_value.substr(0U, 10U);
                failed_allocation_attempts =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_ALLOCATE)
                    - allocations_before_failure;
                error_after_failure = string_value.get_error();
                if (substring == ft_nullptr)
                    failed_substring_was_null = FT_TRUE;
                source_unchanged_after_failure = (string_value == SOURCE_TEXT);
                substring = string_value.substr(0U, 10U);
                if (substring != ft_nullptr)
                    retry_substring_matches_expected =
                        (*substring == SUBSTRING_TEXT);
            }
        }
    }
    if (substring != ft_nullptr)
    {
        substring_destroy_status = substring->destroy();
        delete substring;
        substring = ft_nullptr;
    }
    source_destroy_status = string_value.destroy();
    allocation_slots_before_end = controller.allocation_slots;
    controller_end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_begin_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, string_initialize_status);
    FT_ASSERT_EQ(FT_TRUE, source_storage_is_controller_owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_next_status);
    FT_ASSERT_EQ(1U, failed_allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error_after_failure);
    FT_ASSERT_EQ(FT_TRUE, failed_substring_was_null);
    FT_ASSERT_EQ(FT_TRUE, source_unchanged_after_failure);
    FT_ASSERT_EQ(FT_TRUE, retry_substring_matches_expected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, substring_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_destroy_status);
    FT_ASSERT_EQ(0U, allocation_slots_before_end);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_end_status);
    return (1);
}
