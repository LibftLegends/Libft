#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>

// TH-SM-ST-01
FT_TEST(test_threading_th_sm_st_01)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.is_cancelled());
    return (1);
}

// TH-SM-ST-02
FT_TEST(test_threading_th_sm_st_02)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_scheduled_task_state::initialize",
        "ft_scheduled_task_state::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-ST-03
FT_TEST(test_threading_th_sm_st_03)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// TH-SM-ST-04
FT_TEST(test_threading_th_sm_st_04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-ST-05
FT_TEST(test_threading_th_sm_st_05)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_cancelled());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    return (1);
}

// TH-SM-ST-06
FT_TEST(test_threading_th_sm_st_06)
{
    ft_scheduled_task_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::cancel",
        "ft_scheduled_task_state::cancel", [&]() { owner.cancel(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-ST-07
FT_TEST(test_threading_th_sm_st_07)
{
    ft_scheduled_task_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::is_cancelled",
        "ft_scheduled_task_state::is_cancelled", [&]() { (void)owner.is_cancelled(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-ST-10
FT_TEST(test_threading_th_sm_st_10)
{
    ft_scheduled_task_state owner;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::enable_thread_safety",
        "ft_scheduled_task_state::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-SM-ST-12
FT_TEST(test_threading_th_sm_st_12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    return (1);
}

// TH-SM-ST-08
FT_TEST(test_threading_th_sm_st_08)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::cancel",
        "ft_scheduled_task_state::cancel", [&]() { owner.cancel(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-ST-09
FT_TEST(test_threading_th_sm_st_09)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::is_cancelled",
        "ft_scheduled_task_state::is_cancelled", [&]() { (void)owner.is_cancelled(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-ST-11
FT_TEST(test_threading_th_sm_st_11)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::enable_thread_safety",
        "ft_scheduled_task_state::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-SM-ST-13
FT_TEST(test_threading_th_sm_st_13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto baseline = heap.control.allocation_slots;
    pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    return (1);
}

// TH-SM-ST-14
FT_TEST(test_threading_th_sm_st_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_scheduled_task_state owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(0, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-ST-15
FT_TEST(test_threading_th_sm_st_15)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    return (1);
}

// TH-SM-ST-16
FT_TEST(test_threading_th_sm_st_16)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(!owner.is_cancelled());
    owner.cancel();
    FT_ASSERT(owner.is_cancelled());
    return (1);
}

// TH-SM-ST-17
FT_TEST(test_threading_th_sm_st_17)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    const auto *original = owner._state_mutex;
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(original && original == owner._state_mutex && owner.is_thread_safe());
    return (1);
}

// TH-SM-ST-18
FT_TEST(test_threading_th_sm_st_18)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-ST-19
FT_TEST(test_threading_th_sm_st_19)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    bool acquired = false;
    FT_ASSERT_EQ(0, owner.lock(&acquired));
    owner.unlock(false);
    const auto held = owner._state_mutex->is_owned_by_thread(pt_thread_self());
    owner.unlock(acquired);
    FT_ASSERT(acquired && held && !owner._state_mutex->lockState());
    return (1);
}

// TH-SM-X01
FT_TEST(test_threading_th_sm_x01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X03
FT_TEST(test_threading_th_sm_x03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_scheduled_task_state owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X07
FT_TEST(test_threading_th_sm_x07)
{
    ft_scheduled_task_state owner;
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::lock",
        "ft_scheduled_task_state::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X09
FT_TEST(test_threading_th_sm_x09)
{
    ft_scheduled_task_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::unlock",
        "ft_scheduled_task_state::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X11
FT_TEST(test_threading_th_sm_x11)
{
    ft_scheduled_task_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_state::is_thread_safe",
        "ft_scheduled_task_state::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X13
FT_TEST(test_threading_th_sm_x13)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-X08
FT_TEST(test_threading_th_sm_x08)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::lock",
        "ft_scheduled_task_state::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X10
FT_TEST(test_threading_th_sm_x10)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::unlock",
        "ft_scheduled_task_state::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X12
FT_TEST(test_threading_th_sm_x12)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_state::is_thread_safe",
        "ft_scheduled_task_state::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X14
FT_TEST(test_threading_th_sm_x14)
{
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-X02
FT_TEST(test_threading_th_sm_x02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X05
FT_TEST(test_threading_th_sm_x05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_scheduled_task_handle owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X15
FT_TEST(test_threading_th_sm_x15)
{
    ft_scheduled_task_handle owner;
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::lock",
        "ft_scheduled_task_handle::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X17
FT_TEST(test_threading_th_sm_x17)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::unlock",
        "ft_scheduled_task_handle::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X19
FT_TEST(test_threading_th_sm_x19)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::is_thread_safe",
        "ft_scheduled_task_handle::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X21
FT_TEST(test_threading_th_sm_x21)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-X16
FT_TEST(test_threading_th_sm_x16)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::lock",
        "ft_scheduled_task_handle::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X18
FT_TEST(test_threading_th_sm_x18)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::unlock",
        "ft_scheduled_task_handle::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X20
FT_TEST(test_threading_th_sm_x20)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::is_thread_safe",
        "ft_scheduled_task_handle::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-X22
FT_TEST(test_threading_th_sm_x22)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-X04
FT_TEST(test_threading_th_sm_x04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_scheduled_task_state owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(0, owner.enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X35
FT_TEST(test_threading_th_sm_x35)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    static thread_local const void *target;
    target = owner._state_mutex;
    FT_ASSERT(target);
    const auto prior = pt_after_mutex_destroy_for_test;
    pt_after_mutex_destroy_for_test = [](const void *mutex) -> int32_t {
        if (mutex != target)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_IO);
    };
    const auto result = owner.destroy();
    pt_after_mutex_destroy_for_test = prior;
    FT_ASSERT(!target);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TH-SM-X06
FT_TEST(test_threading_th_sm_x06)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    {
        ft_scheduled_task_handle owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
        FT_ASSERT_EQ(2, shared.use_count());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(1, shared.use_count());
    }
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// TH-SM-X36
FT_TEST(test_threading_th_sm_x36)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    static thread_local const void *target;
    target = owner._state_mutex;
    FT_ASSERT(target);
    const auto prior = pt_after_mutex_destroy_for_test;
    pt_after_mutex_destroy_for_test = [](const void *mutex) -> int32_t {
        if (mutex != target)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_IO);
    };
    const auto result = owner.destroy();
    pt_after_mutex_destroy_for_test = prior;
    FT_ASSERT(!target);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(1, shared.use_count());
    FT_ASSERT(!owner._scheduler);
    return (1);
}

// TH-SM-HD-01
FT_TEST(test_threading_th_sm_hd_01)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.valid());
    return (1);
}

// TH-SM-HD-02
FT_TEST(test_threading_th_sm_hd_02)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_handle::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-03
FT_TEST(test_threading_th_sm_hd_03)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// TH-SM-HD-04
FT_TEST(test_threading_th_sm_hd_04)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.cancel() && !owner.valid());
    return (1);
}

// TH-SM-HD-05
FT_TEST(test_threading_th_sm_hd_05)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.get_state());
    return (1);
}

// TH-SM-HD-06
FT_TEST(test_threading_th_sm_hd_06)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-07
FT_TEST(test_threading_th_sm_hd_07)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(&scheduler, shared));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.valid());
    return (1);
}

// TH-SM-HD-08
FT_TEST(test_threading_th_sm_hd_08)
{
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ft_nullptr, shared));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// TH-SM-HD-09
FT_TEST(test_threading_th_sm_hd_09)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_scheduled_task_handle owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
        FT_ASSERT_EQ(0, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots > 0U);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// TH-SM-HD-11
FT_TEST(test_threading_th_sm_hd_11)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    return (1);
}

// TH-SM-HD-12
FT_TEST(test_threading_th_sm_hd_12)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::cancel",
        "ft_scheduled_task_handle::cancel", [&]() { (void)owner.cancel(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-13
FT_TEST(test_threading_th_sm_hd_13)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::valid",
        "ft_scheduled_task_handle::valid", [&]() { (void)owner.valid(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-14
FT_TEST(test_threading_th_sm_hd_14)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::get_state",
        "ft_scheduled_task_handle::get_state", [&]() { (void)owner.get_state(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-18
FT_TEST(test_threading_th_sm_hd_18)
{
    ft_scheduled_task_handle owner;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::enable_thread_safety",
        "ft_scheduled_task_handle::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-SM-HD-36
FT_TEST(test_threading_th_sm_hd_36)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-15
FT_TEST(test_threading_th_sm_hd_15)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::cancel",
        "ft_scheduled_task_handle::cancel", [&]() { (void)owner.cancel(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-16
FT_TEST(test_threading_th_sm_hd_16)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::valid",
        "ft_scheduled_task_handle::valid", [&]() { (void)owner.valid(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-17
FT_TEST(test_threading_th_sm_hd_17)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::get_state",
        "ft_scheduled_task_handle::get_state", [&]() { (void)owner.get_state(); },
        [&]() { return (!owner._state_mutex); }));
    return (1);
}

// TH-SM-HD-19
FT_TEST(test_threading_th_sm_hd_19)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::enable_thread_safety",
        "ft_scheduled_task_handle::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-SM-HD-37
FT_TEST(test_threading_th_sm_hd_37)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, shared));
    const auto baseline = heap.control.allocation_slots;
    pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(-1, owner.enable_thread_safety());
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-33
FT_TEST(test_threading_th_sm_hd_33)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    const auto *original = owner._state_mutex;
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT(original && original == owner._state_mutex && owner.is_thread_safe());
    return (1);
}

// TH-SM-HD-34
FT_TEST(test_threading_th_sm_hd_34)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT_EQ(0, owner.disable_thread_safety());
    FT_ASSERT(!owner._state_mutex);
    return (1);
}

// TH-SM-HD-35
FT_TEST(test_threading_th_sm_hd_35)
{
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.enable_thread_safety());
    bool acquired = false;
    FT_ASSERT_EQ(0, owner.lock(&acquired));
    owner.unlock(false);
    const auto held = owner._state_mutex->is_owned_by_thread(pt_thread_self());
    owner.unlock(acquired);
    FT_ASSERT(acquired && held && !owner._state_mutex->lockState());
    return (1);
}
