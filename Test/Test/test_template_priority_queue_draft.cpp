#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/priority_queue.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>

namespace
{
struct ranked
{
    static inline thread_local int32_t made{};
    static inline thread_local int32_t moves{};
    static inline thread_local int32_t copies{};
    static inline thread_local int32_t drops{};
    static inline thread_local const ranked *watched{};
    static inline thread_local int32_t watched_drops{};
    int32_t n{};

    explicit ranked(int32_t value = 0) : n(value) { ++made; }
    ranked(const ranked &other) : n(other.n) { ++made; ++copies; }
    ranked(ranked &&other) : n(other.n) { ++made; ++moves; other.n = -1; }
    ranked &operator=(ranked &&other)
    {
        ++moves;
        n = other.n;
        other.n = -1;
        return (*this);
    }
    ~ranked()
    {
        if (watched == this)
        {
            ++watched_drops;
            watched = ft_nullptr;
        }
        ++drops;
    }
};
struct preference
{
    bool ascending{};
    bool operator()(const ranked &a, const ranked &b) const
    {
        if (ascending)
            return (a.n > b.n);
        return (a.n < b.n);
    }
};
using priority = ft_priority_queue<ranked, preference>;
}

// PQU-L03
FT_TEST(test_template_pqu_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-L05
FT_TEST(test_template_pqu_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U * sizeof(ranked), heap.control.denied_size);
    return (1);
}

// PQU-L06
FT_TEST(test_template_pqu_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U * sizeof(ranked), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// PQU-L07
FT_TEST(test_template_pqu_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto made = ranked::made;
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(made, ranked::made);
    return (1);
}

// PQU-L08
FT_TEST(test_template_pqu_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// PQU-L09
FT_TEST(test_template_pqu_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = ranked::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-L10
FT_TEST(test_template_pqu_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        priority owner(3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(ranked(7));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ranked(3));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ranked(5));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = ranked::drops;
    }
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-L11
FT_TEST(test_template_pqu_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        priority owner(3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(ranked(7));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ranked(3));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ranked(5));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = ranked::drops;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-L12
FT_TEST(test_template_pqu_l12)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop();
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_EMPTY, owner.get_error());
    {
        priority fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_EMPTY, owner.get_error());
    return (1);
}

// PQU-L14
FT_TEST(test_template_pqu_l14)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L15
FT_TEST(test_template_pqu_l15)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    return (1);
}

