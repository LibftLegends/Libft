#include "../test_internal.hpp"
#include "../../Modules/Template/unique_ptr.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

struct unique_ptr_reset_counter
{
    int32_t *_destructor_count;

    explicit unique_ptr_reset_counter(int32_t *destructor_count)
        : _destructor_count(destructor_count)
    {
        return ;
    }

    ~unique_ptr_reset_counter()
    {
        *this->_destructor_count += 1;
        return ;
    }
};

static ft_uniqueptr<int> g_unique_ptr_uninitialised_self_move;

static void unique_ptr_uninitialised_self_move_operation(void)
{
    (void)g_unique_ptr_uninitialised_self_move.move(
        g_unique_ptr_uninitialised_self_move);
    return ;
}

FT_TEST(test_ft_uniqueptr_move_constructor_rebuilds_mutex)
{
    ft_uniqueptr<int> source_pointer(new int(42));
    ft_bool moved_lock_acquired;

    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT(source_pointer.is_thread_safe());
    ft_uniqueptr<int> moved_pointer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_pointer.move(source_pointer));
    FT_ASSERT(moved_pointer.is_thread_safe());
    moved_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, moved_pointer.lock(&moved_lock_acquired));
    FT_ASSERT(moved_lock_acquired);
    FT_ASSERT_EQ(42, *moved_pointer);
    moved_pointer.unlock(moved_lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_pointer.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_pointer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_pointer.destroy());
    return (1);
}

FT_TEST(test_ft_uniqueptr_move_assignment_rebuilds_mutex)
{
    ft_uniqueptr<int> destination_pointer(new int(1));
    ft_uniqueptr<int> source_pointer(new int(9));
    ft_bool destination_lock_acquired;
    ft_bool source_lock_acquired;

    FT_ASSERT_EQ(0, destination_pointer.enable_thread_safety());
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT(destination_pointer.is_thread_safe());
    FT_ASSERT(source_pointer.is_thread_safe());

    destination_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, destination_pointer.lock(&destination_lock_acquired));
    FT_ASSERT(destination_lock_acquired);
    destination_pointer.unlock(destination_lock_acquired);

    destination_pointer = ft_move(source_pointer);

    FT_ASSERT(destination_pointer.is_thread_safe());
    FT_ASSERT_EQ(9, *destination_pointer);
    destination_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, destination_pointer.lock(&destination_lock_acquired));
    FT_ASSERT(destination_lock_acquired);
    FT_ASSERT_EQ(9, *destination_pointer);
    destination_pointer.unlock(destination_lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_pointer.initialize());
    FT_ASSERT_EQ(false, source_pointer.is_thread_safe());
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT(source_pointer.is_thread_safe());
    source_pointer.reset(new int(5));
    source_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, source_pointer.lock(&source_lock_acquired));
    FT_ASSERT(source_lock_acquired);
    FT_ASSERT_EQ(5, *source_pointer);
    source_pointer.unlock(source_lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_pointer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_pointer.destroy());
    return (1);
}

FT_TEST(test_ft_uniqueptr_reset_same_pointer_preserves_object)
{
    int32_t destructor_count;
    unique_ptr_reset_counter *managed_pointer;
    ft_uniqueptr<unique_ptr_reset_counter> unique_pointer;

    destructor_count = 0;
    managed_pointer = new unique_ptr_reset_counter(&destructor_count);
    unique_pointer.initialize(managed_pointer);
    unique_pointer.reset(managed_pointer);
    if (destructor_count != 0)
        (void)unique_pointer.release();
    FT_ASSERT_EQ(0, destructor_count);
    FT_ASSERT_EQ(managed_pointer, unique_pointer.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.destroy());
    FT_ASSERT_EQ(1, destructor_count);
    return (1);
}

FT_TEST(test_ft_uniqueptr_uninitialised_self_move_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        unique_ptr_uninitialised_self_move_operation));
    return (1);
}

FT_TEST(test_ft_uniqueptr_get_error_is_valid_after_destroy)
{
    ft_uniqueptr<int> unique_pointer(new int(7));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    return (1);
}

struct pointer_array_element
{
    static int32_t attempts;
    static int32_t destructions;
    static int32_t fail_on_attempt;

    pointer_array_element()
    {
        ++attempts;
        if (attempts == fail_on_attempt)
            throw std::bad_alloc();
    }

    explicit pointer_array_element(int32_t)
    {
        throw FT_ERR_INVALID_ARGUMENT;
    }

