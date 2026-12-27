#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_thread_owner_fixture.hpp"
#include "test_parser_dom_fixture.hpp"

// TH-MIG-01
FT_TEST(test_threading_th_mig_01)
{
    native_thread_log events;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-MIG-02
FT_TEST(test_threading_th_mig_02)
{
    native_thread_log events;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT(!owner.joinable());
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-MIG-03
FT_TEST(test_threading_th_mig_03)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    thread_job next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.start(owner));
    FT_ASSERT(next.started());
    next.release();
    owner.join();
    FT_ASSERT(next.retired());
    FT_ASSERT_EQ(1U, next.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(2, events.creates);
    FT_ASSERT_EQ(2, events.joined);
    return (1);
}

// TH-MIG-04
FT_TEST(test_threading_th_mig_04)
{
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_thread::initialize",
        "ft_thread::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TH-MIG-05
FT_TEST(test_threading_th_mig_05)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_thread::initialize",
        "ft_thread::initialize", [&]() { (void)owner.initialize([]() {}); },
        [&]() { return (!events.creates && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-MIG-06
FT_TEST(test_threading_th_mig_06)
{
    native_thread_log events;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-MIG-07
FT_TEST(test_threading_th_mig_07)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-08
FT_TEST(test_threading_th_mig_08)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(1, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-09
FT_TEST(test_threading_th_mig_09)
{
    native_thread_log events;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.payload.expired());
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TH-MIG-10
FT_TEST(test_threading_th_mig_10)
{
    native_thread_log events;
    {
        ft_thread owner;
    }
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-12
FT_TEST(test_threading_th_mig_12)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::joinable",
        "ft_thread::joinable", [&]() { (void)owner.joinable(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-14
FT_TEST(test_threading_th_mig_14)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::join",
        "ft_thread::join", [&]() { owner.join(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-16
FT_TEST(test_threading_th_mig_16)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::detach",
        "ft_thread::detach", [&]() { owner.detach(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-18
FT_TEST(test_threading_th_mig_18)
{
    native_thread_log events;
    ft_thread owner;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::enable_thread_safety",
        "ft_thread::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-MIG-22
FT_TEST(test_threading_th_mig_22)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::is_thread_safe",
        "ft_thread::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-24
FT_TEST(test_threading_th_mig_24)
{
    native_thread_log events;
    ft_thread owner;
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::lock",
        "ft_thread::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-26
FT_TEST(test_threading_th_mig_26)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::unlock",
        "ft_thread::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-20
FT_TEST(test_threading_th_mig_20)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-11
FT_TEST(test_threading_th_mig_11)
{
    native_thread_log events;
    {
        ft_thread owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-13
FT_TEST(test_threading_th_mig_13)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::joinable",
        "ft_thread::joinable", [&]() { (void)owner.joinable(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-15
FT_TEST(test_threading_th_mig_15)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::join",
        "ft_thread::join", [&]() { owner.join(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-17
FT_TEST(test_threading_th_mig_17)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::detach",
        "ft_thread::detach", [&]() { owner.detach(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-19
FT_TEST(test_threading_th_mig_19)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::enable_thread_safety",
        "ft_thread::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex && !heap.control.allocation_attempts); }));
    return (1);
}

// TH-MIG-23
FT_TEST(test_threading_th_mig_23)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::is_thread_safe",
        "ft_thread::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-25
FT_TEST(test_threading_th_mig_25)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    bool acquired = false;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::lock",
        "ft_thread::lock", [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-27
FT_TEST(test_threading_th_mig_27)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_thread::unlock",
        "ft_thread::unlock", [&]() { owner.unlock(false); },
        [&]() { return (!events.joins && !events.detaches && !owner._state_mutex); }));
    return (1);
}

// TH-MIG-21
FT_TEST(test_threading_th_mig_21)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-28
FT_TEST(test_threading_th_mig_28)
{
    native_thread_log events;
    ft_thread source;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::move",
        "ft_thread::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// TH-MIG-29
FT_TEST(test_threading_th_mig_29)
{
    native_thread_log events;
    ft_thread source;
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    const auto *original = owner._start_payload.get();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::move",
        "ft_thread::move", [&]() { (void)owner.move(source); },
        [&]() { return (!events.detaches && owner._joinable && owner._start_payload.get() == original); }));
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    return (1);
}

// TH-MIG-30
FT_TEST(test_threading_th_mig_30)
{
    native_thread_log events;
    ft_thread source;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::move",
        "ft_thread::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// TH-MIG-31
FT_TEST(test_threading_th_mig_31)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_thread::move",
        "ft_thread::move", [&]() { (void)owner.move(owner); },
        [&]() { return (!events.detaches); }));
    return (1);
}

// TH-MIG-32
FT_TEST(test_threading_th_mig_32)
{
    native_thread_log events;
    ft_thread source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-33
FT_TEST(test_threading_th_mig_33)
{
    native_thread_log events;
    ft_thread source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_thread owner;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(owner));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(1, events.detached);
    FT_ASSERT(!job.data->released.load() && !job.data->done.load());
    job.release();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT_EQ(1U, job.data->released.load());
    return (1);
}

// TH-MIG-34
FT_TEST(test_threading_th_mig_34)
{
    native_thread_log events;
    ft_thread source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-35
FT_TEST(test_threading_th_mig_35)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._joinable && !owner._start_payload && !owner._state_mutex);
    FT_ASSERT_EQ(0, events.creates);
    FT_ASSERT_EQ(0, events.joins);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}

// TH-MIG-36
FT_TEST(test_threading_th_mig_36)
{
    native_thread_log events;
    ft_thread owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_thread source;
    thread_job job;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, job.start(source));
    FT_ASSERT(job.started());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *original = source._state_mutex;
    const auto *payload = source._start_payload.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._joinable && !source._start_payload && !source._state_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._state_mutex == original && !original->lockState());
    FT_ASSERT(owner._start_payload.get() == payload && owner.joinable());
    job.release();
    owner.join();
    FT_ASSERT(job.retired());
    FT_ASSERT_EQ(1U, job.data->done.load());
    FT_ASSERT(!owner.joinable() && !owner._start_payload);
    FT_ASSERT_EQ(1, events.joined);
    FT_ASSERT_EQ(0, events.detaches);
    return (1);
}
