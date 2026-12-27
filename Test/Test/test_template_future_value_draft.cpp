#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/future.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>

// VAF-L02
FT_TEST(test_template_vaf_l02)
{
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_future::initialize(promise)",
        "ft_future::initialize(promise)", [&]() { (void)owner.initialize(shared); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VAF-L04
FT_TEST(test_template_vaf_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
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

// VAF-L05
FT_TEST(test_template_vaf_l05)
{
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.valid());
    return (1);
}

// VAF-L06
FT_TEST(test_template_vaf_l06)
{
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-L09
FT_TEST(test_template_vaf_l09)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-L10
FT_TEST(test_template_vaf_l10)
{
    ft_future<int32_t> owner;
    ft_future<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VAF-L11
FT_TEST(test_template_vaf_l11)
{
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    ft_future<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, shared.use_count());
    return (1);
}

// VAF-L12
FT_TEST(test_template_vaf_l12)
{
    ft_future<int32_t> owner;
    ft_future<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VAF-L13
FT_TEST(test_template_vaf_l13)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> source(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.valid());
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(!source.valid());
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-L14
FT_TEST(test_template_vaf_l14)
{
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-L15
FT_TEST(test_template_vaf_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> source(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_future<int32_t> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    (void)owner.get_error();
    FT_ASSERT(!owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(source.is_thread_safe());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock(&acquired));
    source.unlock(acquired);
    FT_ASSERT(acquired);
    FT_ASSERT_EQ(57, source.get());
    return (1);
}

// VAF-L16
FT_TEST(test_template_vaf_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<ft_promise<int32_t>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<int32_t>()));
    shared->set_value(57);
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(shared));
    FT_ASSERT_EQ(2, shared.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.destroy());
    FT_ASSERT(heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAF-L17
FT_TEST(test_template_vaf_l17)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// VAF-L18
FT_TEST(test_template_vaf_l18)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// VAF-O01
FT_TEST(test_template_vaf_o01)
{
    ft_future<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(0, owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// VAF-O02
FT_TEST(test_template_vaf_o02)
{
    ft_future<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    ft_future<int32_t> owner;
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

// VAF-O03
FT_TEST(test_template_vaf_o03)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0, owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VAF-O04
FT_TEST(test_template_vaf_o04)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VAF-O05
FT_TEST(test_template_vaf_o05)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VAF-O06
FT_TEST(test_template_vaf_o06)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.wait();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// VAF-O07
FT_TEST(test_template_vaf_o07)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    auto first = owner.get();
    FT_ASSERT_EQ(57, first);
    first = 19;
    FT_ASSERT_EQ(19, first);
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O08
FT_TEST(test_template_vaf_o08)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.get());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O09
FT_TEST(test_template_vaf_o09)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.wait();
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O10
FT_TEST(test_template_vaf_o10)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.valid());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    }
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O11
FT_TEST(test_template_vaf_o11)
{
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
    }
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O12
FT_TEST(test_template_vaf_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O13
FT_TEST(test_template_vaf_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> promise;
    promise.set_value(57);
    ft_future<int32_t> owner(promise);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(57, owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAF-O14
FT_TEST(test_template_vaf_o14)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    owner.wait();
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_STATE), owner.get_error_str()));
    return (1);
}
