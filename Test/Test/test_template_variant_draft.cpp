#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/variant.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <memory>
#include <cstring>

namespace
{
using choice = ft_variant<int32_t, node_sample, uint64_t>;
using choice_bytes = std::aligned_union<0, int32_t, node_sample, uint64_t>::type;
}

// VAR-L04
FT_TEST(test_template_var_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAR-L06
FT_TEST(test_template_var_l06)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-L07
FT_TEST(test_template_var_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(sizeof(choice_bytes), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    return (1);
}

// VAR-L08
FT_TEST(test_template_var_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(sizeof(choice_bytes), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.holds_alternative<int32_t>());
    return (1);
}

// VAR-L09
FT_TEST(test_template_var_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    node_sample input(38);
    const auto copies = node_sample::copies;
    const auto moves = node_sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(sizeof(choice_bytes), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(38, input.value);
    return (1);
}

// VAR-L10
FT_TEST(test_template_var_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    node_sample input(38);
    const auto copies = node_sample::copies;
    const auto moves = node_sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(sizeof(choice_bytes), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(38, input.value);
    return (1);
}

// VAR-L11
FT_TEST(test_template_var_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    node_sample input(38);
    const auto copies = node_sample::copies;
    const auto moves = node_sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(ft_move(input)));
    FT_ASSERT_EQ(sizeof(choice_bytes), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(38, input.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(input)));
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-L12
FT_TEST(test_template_var_l12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAR-L13
FT_TEST(test_template_var_l13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        choice owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAR-L14
FT_TEST(test_template_var_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        choice owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
        before = node_sample::drops;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAR-L15
FT_TEST(test_template_var_l15)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.get<int32_t>();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    {
        choice fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// VAR-L18
FT_TEST(test_template_var_l18)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    const auto address = owner.get<node_sample>().operator->();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(address == owner.get<node_sample>().operator->());
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-L19
FT_TEST(test_template_var_l19)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAR-L20
FT_TEST(test_template_var_l20)
{
    choice owner;
    choice source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// VAR-L21
FT_TEST(test_template_var_l21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    choice source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VAR-L22
FT_TEST(test_template_var_l22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    choice source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(node_sample(38)));
    const auto address = source.get<node_sample>().operator->();
    const auto copies = node_sample::copies;
    const auto moves = node_sample::moves;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(moves, node_sample::moves);
    FT_ASSERT_EQ(copies, node_sample::copies);
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O01
FT_TEST(test_template_var_o01)
{
    ft_variant<int32_t, const char *> owner;
    const char *input = "record";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    const auto &view = owner;
    auto proxy = view.get<const char *>();
    FT_ASSERT(proxy.operator->() && *proxy.operator->() == input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    return (1);
}

// VAR-O02
FT_TEST(test_template_var_o02)
{
    ft_variant<int32_t, const char *> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(42));
    const auto &view = owner;
    auto proxy = view.get<const char *>();
    FT_ASSERT(!proxy.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, proxy.get_error());
    return (1);
}

// VAR-O03
FT_TEST(test_template_var_o03)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(uint64_t{71}));
    const void *address = ft_nullptr;
    owner.visit([&](auto &v) { address = &v; });
    auto ptr = owner.get<uint64_t>().operator->();
    FT_ASSERT(ptr && ptr == address);
    FT_ASSERT_EQ(71U, *ptr);
    return (1);
}

// VAR-O04
FT_TEST(test_template_var_o04)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(uint64_t{71}));
    const void *address = ft_nullptr;
    owner.visit([&](auto &v) { address = &v; });
    const auto &view = owner;
    auto ptr = view.get<uint64_t>().operator->();
    FT_ASSERT(ptr && ptr == address);
    FT_ASSERT_EQ(71U, *ptr);
    return (1);
}

// VAR-O05
FT_TEST(test_template_var_o05)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    int32_t calls = 0;
    int32_t selected = 0;
    owner.visit([&](auto &v) {
        ++calls;
        using item = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<item, node_sample>)
            selected = v.value;
        else if constexpr (std::is_same_v<item, uint64_t>)
            selected = 71;
    });
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(38, selected);
    return (1);
}

// VAR-O06
FT_TEST(test_template_var_o06)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(uint64_t{71}));
    int32_t calls = 0;
    int32_t selected = 0;
    owner.visit([&](auto &v) {
        ++calls;
        using item = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<item, node_sample>)
            selected = v.value;
        else if constexpr (std::is_same_v<item, uint64_t>)
            selected = 71;
    });
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(71, selected);
    return (1);
}

// VAR-O07
FT_TEST(test_template_var_o07)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    int32_t selected = 0;
    owner.visit([&](auto &v) {
        ++calls;
        using item = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<item, node_sample>)
            selected = v.value;
        else if constexpr (std::is_same_v<item, uint64_t>)
            selected = 71;
    });
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, selected);
    return (1);
}