// PQU-L16
FT_TEST(test_template_pqu_l16)
{
    priority owner(2U);
    priority source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L17
FT_TEST(test_template_pqu_l17)
{
    priority owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    priority source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L18
FT_TEST(test_template_pqu_l18)
{
    priority owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = ranked::drops;
    priority source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 1, ranked::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L19
FT_TEST(test_template_pqu_l19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    priority source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto address = &source.top();
    const auto moves = ranked::moves;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(moves, ranked::moves);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L20
FT_TEST(test_template_pqu_l20)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    priority source(4U, preference{true});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    owner.push(ranked(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-L21
FT_TEST(test_template_pqu_l21)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// PQU-L22
FT_TEST(test_template_pqu_l22)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// PQU-O01
FT_TEST(test_template_pqu_o01)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    FT_ASSERT(&view.top() == &owner.top());
    FT_ASSERT_EQ(7, view.top().n);
    return (1);
}

// PQU-O02
FT_TEST(test_template_pqu_o02)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT_EQ(0, view.top().n);
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_EMPTY, owner.get_error());
    return (1);
}

// PQU-O03
FT_TEST(test_template_pqu_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ranked input(9);
    const auto attempts = heap.control.allocation_attempts;
    const auto copies = ranked::copies;
    owner.push(input);
    FT_ASSERT_EQ(copies + 1, ranked::copies);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT_EQ(9, owner.top().n);
    return (1);
}

// PQU-O04
FT_TEST(test_template_pqu_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ranked input(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U * sizeof(ranked), heap.control.denied_size);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-O05
FT_TEST(test_template_pqu_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ranked input(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U * sizeof(ranked), heap.control.denied_size);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PQU-O06
FT_TEST(test_template_pqu_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    ranked input(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(6U * sizeof(ranked), heap.control.denied_size);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O07
FT_TEST(test_template_pqu_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    ranked input(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(6U * sizeof(ranked), heap.control.denied_size);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O08
FT_TEST(test_template_pqu_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_PRIORITY_QUEUE_NO_MEMORY, owner.reserve(FT_SYSTEM_SIZE_MAX / sizeof(ranked) + 1U));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O09
FT_TEST(test_template_pqu_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.reserve(3U));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O10
FT_TEST(test_template_pqu_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto moves = ranked::moves;
    const auto before = ranked::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.reserve(12U));
    FT_ASSERT_EQ(moves + 3, ranked::moves);
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O11
FT_TEST(test_template_pqu_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = ranked::drops;
    const auto attempts = heap.control.allocation_attempts;
    owner.clear();
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O12
FT_TEST(test_template_pqu_o12)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    FT_ASSERT(!owner.erase_if([&](const ranked &) { ++calls; return (true); }));
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// PQU-O13
FT_TEST(test_template_pqu_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = ranked::drops;
    FT_ASSERT(owner.erase_if([](const ranked &) { return (true); }));
    FT_ASSERT_EQ(before + 3, ranked::drops);
    FT_ASSERT(owner.empty());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// PQU-O14
FT_TEST(test_template_pqu_o14)
{
    priority owner(7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner.erase_if([](const ranked &v) { return (v.n == 9 || v.n == 8); }));
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(6, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(4, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O15
FT_TEST(test_template_pqu_o15)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t calls = 0;
    FT_ASSERT(!owner.update_elements([&](ranked &) { ++calls; return (false); }));
    FT_ASSERT_EQ(3, calls);
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O16
FT_TEST(test_template_pqu_o16)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner.update_elements([](ranked &v) {
        if (v.n != 3)
            return (false);
        v.n = 11;
        return (true);
    }));
    FT_ASSERT_EQ(11, owner.top().n);
    FT_ASSERT_EQ(11, owner.pop().n);
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O17
FT_TEST(test_template_pqu_o17)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ranked::watched = &owner.top();
    const auto removed = ranked::watched_drops;
    auto result = owner.pop();
    FT_ASSERT_EQ(9, result.n);
    FT_ASSERT_EQ(removed + 1, ranked::watched_drops);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O18
FT_TEST(test_template_pqu_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ranked input(9);
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push(input);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O19
FT_TEST(test_template_pqu_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ranked input(9);
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.push(ft_move(input));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(9, input.n);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O20
FT_TEST(test_template_pqu_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.pop().n);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O21
FT_TEST(test_template_pqu_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.erase_if([&](const ranked &) { ++calls; return (true); }));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O22
FT_TEST(test_template_pqu_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.update_elements([&](ranked &) { ++calls; return (false); }));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O23
FT_TEST(test_template_pqu_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(address != &owner.top());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O24
FT_TEST(test_template_pqu_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(address != &view.top());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O25
FT_TEST(test_template_pqu_o25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O26
FT_TEST(test_template_pqu_o26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.capacity());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O27
FT_TEST(test_template_pqu_o27)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.reserve(12U));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O28
FT_TEST(test_template_pqu_o28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O29
FT_TEST(test_template_pqu_o29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O30
FT_TEST(test_template_pqu_o30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto address = &owner.top();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(address == &owner.top());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O31
FT_TEST(test_template_pqu_o31)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ranked(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ranked(5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(7, owner.pop().n);
    FT_ASSERT_EQ(5, owner.pop().n);
    FT_ASSERT_EQ(3, owner.pop().n);
    FT_ASSERT(owner.empty());
    return (1);
}

// PQU-O32
FT_TEST(test_template_pqu_o32)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// PQU-O33
FT_TEST(test_template_pqu_o33)
{
    priority owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop();
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_PRIORITY_QUEUE_EMPTY), owner.get_error_str()));
    return (1);
}
