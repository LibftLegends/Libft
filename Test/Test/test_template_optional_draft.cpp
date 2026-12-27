#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/optional.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <cstring>

// OPT-L05
FT_TEST(test_template_opt_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L07
FT_TEST(test_template_opt_l07)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    node_sample input(32);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    input.value = 11;
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-L08
FT_TEST(test_template_opt_l08)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    node_sample input(32);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-L09
FT_TEST(test_template_opt_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    node_sample input(32);
    const auto calls = node_sample::copies;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(calls, node_sample::copies);
    FT_ASSERT_EQ(32, input.value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L10
FT_TEST(test_template_opt_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    node_sample input(32);
    const auto calls = node_sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(calls, node_sample::moves);
    FT_ASSERT_EQ(32, input.value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L11
FT_TEST(test_template_opt_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    node_sample input(32);
    const auto calls = node_sample::copies;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(calls, node_sample::copies);
    FT_ASSERT_EQ(32, input.value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    input.value = 11;
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-L12
FT_TEST(test_template_opt_l12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    node_sample input(32);
    const auto calls = node_sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(calls, node_sample::moves);
    FT_ASSERT_EQ(32, input.value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-L13
FT_TEST(test_template_opt_l13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L14
FT_TEST(test_template_opt_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_optional<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L15
FT_TEST(test_template_opt_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_optional<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
        before = node_sample::drops;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// OPT-L16
FT_TEST(test_template_opt_l16)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.value();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    {
        ft_optional<node_sample> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// OPT-L19
FT_TEST(test_template_opt_l19)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-L20
FT_TEST(test_template_opt_l20)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-L21
FT_TEST(test_template_opt_l21)
{
    ft_optional<node_sample> owner;
    ft_optional<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-L22
FT_TEST(test_template_opt_l22)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    ft_optional<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// OPT-L23
FT_TEST(test_template_opt_l23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    ft_optional<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(node_sample(55)));
    const auto ptr = &source.value();
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(55, owner.value().value);
    return (1);
}

// OPT-L24
FT_TEST(test_template_opt_l24)
{
    ft_optional<node_sample> owner;
    ft_optional<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(node_sample(55)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto ptr = &source.value();
    const auto before = node_sample::drops;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.move(source));
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT(ptr == &source.value());
    FT_ASSERT_EQ(55, source.value().value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-L25
FT_TEST(test_template_opt_l25)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    ft_optional<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(node_sample(55)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto ptr = &source.value();
    const auto before = node_sample::drops;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.move(source));
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT(ptr == &source.value());
    FT_ASSERT_EQ(55, source.value().value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-O01
FT_TEST(test_template_opt_o01)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    node_sample &ref = *owner;
    FT_ASSERT(&ref == ptr);
    return (1);
}

// OPT-O02
FT_TEST(test_template_opt_o02)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    const auto &view = owner;
    const auto proxy = *view;
    const node_sample &ref = proxy;
    FT_ASSERT(&ref == ptr);
    return (1);
}

// OPT-O03
FT_TEST(test_template_opt_o03)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT((*owner).operator->() == ptr);
    return (1);
}

// OPT-O04
FT_TEST(test_template_opt_o04)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    const auto &view = owner;
    FT_ASSERT((*view).operator->() == ptr);
    return (1);
}

// OPT-O05
FT_TEST(test_template_opt_o05)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = *owner;
    FT_ASSERT(!proxy.operator->());
    FT_ASSERT_EQ(FT_ERR_EMPTY, proxy.get_error());
    return (1);
}

// OPT-O06
FT_TEST(test_template_opt_o06)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    auto proxy = *view;
    FT_ASSERT(!proxy.operator->());
    FT_ASSERT_EQ(FT_ERR_EMPTY, proxy.get_error());
    return (1);
}

// OPT-O07
FT_TEST(test_template_opt_o07)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// OPT-O08
FT_TEST(test_template_opt_o08)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT(!view.operator->());
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// OPT-O09
FT_TEST(test_template_opt_o09)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT(owner.operator->() == ptr);
    return (1);
}

// OPT-O10
FT_TEST(test_template_opt_o10)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    const auto &view = owner;
    FT_ASSERT(view.operator->() == ptr);
    return (1);
}

// OPT-O11
FT_TEST(test_template_opt_o11)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// OPT-O12
FT_TEST(test_template_opt_o12)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    FT_ASSERT(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// OPT-O13
FT_TEST(test_template_opt_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-O14
FT_TEST(test_template_opt_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner.has_value());
    return (1);
}

// OPT-O15
FT_TEST(test_template_opt_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.has_value());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-O16
FT_TEST(test_template_opt_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        FT_ASSERT(ptr != &owner.value());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-O17
FT_TEST(test_template_opt_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        FT_ASSERT(ptr != &view.value());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-O18
FT_TEST(test_template_opt_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    const auto ptr = &owner.value();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    {
        parser_lock_error fault;
        owner.reset();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(ptr == &owner.value());
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-O19
FT_TEST(test_template_opt_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(32, owner.value().value);
    return (1);
}

// OPT-O20
FT_TEST(test_template_opt_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(32)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// OPT-O21
FT_TEST(test_template_opt_o21)
{
    ft_optional<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.value();
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_EMPTY), owner.get_error_str()));
    return (1);
}