    ~pointer_array_element()
    {
        ++destructions;
    }
};

int32_t pointer_array_element::attempts = 0;
int32_t pointer_array_element::destructions = 0;
int32_t pointer_array_element::fail_on_attempt = 0;

template <typename Pointer>
static int32_t check_pointer_array_construction_rollback()
{
    Pointer owner;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    pointer_array_element::attempts = 0;
    pointer_array_element::destructions = 0;
    pointer_array_element::fail_on_attempt = 2;
    const int32_t failure = owner.initialize(static_cast<ft_size_t>(3));
    const int32_t failure_error = owner.get_error();
    const int32_t failed_constructions = pointer_array_element::attempts;
    const int32_t partial_destructions = pointer_array_element::destructions;
    const ft_size_t first_allocation_attempts = controller.allocation_attempts;
    const ft_size_t slots_after_failure = controller.allocation_slots;
    pointer_array_element::fail_on_attempt = 0;
    const int32_t retry = owner.initialize(static_cast<ft_size_t>(3));
    const int32_t cleanup = owner.destroy();
    const ft_size_t slots_after_cleanup = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(failure, failure_error);
    FT_ASSERT_EQ(2, failed_constructions);
    FT_ASSERT_EQ(1, partial_destructions);
    FT_ASSERT_EQ(1U, first_allocation_attempts);
    FT_ASSERT_EQ(0U, slots_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(4, pointer_array_element::destructions);
    FT_ASSERT_EQ(0U, slots_after_cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_ft_uniqueptr_array_constructor_failure_releases_partial_array)
{
    return (check_pointer_array_construction_rollback<ft_uniqueptr<pointer_array_element>>());
}

FT_TEST(test_ft_sharedptr_array_constructor_failure_releases_partial_array)
{
    return (check_pointer_array_construction_rollback<ft_sharedptr<pointer_array_element>>());
}

FT_TEST(test_ft_uniqueptr_value_constructor_exception_reports_error)
{
    ft_uniqueptr<pointer_array_element> owner;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_value(7));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_ft_sharedptr_array_count_failure_releases_all_elements)
{
    ft_sharedptr<pointer_array_element> owner;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    pointer_array_element::attempts = 0;
    pointer_array_element::destructions = 0;
    pointer_array_element::fail_on_attempt = 0;
    const int32_t inject_status = test_cma_failure_controller_fail_after(controller,
        TEST_CMA_FAILURE_ALLOCATE, 1U);
    const int32_t failure = owner.initialize(static_cast<ft_size_t>(3));
    const int32_t failure_error = owner.get_error();
    const ft_size_t attempts = controller.allocation_attempts;
    const ft_size_t slots_after_failure = controller.allocation_slots;
    const int32_t constructions = pointer_array_element::attempts;
    const int32_t destructions = pointer_array_element::destructions;
    const int32_t retry = owner.initialize(static_cast<ft_size_t>(3));
    const int32_t cleanup = owner.destroy();
    const ft_size_t slots_after_cleanup = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inject_status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(failure, failure_error);
    FT_ASSERT_EQ(2U, attempts);
    FT_ASSERT_EQ(0U, slots_after_failure);
    FT_ASSERT_EQ(3, constructions);
    FT_ASSERT_EQ(3, destructions);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, slots_after_cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

template <typename Pointer>
static int32_t check_pointer_move_lock_failure()
{
    Pointer source(new uint32_t(12));
    Pointer destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.lock(ft_nullptr));
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_MUTEX_ALREADY_LOCKED);
    const int32_t move_status = destination.move(source);
    const int32_t move_error = destination.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, move_status);
    FT_ASSERT_EQ(move_status, move_error);
    FT_ASSERT_EQ(12U, *source.get());
    ft_bool lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock(&lock_acquired));
    const int32_t busy_status = destination.move(source);
    if (busy_status == FT_ERR_SUCCESS)
        destination.unlock(lock_acquired);
    else
        source.unlock(lock_acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, busy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_TRUE, destination.is_thread_safe());
    FT_ASSERT_EQ(12U, *destination.get());
    return (1);
}

FT_TEST(test_ft_uniqueptr_move_source_lock_failure_can_retry)
{
    return (check_pointer_move_lock_failure<ft_uniqueptr<uint32_t>>());
}

FT_TEST(test_ft_sharedptr_move_source_lock_failure_can_retry)
{
    return (check_pointer_move_lock_failure<ft_sharedptr<uint32_t>>());
}
