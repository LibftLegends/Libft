#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>

// TH-SM-HD-20
FT_TEST(test_threading_th_sm_hd_20)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT_EQ(3, shared.use_count());
    FT_ASSERT(!shared.get()->is_cancelled());
    FT_ASSERT(owner.cancel());
    FT_ASSERT(source.get_state()->is_cancelled());
    return (1);
}

// TH-SM-HD-41
FT_TEST(test_threading_th_sm_hd_41)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT_EQ(3, shared.use_count());
    FT_ASSERT(owner.is_thread_safe() && source._state_mutex != owner._state_mutex);
    FT_ASSERT(!shared.get()->is_cancelled());
    FT_ASSERT(owner.cancel());
    FT_ASSERT(source.get_state()->is_cancelled());
    return (1);
}

// TH-SM-HD-21
FT_TEST(test_threading_th_sm_hd_21)
{
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.valid() && !owner.get_state() && !source.valid());
    return (1);
}

// TH-SM-HD-22
FT_TEST(test_threading_th_sm_hd_22)
{
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._scheduler && !owner._state_mutex);
    return (1);
}

// TH-SM-HD-23
FT_TEST(test_threading_th_sm_hd_23)
{
    ft_scheduled_task_handle source;
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_handle::initialize", [&]() { (void)owner.initialize(source); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-HD-24
FT_TEST(test_threading_th_sm_hd_24)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-X30
FT_TEST(test_threading_th_sm_x30)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_sharedptr<ft_scheduled_task_state> old;
    auto original = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize(original.get()));
    (void)original.release();
    FT_ASSERT(old.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, old));
    FT_ASSERT_EQ(2, old.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(1, old.use_count());
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT_EQ(3, shared.use_count());
    return (1);
}

// TH-SM-HD-29
FT_TEST(test_threading_th_sm_hd_29)
{
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._scheduler && !owner._state_mutex);
    return (1);
}

// TH-SM-HD-27
FT_TEST(test_threading_th_sm_hd_27)
{
    ft_scheduled_task_handle source;
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_handle::initialize", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-HD-31
FT_TEST(test_threading_th_sm_hd_31)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-25
FT_TEST(test_threading_th_sm_hd_25)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-X31
FT_TEST(test_threading_th_sm_x31)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_sharedptr<ft_scheduled_task_state> old;
    auto original = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize(original.get()));
    (void)original.release();
    FT_ASSERT(old.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, old));
    FT_ASSERT_EQ(2, old.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(1, old.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-30
FT_TEST(test_threading_th_sm_hd_30)
{
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._scheduler && !owner._state_mutex);
    return (1);
}

// TH-SM-HD-28
FT_TEST(test_threading_th_sm_hd_28)
{
    ft_scheduled_task_handle source;
    ft_scheduled_task_handle owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::move",
        "ft_scheduled_task_handle::move", [&]() { (void)owner.move(source); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-HD-32
FT_TEST(test_threading_th_sm_hd_32)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-26
FT_TEST(test_threading_th_sm_hd_26)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-X32
FT_TEST(test_threading_th_sm_x32)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    ft_sharedptr<ft_scheduled_task_state> old;
    auto original = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize(original.get()));
    (void)original.release();
    FT_ASSERT(old.get());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&scheduler, old));
    FT_ASSERT_EQ(2, old.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.valid() && owner.get_state() == shared.get());
    FT_ASSERT_EQ(1, old.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(2, shared.use_count());
    return (1);
}

// TH-SM-HD-40
FT_TEST(test_threading_th_sm_hd_40)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    auto task = scheduler.schedule_after(std::chrono::hours(1), []() {});
    auto &owner = task.value;
    FT_ASSERT(owner.valid() && owner.get_state());
    const auto *identity = owner.get_state();
    FT_ASSERT_EQ(1LL, scheduler.get_scheduled_task_count());
    FT_ASSERT(owner.cancel());
    FT_ASSERT_EQ(0LL, scheduler.get_scheduled_task_count());
    FT_ASSERT(owner.valid() && owner.get_state() == identity);
    FT_ASSERT(owner.cancel());
    FT_ASSERT(identity->is_cancelled());
    FT_ASSERT_EQ(0LL, scheduler.get_scheduled_task_count());
    return (1);
}

// TH-SM-X23
FT_TEST(test_threading_th_sm_x23)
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
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_handle::initialize", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && shared.use_count() == 1); }));
    return (1);
}

// TH-SM-X24
FT_TEST(test_threading_th_sm_x24)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler;
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_task_scheduler::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X26
FT_TEST(test_threading_th_sm_x26)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_sharedptr::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X28
FT_TEST(test_threading_th_sm_x28)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_state::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X33
FT_TEST(test_threading_th_sm_x33)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._state_mutex;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(sizeof(pt_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT(original == source._state_mutex && source.is_thread_safe());
    return (1);
}

// TH-SM-X25
FT_TEST(test_threading_th_sm_x25)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::initialize",
        "ft_task_scheduler::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X27
FT_TEST(test_threading_th_sm_x27)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::initialize",
        "ft_sharedptr::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X29
FT_TEST(test_threading_th_sm_x29)
{
    ft_scheduled_task_handle owner;
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_scheduled_task_handle::initialize",
        "ft_scheduled_task_state::", [&]() { (void)owner.initialize(&scheduler, shared); },
        [&]() { return (!owner._scheduler && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-SM-X34
FT_TEST(test_threading_th_sm_x34)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_sharedptr<ft_scheduled_task_state> shared;
    auto managed = std::make_unique<ft_scheduled_task_state>();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, managed->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(managed.get()));
    (void)managed.release();
    FT_ASSERT(shared.get());
    ft_scheduled_task_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&scheduler, shared));
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._state_mutex;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_scheduled_task_handle owner;
    pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._state_mutex);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT(source.valid() && source.get_state() == shared.get());
    FT_ASSERT(original == source._state_mutex && source.is_thread_safe());
    return (1);
}
