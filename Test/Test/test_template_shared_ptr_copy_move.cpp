#include "../test_internal.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include <atomic>
#include <thread>
#ifndef LIBFT_TEST_BUILD
#endif

struct s_shared_lifetime_probe
{
    static uint32_t constructions;
    std::atomic<uint32_t> *destructions;

    s_shared_lifetime_probe();
    ~s_shared_lifetime_probe();
};

uint32_t s_shared_lifetime_probe::constructions = 0U;

s_shared_lifetime_probe::s_shared_lifetime_probe() : destructions(ft_nullptr)
{
    ++constructions;
    return ;
}

s_shared_lifetime_probe::~s_shared_lifetime_probe()
{
    if (this->destructions != ft_nullptr)
        this->destructions->fetch_add(1U);
    return ;
}

FT_TEST(test_ft_sharedptr_retained_visit_releases_array_after_handle_reset)
{
    std::atomic<uint32_t> destructions(0U);
    auto *array = new s_shared_lifetime_probe[2];
    array[0].destructions = &destructions;
    array[1].destructions = &destructions;
    ft_sharedptr<s_shared_lifetime_probe> handle(array, FT_TRUE, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.enable_thread_safety());

    ft_bool visited = FT_FALSE;
    uint32_t destroyed_during_visit = 2U;
    const int32_t result = handle.visit_retained(
        [&handle, &destructions, &visited, &destroyed_during_visit, array](
            s_shared_lifetime_probe &value) noexcept
        {
            visited = &value == array;
            handle.reset();
            destroyed_during_visit = destructions.load();
            return ;
        });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_TRUE, visited);
    FT_ASSERT_EQ(0U, destroyed_during_visit);
    FT_ASSERT_EQ(2U, destructions.load());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, handle.visit_retained(
        [&visited](s_shared_lifetime_probe &) noexcept
        {
            visited = FT_FALSE;
            return ;
        }));
    FT_ASSERT_EQ(FT_TRUE, visited);
    return (1);
}

FT_TEST(test_ft_sharedptr_retained_visit_propagates_handle_lock_failure)
{
    ft_sharedptr<uint32_t> handle(new uint32_t(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.enable_thread_safety());
    ft_bool visited = FT_FALSE;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = handle.visit_retained(
        [&visited](uint32_t &) noexcept
        {
            visited = FT_TRUE;
            return ;
        });
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_FALSE, visited);
    FT_ASSERT_EQ(1, handle.use_count());
    return (1);
}

FT_TEST(test_ft_sharedptr_const_retained_visit_keeps_object_alive)
{
    std::atomic<uint32_t> destructions(0U);
    auto *probe = new s_shared_lifetime_probe();
    probe->destructions = &destructions;
    ft_sharedptr<s_shared_lifetime_probe> owner(probe);
    const auto &read_only_owner = owner;
    uint32_t destroyed_during_visit = 1U;
    const int32_t result = read_only_owner.visit_retained(
        [&owner, &destroyed_during_visit](const s_shared_lifetime_probe &value) noexcept
        {
            owner.reset();
            destroyed_during_visit = value.destructions->load();
        });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0U, destroyed_during_visit);
    FT_ASSERT_EQ(1U, destructions.load());
    return (1);
}

FT_TEST(test_ft_sharedptr_proxies_and_concurrent_release_preserve_lifetime)
{
    std::atomic<uint32_t> destructions(0U);
    ft_sharedptr<s_shared_lifetime_probe> first(new s_shared_lifetime_probe());
    ft_sharedptr<s_shared_lifetime_probe> second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(first));
    const uint32_t constructions = s_shared_lifetime_probe::constructions;
    s_shared_lifetime_probe &value = *first;
    value.destructions = &destructions;
    const ft_sharedptr<s_shared_lifetime_probe> &const_second = second;
    const auto const_reference = *const_second;
    const s_shared_lifetime_probe &const_value = const_reference;
    FT_ASSERT_EQ(&value, &const_value);
    FT_ASSERT_EQ(constructions, s_shared_lifetime_probe::constructions);
    std::thread first_release([&first]()
    {
        first.reset();
        return ;
    });
    std::thread second_release([&second]()
    {
        second.reset();
        return ;
    });
    first_release.join();
    second_release.join();
    FT_ASSERT_EQ(1U, destructions.load());
    return (1);
}

