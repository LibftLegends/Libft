#include "../test_internal.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_template_shared_ptr_copy_assignment_lock_failure_preserves_values_and_counts)
{
    ft_sharedptr<uint32_t> source(new uint32_t(101U));
    ft_sharedptr<uint32_t> destination(new uint32_t(202U));
    uint32_t *source_pointer = source.get();
    uint32_t *destination_pointer = destination.get();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(1, destination.use_count());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    destination = source;
    const int32_t assignment_error = destination.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);

    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, assignment_error);
    FT_ASSERT_EQ(source_pointer, source.get());
    FT_ASSERT_EQ(destination_pointer, destination.get());
    FT_ASSERT(source.get() != ft_nullptr);
    FT_ASSERT(destination.get() != ft_nullptr);
    FT_ASSERT_EQ(101U, *source.get());
    FT_ASSERT_EQ(202U, *destination.get());
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(1, destination.use_count());

    destination = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(source_pointer, destination.get());
    FT_ASSERT(destination.get() != ft_nullptr);
    FT_ASSERT_EQ(101U, *destination.get());
    FT_ASSERT_EQ(2, source.use_count());
    FT_ASSERT_EQ(2, destination.use_count());
    return (1);
}

FT_TEST(test_template_shared_ptr_swap_lock_failure_preserves_values_and_counts)
{
    ft_sharedptr<uint32_t> first(new uint32_t(303U));
    ft_sharedptr<uint32_t> second(new uint32_t(404U));
    uint32_t *first_pointer = first.get();
    uint32_t *second_pointer = second.get();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.enable_thread_safety());
    FT_ASSERT_EQ(1, first.use_count());
    FT_ASSERT_EQ(1, second.use_count());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    first.swap(second);
    const int32_t swap_error = first.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);

    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, swap_error);
    FT_ASSERT_EQ(first_pointer, first.get());
    FT_ASSERT_EQ(second_pointer, second.get());
    FT_ASSERT(first.get() != ft_nullptr);
    FT_ASSERT(second.get() != ft_nullptr);
    FT_ASSERT_EQ(303U, *first.get());
    FT_ASSERT_EQ(404U, *second.get());
    FT_ASSERT_EQ(1, first.use_count());
    FT_ASSERT_EQ(1, second.use_count());

    first.swap(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(second_pointer, first.get());
    FT_ASSERT_EQ(first_pointer, second.get());
    FT_ASSERT(first.get() != ft_nullptr);
    FT_ASSERT(second.get() != ft_nullptr);
    FT_ASSERT_EQ(404U, *first.get());
    FT_ASSERT_EQ(303U, *second.get());
    FT_ASSERT_EQ(1, first.use_count());
    FT_ASSERT_EQ(1, second.use_count());
    return (1);
}
