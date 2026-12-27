#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/future.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <memory>

// VAP-L01
FT_TEST(test_template_vap_l01)
{
    ft_promise<int32_t> owner;
    FT_ASSERT(!owner.is_ready());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_promise::initialize",
        "ft_promise::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VAP-L02
FT_TEST(test_template_vap_l02)
{
    ft_promise<int32_t> owner;
    owner.set_value(42);
    FT_ASSERT(owner.is_ready());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_promise::initialize",
        "ft_promise::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VAP-L03
FT_TEST(test_template_vap_l03)
{
    ft_promise<std::shared_ptr<int32_t>> owner;
    auto payload = std::make_shared<int32_t>(33);
    std::weak_ptr<int32_t> probe(payload);
    owner.set_value(payload);
    payload.reset();
    FT_ASSERT(!probe.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(probe.expired());
    return (1);
}

// VAP-L04
FT_TEST(test_template_vap_l04)
{
    ft_promise<int32_t> owner;
    owner.set_value(42);
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VAP-L05
FT_TEST(test_template_vap_l05)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// VAP-L06
FT_TEST(test_template_vap_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAP-L07
FT_TEST(test_template_vap_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_promise<int32_t> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAP-L08
FT_TEST(test_template_vap_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> owner;
    FT_ASSERT(!owner.is_ready());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// VAP-L09
FT_TEST(test_template_vap_l09)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// VAP-O01
FT_TEST(test_template_vap_o01)
{
    ft_promise<int32_t> owner;
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VAP-O06
FT_TEST(test_template_vap_o06)
{
    ft_promise<int32_t> owner;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// VAP-O07
FT_TEST(test_template_vap_o07)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
    }
    FT_ASSERT(!acquired);
    return (1);
}

// VAP-O02
FT_TEST(test_template_vap_o02)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(0, owner.get());
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VAP-O03
FT_TEST(test_template_vap_o03)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    owner.set_value(input);
    input.value = 11;
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(39, owner.get().value);
    return (1);
}

// VAP-O04
FT_TEST(test_template_vap_o04)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    const auto moves = node_sample::moves;
    owner.set_value(ft_move(input));
    FT_ASSERT_EQ(moves + 1, node_sample::moves);
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT_EQ(39, owner.get().value);
    return (1);
}

// VAP-O05
FT_TEST(test_template_vap_o05)
{
    ft_promise<int32_t> owner;
    owner.set_value(42);
    FT_ASSERT_EQ(42, owner.get());
    FT_ASSERT_EQ(42, owner.get());
    FT_ASSERT(owner.is_ready());
    return (1);
}

// VAP-O08
FT_TEST(test_template_vap_o08)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto copies = node_sample::copies;
    {
        parser_lock_error fault;
        owner.set_value(input);
    }
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(39, input.value);
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VAP-O09
FT_TEST(test_template_vap_o09)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto copies = node_sample::copies;
    {
        parser_lock_error fault;
        owner.set_value(ft_move(input));
    }
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(39, input.value);
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VAP-O10
FT_TEST(test_template_vap_o10)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_value(node_sample(8));
    const auto copies = node_sample::copies;
    {
        parser_lock_error fault;
        owner.set_value(input);
    }
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(39, input.value);
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(8, owner.get().value);
    return (1);
}

// VAP-O11
FT_TEST(test_template_vap_o11)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_value(node_sample(8));
    const auto copies = node_sample::copies;
    {
        parser_lock_error fault;
        owner.set_value(ft_move(input));
    }
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(39, input.value);
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(8, owner.get().value);
    return (1);
}

// VAP-O12
FT_TEST(test_template_vap_o12)
{
    ft_promise<node_sample> owner;
    node_sample input(39);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto copies = node_sample::copies;
    {
        parser_lock_error fault;
        owner.set_value(input);
    }
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(39, input.value);
    FT_ASSERT(!owner.is_ready());
    owner.set_value(input);
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(39, owner.get().value);
    return (1);
}

// VAP-O13
FT_TEST(test_template_vap_o13)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_value(42);
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.get());
    }
    FT_ASSERT_EQ(42, owner.get());
    return (1);
}

// VAP-O14
FT_TEST(test_template_vap_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAP-O15
FT_TEST(test_template_vap_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