// VAR-O08
FT_TEST(test_template_var_o08)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.holds_alternative<int32_t>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// VAR-O09
FT_TEST(test_template_var_o09)
{
    const node_sample input(38);
    choice owner(input);
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    FT_ASSERT(owner.get<node_sample>().operator->() != &input);
    return (1);
}

// VAR-O10
FT_TEST(test_template_var_o10)
{
    using pointer = std::unique_ptr<int32_t>;
    ft_variant<int32_t, uint64_t, pointer> owner;
    auto input = std::make_unique<int32_t>(33);
    const auto ptr = input.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(input)));
    FT_ASSERT(!input && owner.holds_alternative<pointer>());
    FT_ASSERT(owner.get<pointer>()->get() == ptr);
    return (1);
}

// VAR-O11
FT_TEST(test_template_var_o11)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    const auto before = node_sample::drops;
    owner.emplace(32);
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT(owner.holds_alternative<int32_t>());
    FT_ASSERT_EQ(32, *owner.get<int32_t>().operator->());
    return (1);
}

// VAR-O12
FT_TEST(test_template_var_o12)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    node_sample input(53);
    const auto before = node_sample::drops;
    owner.emplace(input);
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(53, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O13
FT_TEST(test_template_var_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    const auto attempts = heap.control.allocation_attempts;
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner.holds_alternative<node_sample>());
    owner.emplace(9);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.holds_alternative<int32_t>());
    return (1);
}

// VAR-O14
FT_TEST(test_template_var_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner.holds_alternative<node_sample>());
    owner.emplace(9);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.holds_alternative<int32_t>());
    return (1);
}

// VAR-O15
FT_TEST(test_template_var_o15)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.emplace(44);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O16
FT_TEST(test_template_var_o16)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.holds_alternative<node_sample>());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O17
FT_TEST(test_template_var_o17)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        auto proxy = owner.get<node_sample>();
        FT_ASSERT(!proxy.operator->());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, proxy.get_error());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O18
FT_TEST(test_template_var_o18)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    {
        parser_lock_error fault;
        auto proxy = view.get<node_sample>();
        FT_ASSERT(!proxy.operator->());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, proxy.get_error());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O19
FT_TEST(test_template_var_o19)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t calls = 0;
    {
        parser_lock_error fault;
        owner.visit([&](auto &) { ++calls; });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O20
FT_TEST(test_template_var_o20)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.reset();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O21
FT_TEST(test_template_var_o21)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O22
FT_TEST(test_template_var_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner.holds_alternative<node_sample>());
    FT_ASSERT(owner.get<node_sample>().operator->());
    FT_ASSERT_EQ(38, owner.get<node_sample>()->value);
    return (1);
}

// VAR-O23
FT_TEST(test_template_var_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// VAR-O24
FT_TEST(test_template_var_o24)
{
    choice owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(node_sample(38)));
    (void)owner.get<int32_t>();
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_OPERATION), owner.get_error_str()));
    return (1);
}
