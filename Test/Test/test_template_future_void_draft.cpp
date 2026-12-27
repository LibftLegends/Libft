#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/future.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>

// VFU-L02
FT_TEST(test_template_vfu_l02)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_future<void>::initialize(promise)",
        "ft_future<void>::initialize(promise)", [&]() { (void)owner.initialize(shared); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VFU-L04
FT_TEST(test_template_vfu_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VFU-L05
FT_TEST(test_template_vfu_l05)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.valid());
    return (1);
}

// VFU-L06
FT_TEST(test_template_vfu_l06)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-L09
FT_TEST(test_template_vfu_l09)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-L10
FT_TEST(test_template_vfu_l10)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner.is_thread_safe());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-L11
FT_TEST(test_template_vfu_l11)
{
    ft_future<void> owner;
    ft_future<void> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VFU-L12
FT_TEST(test_template_vfu_l12)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    ft_future<void> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// VFU-L13
FT_TEST(test_template_vfu_l13)
{
    ft_future<void> owner;
    ft_future<void> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VFU-L14
FT_TEST(test_template_vfu_l14)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    ft_future<void> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// VFU-L15
FT_TEST(test_template_vfu_l15)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> source(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.valid());
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(!source.valid());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-L16
FT_TEST(test_template_vfu_l16)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-L17
FT_TEST(test_template_vfu_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    shared->set_value();
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT(heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VFU-L18
FT_TEST(test_template_vfu_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_sharedptr<ft_promise<void>> shared;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
        shared->set_value();
        ft_future<void> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
        FT_ASSERT_EQ(2, shared.use_count());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VFU-L19
FT_TEST(test_template_vfu_l19)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// VFU-L20
FT_TEST(test_template_vfu_l20)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// VFU-O01
FT_TEST(test_template_vfu_o01)
{
    ft_future<void> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_future<void> owner;
    owner.get();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// VFU-O02
FT_TEST(test_template_vfu_o02)
{
    ft_future<void> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_future<void> owner;
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// VFU-O03
FT_TEST(test_template_vfu_o03)
{
    ft_future<void> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_future<void> owner;
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// VFU-O04
FT_TEST(test_template_vfu_o04)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VFU-O05
FT_TEST(test_template_vfu_o05)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VFU-O06
FT_TEST(test_template_vfu_o06)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VFU-O07
FT_TEST(test_template_vfu_o07)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VFU-O08
FT_TEST(test_template_vfu_o08)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O09
FT_TEST(test_template_vfu_o09)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.get();
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O10
FT_TEST(test_template_vfu_o10)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.wait();
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O11
FT_TEST(test_template_vfu_o11)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.valid());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O12
FT_TEST(test_template_vfu_o12)
{
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
    }
    FT_ASSERT(!acquired);
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O13
FT_TEST(test_template_vfu_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VFU-O14
FT_TEST(test_template_vfu_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> promise;
    promise.set_value();
    ft_future<void> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    owner.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}
