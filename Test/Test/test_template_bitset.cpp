#include "../test_internal.hpp"
#include "../../Modules/CPP_class/bitset.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static int bitset_expect_sigabrt(void (*operation)(void))
{
    return (test_expect_sigabrt_signal(operation));
}

static ft_bool g_bitset_get_error_returned = FT_FALSE;
static int32_t g_bitset_get_error_result = FT_ERR_SUCCESS;
static ft_bool g_bitset_get_error_str_returned = FT_FALSE;
static const char *g_bitset_get_error_str_result = ft_nullptr;
static ft_bitset g_bitset_lifecycle_object;

static void bitset_disable_thread_safety_uninitialised_operation(void)
{
    (void)g_bitset_lifecycle_object.disable_thread_safety();
    return ;
}

static void bitset_is_thread_safe_uninitialised_operation(void)
{
    (void)g_bitset_lifecycle_object.is_thread_safe();
    return ;
}

static void bitset_disable_thread_safety_destroyed_operation(void)
{
    (void)g_bitset_lifecycle_object.disable_thread_safety();
    return ;
}

static void bitset_is_thread_safe_destroyed_operation(void)
{
    (void)g_bitset_lifecycle_object.is_thread_safe();
    return ;
}

static void bitset_double_initialize_operation(void)
{
    (void)g_bitset_lifecycle_object.initialize(32);
    return ;
}

static void bitset_get_error_uninitialised_operation(void)
{
    ft_bitset bitset_value(8);

    g_bitset_get_error_result = bitset_value.get_error();
    g_bitset_get_error_returned = FT_TRUE;
    return ;
}

static void bitset_get_error_str_uninitialised_operation(void)
{
    ft_bitset bitset_value(8);

    g_bitset_get_error_str_result = bitset_value.get_error_str();
    g_bitset_get_error_str_returned = FT_TRUE;
    return ;
}

FT_TEST(test_ft_bitset_basic_operations)
{
    ft_bitset bitset_value(16);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize());

    FT_ASSERT_EQ(16UL, bitset_value.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.set(3);
    FT_ASSERT(bitset_value.test(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.set(7);
    FT_ASSERT(bitset_value.test(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.reset(3);
    FT_ASSERT_EQ(false, bitset_value.test(3));
    FT_ASSERT(bitset_value.test(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.flip(7);
    FT_ASSERT_EQ(false, bitset_value.test(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.set(0);
    bitset_value.clear();
    FT_ASSERT_EQ(false, bitset_value.test(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    return (1);
}

FT_TEST(test_ft_bitset_out_of_range_errors)
{
    ft_bitset bitset_value(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize());

    bitset_value.set(12);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bitset_value.get_error());

    FT_ASSERT_EQ(false, bitset_value.test(9));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bitset_value.get_error());

    bitset_value.reset(15);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bitset_value.get_error());

    bitset_value.set(4);
    FT_ASSERT(bitset_value.test(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    return (1);
}

FT_TEST(test_ft_bitset_clear_and_set)
{
    ft_bitset bitset_value(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize());

    bitset_value.set(1);
    bitset_value.set(8);
    FT_ASSERT(bitset_value.test(1));
    FT_ASSERT(bitset_value.test(8));

    bitset_value.clear();
    FT_ASSERT_EQ(false, bitset_value.test(1));
    FT_ASSERT_EQ(false, bitset_value.test(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());

    bitset_value.set(5);
    FT_ASSERT(bitset_value.test(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    return (1);
}

FT_TEST(test_ft_bitset_copy_across_blocks_preserves_bits)
{
    constexpr ft_size_t LAST_BIT = sizeof(ft_size_t) * CHAR_BIT * 2;
    ft_bitset source;
    ft_bitset destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(LAST_BIT + 1));
    source.set(0);
    source.set(LAST_BIT);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(LAST_BIT + 1, destination.size());
    FT_ASSERT_EQ(FT_TRUE, destination.test(0));
    FT_ASSERT_EQ(FT_FALSE, destination.test(LAST_BIT - 1));
    FT_ASSERT_EQ(FT_TRUE, destination.test(LAST_BIT));
    destination.reset(0);
    FT_ASSERT_EQ(FT_TRUE, source.test(0));
    return (1);
}

FT_TEST(test_ft_bitset_maximum_size_reports_allocation_failure)
{
    ft_bitset bitset_value;
    constexpr ft_size_t bits_per_block = sizeof(ft_size_t) * CHAR_BIT;
    constexpr ft_size_t expected_bytes =
        (FT_SYSTEM_SIZE_MAX / bits_per_block + 1U) * sizeof(ft_size_t);
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1);
    const int32_t result = bitset_value.initialize(FT_SYSTEM_SIZE_MAX);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_BITSET_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_BITSET_NO_MEMORY, bitset_value.get_error());
    FT_ASSERT_EQ(expected_bytes, failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize(1));
    FT_ASSERT_EQ(FT_FALSE, bitset_value.test(0));
    return (1);
}

FT_TEST(test_ft_bitset_zero_and_exact_block_boundaries)
{
    constexpr ft_size_t bits_per_block = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset bits;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.initialize());
    FT_ASSERT_EQ(0U, bits.size());
    bits.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.get_error());
    FT_ASSERT_EQ(FT_FALSE, bits.test(0));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bits.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.initialize(bits_per_block));
    bits.set(bits_per_block - 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.get_error());
    bits.flip(bits_per_block);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bits.get_error());
    FT_ASSERT_EQ(FT_TRUE, bits.test(bits_per_block - 1U));
    FT_ASSERT_EQ(FT_FALSE, bits.test(0));
    return (1);
}

FT_TEST(test_ft_bitset_copy_releases_destination_when_allocation_fails)
{
    constexpr ft_size_t last_bit = sizeof(ft_size_t) * CHAR_BIT;
    ft_bitset source;
    ft_bitset destination;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(last_bit + 1U));
    source.set(last_bit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t first_initialize = destination.initialize(8);
    const ft_size_t slots_before = controller.allocation_slots;
    const int32_t inject_status = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    const ft_size_t attempts_before = controller.allocation_attempts;
    const int32_t copy_status = destination.initialize(source);
    const int32_t copy_error = destination.get_error();
    const ft_size_t failed_attempts = controller.allocation_attempts - attempts_before;
    const ft_size_t slots_after = controller.allocation_slots;
    const ft_bool source_kept_bit = source.test(last_bit);
    const int32_t retry_status = destination.initialize(source);
    ft_bool retry_kept_bit = FT_FALSE;
    if (retry_status == FT_ERR_SUCCESS)
        retry_kept_bit = destination.test(last_bit);
    const int32_t destroy_status = destination.destroy();
    const ft_size_t remaining_slots = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_initialize);
    FT_ASSERT_EQ(1U, slots_before);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inject_status);
    FT_ASSERT_EQ(1U, failed_attempts);
    FT_ASSERT_EQ(FT_ERR_BITSET_NO_MEMORY, copy_status);
    FT_ASSERT_EQ(copy_status, copy_error);
    FT_ASSERT_EQ(0U, slots_after);
    FT_ASSERT_EQ(FT_TRUE, source_kept_bit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(FT_TRUE, retry_kept_bit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_status);
    FT_ASSERT_EQ(0U, remaining_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_ft_bitset_error_queries_follow_lifecycle_contract)
{
    ft_bitset bitset_value(8);

    g_bitset_get_error_returned = FT_FALSE;
    g_bitset_get_error_result = FT_ERR_SUCCESS;
    g_bitset_get_error_str_returned = FT_FALSE;
    g_bitset_get_error_str_result = ft_nullptr;
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_get_error_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_bitset_get_error_returned);
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_get_error_str_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_bitset_get_error_str_returned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    FT_ASSERT_EQ(0, ft_strcmp(bitset_value.get_error_str(),
        ft_strerror(FT_ERR_SUCCESS)));
    return (1);
}

FT_TEST(test_ft_bitset_thread_safety_guards_follow_lifecycle_contract)
{
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_disable_thread_safety_uninitialised_operation));
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_is_thread_safe_uninitialised_operation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.initialize(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_bitset_lifecycle_object.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_bitset_lifecycle_object.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, g_bitset_lifecycle_object.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.destroy());
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_disable_thread_safety_destroyed_operation));
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(
        bitset_is_thread_safe_destroyed_operation));
    return (1);
}

