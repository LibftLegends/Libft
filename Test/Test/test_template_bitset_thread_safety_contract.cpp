#include "../test_internal.hpp"
#include "../../Modules/CPP_class/bitset.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_template_bitset_thread_safety_contract_enable_disable)
{
    ft_bitset bitset_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize(10));
    FT_ASSERT_EQ(FT_FALSE, bitset_value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, bitset_value.is_thread_safe());
    bitset_value.set(2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    bitset_value.set(7);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.get_error());
    FT_ASSERT_EQ(FT_TRUE, bitset_value.test(2));
    FT_ASSERT_EQ(FT_TRUE, bitset_value.test(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, bitset_value.is_thread_safe());
    return (1);
}

FT_TEST(test_template_bitset_thread_safety_contract_out_of_range_sets_error)
{
    ft_bitset bitset_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bitset_value.initialize(6));
    bitset_value.set(10);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bitset_value.get_error());
    return (1);
}

FT_TEST(test_template_bitset_move_constructor_preserves_thread_safety)
{
    ft_bitset source_value(12);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.enable_thread_safety());
    source_value.set(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.get_error());
    source_value.set(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.get_error());

    ft_bitset moved_value(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_value.move(source_value));

    FT_ASSERT_EQ(FT_TRUE, moved_value.is_thread_safe());
    FT_ASSERT_EQ(FT_TRUE, moved_value.test(3));
    FT_ASSERT_EQ(FT_TRUE, moved_value.test(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_value.destroy());
    return (1);
}

FT_TEST(test_template_bitset_move_method_preserves_thread_safety)
{
    ft_bitset source_value(12);
    ft_bitset destination_value(0);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.enable_thread_safety());
    source_value.set(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.get_error());
    source_value.set(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_value.move(source_value));
    FT_ASSERT_EQ(FT_TRUE, destination_value.is_thread_safe());
    FT_ASSERT_EQ(FT_TRUE, destination_value.test(1));
    FT_ASSERT_EQ(FT_TRUE, destination_value.test(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_value.destroy());
    return (1);
}

FT_TEST(test_ft_bitset_busy_teardown_leaves_lock_and_data_for_retry)
{
    ft_bitset bits;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.initialize(12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.enable_thread_safety());
    bits.set(5);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bits.lock(ft_nullptr));
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.lock(&acquired));
    FT_ASSERT_EQ(FT_TRUE, acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, bits.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, bits.destroy());
    bits.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.get_error());
    bits.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, bits.get_error());
    FT_ASSERT_EQ(FT_TRUE, bits.is_thread_safe());
    FT_ASSERT_EQ(FT_TRUE, bits.test(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bits.initialize());
    FT_ASSERT_EQ(12U, bits.size());
    FT_ASSERT_EQ(FT_FALSE, bits.test(5));
    return (1);
}

FT_TEST(test_ft_bitset_move_rejects_callers_source_lock)
{
    ft_bitset source;
    ft_bitset destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    source.set(4);
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock(&acquired));
    const int32_t move_status = destination.move(source);
    const int32_t move_error = destination.get_error();
    if (move_status == FT_ERR_SUCCESS)
        destination.unlock(acquired);
    else
        source.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, move_status);
    FT_ASSERT_EQ(move_status, move_error);
    FT_ASSERT_EQ(FT_TRUE, source.test(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_TRUE, destination.test(4));
    return (1);
}

FT_TEST(test_ft_bitset_copy_and_move_report_exact_source_lock_failures)
{
    ft_bitset source;
    ft_bitset copy;
    ft_bitset moved;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    source.set(4);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_MUTEX_ALREADY_LOCKED);
    const int32_t copy_status = copy.initialize(source);
    const int32_t copy_error = copy.get_error();
    const int32_t move_status = moved.move(source);
    const int32_t move_error = moved.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, copy_status);
    FT_ASSERT_EQ(copy_status, copy_error);
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, move_status);
    FT_ASSERT_EQ(move_status, move_error);
    FT_ASSERT_EQ(FT_TRUE, source.test(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    FT_ASSERT_EQ(FT_TRUE, copy.test(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(source));
    FT_ASSERT_EQ(FT_TRUE, moved.test(4));
    return (1);
}