FT_TEST(test_ft_sharedptr_alias_assignment_preserves_shared_array_and_wrapper_mutex)
{
    ft_sharedptr<uint32_t> source(new uint32_t[2]{17U, 29U}, FT_TRUE, 2U);
    ft_sharedptr<uint32_t> destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    destination = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT(destination.is_thread_safe());
    FT_ASSERT_EQ(2, destination.use_count());
    source.reset();
    FT_ASSERT_EQ(1, destination.use_count());
    FT_ASSERT_EQ(29U, static_cast<uint32_t &>(destination[1U]));
    return (1);
}

FT_TEST(test_ft_sharedptr_unique_counts_owners_and_self_reset_preserves_them)
{
    std::atomic<uint32_t> destructions(0U);
    auto *probe = new s_shared_lifetime_probe();
    probe->destructions = &destructions;
    ft_sharedptr<s_shared_lifetime_probe> owner(probe);
    ft_sharedptr<s_shared_lifetime_probe> alias;
    FT_ASSERT_EQ(FT_TRUE, owner.unique());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, alias.initialize(owner));
    FT_ASSERT_EQ(2, owner.use_count());
    FT_ASSERT_EQ(FT_FALSE, owner.unique());
    owner.reset(probe);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(2, owner.use_count());
    FT_ASSERT_EQ(0U, destructions.load());
    alias.reset();
    FT_ASSERT_EQ(FT_TRUE, owner.unique());
    owner.reset();
    FT_ASSERT_EQ(1U, destructions.load());
    FT_ASSERT_EQ(FT_FALSE, owner.unique());
    return (1);
}

FT_TEST(test_ft_sharedptr_failed_reset_preserves_existing_owner_and_can_retry)
{
    std::atomic<uint32_t> destructions(0U);
    auto *first = new s_shared_lifetime_probe();
    auto *replacement = new s_shared_lifetime_probe();
    first->destructions = &destructions;
    replacement->destructions = &destructions;
    ft_sharedptr<s_shared_lifetime_probe> owner(first);
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t inject_status = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    owner.reset(replacement);
    const int32_t error = owner.get_error();
    const ft_bool owner_preserved = (owner.get() == first);
    const ft_size_t attempts = controller.allocation_attempts;
    const uint32_t destructions_after_failure = destructions.load();
    owner.reset(replacement);
    const int32_t retry_error = owner.get_error();
    const ft_bool candidate_adopted = (owner.get() == replacement);
    const uint32_t destructions_after_retry = destructions.load();
    owner.reset();
    if (candidate_adopted == FT_FALSE)
        delete replacement;
    const ft_size_t remaining_slots = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inject_status);
    FT_ASSERT_EQ(1U, attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(FT_TRUE, owner_preserved);
    FT_ASSERT_EQ(0U, destructions_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_error);
    FT_ASSERT_EQ(FT_TRUE, candidate_adopted);
    FT_ASSERT_EQ(1U, destructions_after_retry);
    FT_ASSERT_EQ(2U, destructions.load());
    FT_ASSERT_EQ(0U, remaining_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_ft_sharedptr_failed_adoption_respects_caller_and_constructor_ownership)
{
    std::atomic<uint32_t> destructions(0U);
    auto *caller_owned = new s_shared_lifetime_probe();
    auto *constructor_owned = new s_shared_lifetime_probe();
    caller_owned->destructions = &destructions;
    constructor_owned->destructions = &destructions;
    ft_sharedptr<s_shared_lifetime_probe> owner;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t fail_initialize = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    const int32_t initialize_error = owner.initialize(caller_owned);
    const int32_t initialized_error = owner.get_error();
    const uint32_t destructions_after_initialize = destructions.load();
    if (initialize_error == FT_ERR_SUCCESS)
        (void)owner.destroy();
    else if (destructions_after_initialize == 0U)
        delete caller_owned;
    const ft_size_t first_attempts = controller.allocation_attempts;
    const int32_t fail_constructor = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    uint32_t destructions_during_constructor;
    {
        ft_sharedptr<s_shared_lifetime_probe> constructed(constructor_owned);
        destructions_during_constructor = destructions.load();
    }
    const ft_size_t second_attempts = controller.allocation_attempts - first_attempts;
    if (destructions.load() == 1U)
        delete constructor_owned;
    const ft_size_t remaining_slots = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_initialize);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_constructor);
    FT_ASSERT_EQ(1U, first_attempts);
    FT_ASSERT_EQ(1U, second_attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, initialize_error);
    FT_ASSERT_EQ(initialize_error, initialized_error);
    FT_ASSERT_EQ(0U, destructions_after_initialize);
    FT_ASSERT_EQ(2U, destructions_during_constructor);
    FT_ASSERT_EQ(2U, destructions.load());
    FT_ASSERT_EQ(0U, remaining_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_ft_sharedptr_busy_destroy_keeps_handle_until_unlock)
{
    ft_sharedptr<uint32_t> owner(new uint32_t(42));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&lock_acquired));
    FT_ASSERT_EQ(FT_TRUE, lock_acquired);
    const int32_t destroy_error = owner.destroy();
    if (destroy_error == FT_ERR_THREAD_BUSY)
        owner.unlock(lock_acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, destroy_error);
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(42U, *owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

FT_TEST(test_ft_sharedptr_copy_mutex_failure_keeps_source_available_for_retry)
{
    ft_sharedptr<uint32_t> source(new uint32_t(37));
    ft_sharedptr<uint32_t> copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const int32_t copy_status = copy.initialize(source);
    const int32_t copy_error = copy.get_error();
    const ft_bool reached_native_allocation = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy_status);
    FT_ASSERT_EQ(copy_status, copy_error);
    FT_ASSERT_EQ(FT_TRUE, reached_native_allocation);
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    FT_ASSERT_EQ(2, source.use_count());
    FT_ASSERT_EQ(37U, *copy.get());
    return (1);
}