FT_TEST(test_ft_bitset_default_destroy_is_a_no_op)
{
    ft_bitset bitset_value(8);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize());
    FT_ASSERT_EQ(8UL, bitset_value.size());
    return (1);
}

static ft_bitset g_bitset_inactive_value;

FT_TEST(test_ft_bitset_inactive_data_and_lock_operations_abort)
{
    void (*const operations[])() = {
        []() { g_bitset_inactive_value.set(0); },
        []() { g_bitset_inactive_value.reset(0); },
        []() { g_bitset_inactive_value.flip(0); },
        []() { (void)g_bitset_inactive_value.test(0); },
        []() { (void)g_bitset_inactive_value.size(); },
        []() { g_bitset_inactive_value.clear(); },
        []() { (void)g_bitset_inactive_value.enable_thread_safety(); },
        []()
        {
            ft_bool acquired = FT_FALSE;
            (void)g_bitset_inactive_value.lock(&acquired);
        },
        []() { g_bitset_inactive_value.unlock(FT_FALSE); }
    };
    const ft_size_t operation_count = sizeof(operations) / sizeof(operations[0]);
    ft_size_t index = 0;
    while (index < operation_count)
    {
        FT_ASSERT_EQ(1, bitset_expect_sigabrt(operations[index]));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_inactive_value.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_inactive_value.destroy());
    index = 0;
    while (index < operation_count)
    {
        FT_ASSERT_EQ(1, bitset_expect_sigabrt(operations[index]));
        ++index;
    }
    return (1);
}

FT_TEST(test_ft_bitset_double_initialize_preserves_current_configuration)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.initialize(8));
    g_bitset_lifecycle_object.set(6);
    FT_ASSERT_EQ(1, bitset_expect_sigabrt(bitset_double_initialize_operation));
    FT_ASSERT_EQ(8UL, g_bitset_lifecycle_object.size());
    FT_ASSERT_EQ(FT_TRUE, g_bitset_lifecycle_object.test(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.initialize());
    FT_ASSERT_EQ(8UL, g_bitset_lifecycle_object.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bitset_lifecycle_object.destroy());
    return (1);
}