FT_TEST(test_ft_sharedptr_copy_constructor_rebuilds_mutex)
{
    ft_sharedptr<int> source_pointer(new int(31));
    ft_sharedptr<int> copied_pointer;
    ft_bool source_lock_acquired;
    ft_bool copy_lock_acquired;

    source_lock_acquired = FT_FALSE;
    copy_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied_pointer.initialize(source_pointer));
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT_EQ(0, copied_pointer.enable_thread_safety());
    FT_ASSERT(source_pointer.is_thread_safe());
    FT_ASSERT(copied_pointer.is_thread_safe());
    FT_ASSERT_EQ(2, copied_pointer.use_count());
    FT_ASSERT_EQ(2, source_pointer.use_count());
    FT_ASSERT_EQ(0, source_pointer.lock(&source_lock_acquired));
    FT_ASSERT(source_lock_acquired);
    FT_ASSERT_EQ(0, copied_pointer.lock(&copy_lock_acquired));
    FT_ASSERT(copy_lock_acquired);
    FT_ASSERT_EQ(31, *source_pointer);
    FT_ASSERT_EQ(31, *copied_pointer);
    copied_pointer.unlock(copy_lock_acquired);
    source_pointer.unlock(source_lock_acquired);
    return (1);
}

FT_TEST(test_ft_sharedptr_copy_assignment_recreates_mutex)
{
    ft_sharedptr<int> source_pointer(new int(7));
    ft_sharedptr<int> destination_pointer(new int(3));
    ft_bool source_lock_acquired;
    ft_bool destination_lock_acquired;

    source_lock_acquired = FT_FALSE;
    destination_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT_EQ(0, destination_pointer.enable_thread_safety());
    FT_ASSERT(source_pointer.is_thread_safe());
    FT_ASSERT(destination_pointer.is_thread_safe());
    destination_pointer = source_pointer;
    FT_ASSERT(destination_pointer.is_thread_safe());
    FT_ASSERT(source_pointer.is_thread_safe());
    FT_ASSERT_EQ(2, destination_pointer.use_count());
    FT_ASSERT_EQ(2, source_pointer.use_count());
    FT_ASSERT_EQ(0, source_pointer.lock(&source_lock_acquired));
    FT_ASSERT(source_lock_acquired);
    FT_ASSERT_EQ(0, destination_pointer.lock(&destination_lock_acquired));
    FT_ASSERT(destination_lock_acquired);
    FT_ASSERT_EQ(7, *destination_pointer);
    FT_ASSERT_EQ(7, *source_pointer);
    destination_pointer.unlock(destination_lock_acquired);
    source_pointer.unlock(source_lock_acquired);
    return (1);
}

FT_TEST(test_ft_sharedptr_move_constructor_rebuilds_mutex)
{
    ft_sharedptr<int> source_pointer(new int(88));
    ft_bool moved_lock_acquired;

    moved_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT(source_pointer.is_thread_safe());
    ft_sharedptr<int> moved_pointer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_pointer.move(source_pointer));
    FT_ASSERT(moved_pointer.is_thread_safe());
    FT_ASSERT_EQ(0, moved_pointer.lock(&moved_lock_acquired));
    FT_ASSERT(moved_lock_acquired);
    FT_ASSERT_EQ(88, *moved_pointer);
    moved_pointer.unlock(moved_lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_pointer.initialize());
    FT_ASSERT_EQ(false, source_pointer.is_thread_safe());
    return (1);
}

FT_TEST(test_ft_sharedptr_move_assignment_rebuilds_mutex)
{
    ft_sharedptr<int> destination_pointer(new int(12));
    ft_sharedptr<int> source_pointer(new int(23));
    ft_bool destination_lock_acquired;

    destination_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, destination_pointer.enable_thread_safety());
    FT_ASSERT_EQ(0, source_pointer.enable_thread_safety());
    FT_ASSERT(destination_pointer.is_thread_safe());
    FT_ASSERT(source_pointer.is_thread_safe());
    destination_pointer = ft_move(source_pointer);
    FT_ASSERT(destination_pointer.is_thread_safe());
    FT_ASSERT_EQ(0, destination_pointer.lock(&destination_lock_acquired));
    FT_ASSERT(destination_lock_acquired);
    FT_ASSERT_EQ(23, *destination_pointer);
    destination_pointer.unlock(destination_lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_pointer.initialize());
    FT_ASSERT_EQ(false, source_pointer.is_thread_safe());
    return (1);
}

FT_TEST(test_ft_sharedptr_array_bounds_and_empty_contract)
{
    ft_sharedptr<uint32_t> zero_array;
    ft_sharedptr<uint32_t> null_array;
    uint32_t *values = new uint32_t[2U]{11U, 29U};
    ft_sharedptr<uint32_t> array(values, FT_TRUE, 2U);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero_array.initialize(static_cast<ft_size_t>(0)));
    FT_ASSERT_EQ(ft_nullptr, zero_array.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, zero_array[0U].get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, null_array.initialize(ft_nullptr, FT_TRUE, 3U));
    FT_ASSERT_EQ(ft_nullptr, null_array.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, null_array[0U].get_error());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, array[1U].get_error());
    FT_ASSERT_EQ(29U, static_cast<uint32_t&>(array[1U]));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, array[2U].get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, array[0U].get_error());
    FT_ASSERT_EQ(11U, static_cast<uint32_t&>(array[0U]));

    ft_sharedptr<uint32_t> retry;
    const ft_size_t oversized_count = FT_SYSTEM_SIZE_MAX / sizeof(uint32_t) + 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.initialize(oversized_count));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.get_error());
    uint32_t *retry_value = new uint32_t[1U]{37U};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.initialize(retry_value, FT_TRUE, oversized_count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.initialize(retry_value, FT_TRUE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry[0U].get_error());
    FT_ASSERT_EQ(37U, static_cast<uint32_t&>(retry[0U]));
    return (1);
}
