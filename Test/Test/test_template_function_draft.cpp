#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/function.hpp"
#include "test_parser_dom_fixture.hpp"

namespace
{
struct rejected_copy {};
struct fn_stats
{
    int32_t copies{};
    int32_t moves{};
    int32_t drops{};
    bool refuse_copy{};
    bool refuse_move{};
};

struct callable
{
    fn_stats &stats;
    int32_t value;

    callable(fn_stats &log, int32_t initial) : stats(log), value(initial) {}
    callable(const callable &src) : stats(src.stats), value(src.value)
    {
        ++stats.copies;
        if (stats.refuse_copy)
            throw rejected_copy{};
    }
    callable(callable &&src) : stats(src.stats), value(src.value)
    {
        ++stats.moves;
        if (stats.refuse_move)
            throw rejected_copy{};
    }
    ~callable() { ++stats.drops; }
    int32_t operator()() { return (++value); }
};
using wrapper = ft_function<int32_t()>;
}

// FN-O01
FT_TEST(test_template_fn_o01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        fn_stats events{};
        callable input(events, 20);
        const auto live = heap.control.allocation_slots;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        wrapper dest(input);
        FT_ASSERT_EQ(sizeof(callable), heap.control.denied_size);
        FT_ASSERT(!dest);
        FT_ASSERT_EQ(live, heap.control.allocation_slots);
        FT_ASSERT_EQ(21, input());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// FN-O02
FT_TEST(test_template_fn_o02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        fn_stats events{};
        callable input(events, 20);
        wrapper source(input);
        FT_ASSERT(source);
        const auto live = heap.control.allocation_slots;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        wrapper dest(source);
        FT_ASSERT_EQ(sizeof(callable), heap.control.denied_size);
        FT_ASSERT(!dest);
        FT_ASSERT_EQ(live, heap.control.allocation_slots);
        FT_ASSERT_EQ(21, source());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// FN-O03
FT_TEST(test_template_fn_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        fn_stats events{};
        callable input(events, 20);
        wrapper source(input);
        FT_ASSERT(source);
        wrapper dest;
        const auto live = heap.control.allocation_slots;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        dest = source;
        FT_ASSERT_EQ(sizeof(callable), heap.control.denied_size);
        FT_ASSERT(!dest);
        FT_ASSERT_EQ(live, heap.control.allocation_slots);
        FT_ASSERT_EQ(21, source());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// FN-O04
FT_TEST(test_template_fn_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        fn_stats events{};
        callable input(events, 20);
        wrapper source(input);
        FT_ASSERT(source);
        fn_stats old{};
        wrapper dest(callable(old, 80));
        FT_ASSERT(dest);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        dest = source;
        FT_ASSERT_EQ(sizeof(callable), heap.control.denied_size);
        FT_ASSERT_EQ(21, source());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// FN-O05
FT_TEST(test_template_fn_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    const auto live = heap.control.allocation_slots;
    events.refuse_move = true;
    bool caught = false;
    try
    {
        wrapper dest(input);
    }
    catch (const rejected_copy &)
    {
        caught = true;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(21, input());
    return (1);
}

// FN-O06
FT_TEST(test_template_fn_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    const auto live = heap.control.allocation_slots;
    events.refuse_copy = true;
    bool caught = false;
    try
    {
        wrapper dest(source);
    }
    catch (const rejected_copy &)
    {
        caught = true;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(21, source());
    return (1);
}

// FN-O07
FT_TEST(test_template_fn_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    fn_stats old{};
    wrapper dest(callable(old, 80));
    FT_ASSERT(dest);
    const auto drops = old.drops;
    const auto live = heap.control.allocation_slots;
    events.refuse_copy = true;
    bool caught = false;
    try
    {
        dest = source;
    }
    catch (const rejected_copy &)
    {
        caught = true;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(21, source());
    FT_ASSERT_EQ(81, dest());
    FT_ASSERT_EQ(drops, old.drops);
    return (1);
}

// FN-O08
FT_TEST(test_template_fn_o08)
{
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    fn_stats old{};
    wrapper dest(callable(old, 80));
    FT_ASSERT(dest);
    const auto drops = old.drops;
    dest = source;
    FT_ASSERT_EQ(21, source());
    FT_ASSERT_EQ(drops + 1, old.drops);
    FT_ASSERT_EQ(21, dest());
    return (1);
}

// FN-O09
FT_TEST(test_template_fn_o09)
{
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    fn_stats old{};
    wrapper dest(callable(old, 80));
    FT_ASSERT(dest);
    const auto drops = old.drops;
    dest = ft_move(source);
    FT_ASSERT(!source);
    FT_ASSERT_EQ(drops + 1, old.drops);
    FT_ASSERT_EQ(21, dest());
    return (1);
}

// FN-O10
FT_TEST(test_template_fn_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    const auto moves = events.moves;
    const auto copies = events.copies;
    const auto attempts = heap.control.allocation_attempts;
    wrapper dest(ft_move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(moves, events.moves);
    FT_ASSERT_EQ(copies, events.copies);
    FT_ASSERT(!source);
    FT_ASSERT_EQ(21, dest());
    return (1);
}

// FN-O11
FT_TEST(test_template_fn_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    wrapper dest;
    const auto moves = events.moves;
    const auto copies = events.copies;
    const auto attempts = heap.control.allocation_attempts;
    dest = ft_move(source);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(moves, events.moves);
    FT_ASSERT_EQ(copies, events.copies);
    FT_ASSERT(!source);
    FT_ASSERT_EQ(21, dest());
    return (1);
}

// FN-O12
FT_TEST(test_template_fn_o12)
{
    fn_stats events{};
    callable input(events, 20);
    int32_t before = 0;
    {
        wrapper source(input);
        FT_ASSERT(source);
        before = events.drops;
    }
    FT_ASSERT_EQ(before + 1, events.drops);
    return (1);
}

// FN-O13
FT_TEST(test_template_fn_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    wrapper source;
    const auto attempts = heap.control.allocation_attempts;
    wrapper dest(source);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(!source);
    FT_ASSERT(!dest);
    return (1);
}

// FN-O14
FT_TEST(test_template_fn_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    wrapper source;
    const auto attempts = heap.control.allocation_attempts;
    wrapper dest(ft_move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(!source);
    FT_ASSERT(!dest);
    return (1);
}

// FN-O15
FT_TEST(test_template_fn_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    wrapper source;
    fn_stats old{};
    wrapper dest(callable(old, 80));
    FT_ASSERT(dest);
    const auto drops = old.drops;
    const auto attempts = heap.control.allocation_attempts;
    dest = source;
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(!source);
    FT_ASSERT(!dest);
    FT_ASSERT_EQ(drops + 1, old.drops);
    return (1);
}

// FN-O16
FT_TEST(test_template_fn_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    wrapper source;
    fn_stats old{};
    wrapper dest(callable(old, 80));
    FT_ASSERT(dest);
    const auto drops = old.drops;
    const auto attempts = heap.control.allocation_attempts;
    dest = ft_move(source);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(!source);
    FT_ASSERT(!dest);
    FT_ASSERT_EQ(drops + 1, old.drops);
    return (1);
}

// FN-O17
FT_TEST(test_template_fn_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    FT_ASSERT_EQ(21, source());
    const auto moves = events.moves;
    const auto copies = events.copies;
    const auto attempts = heap.control.allocation_attempts;
    const auto drops = events.drops;
    wrapper &alias = source;
    source = alias;
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(moves, events.moves);
    FT_ASSERT_EQ(copies, events.copies);
    FT_ASSERT_EQ(drops, events.drops);
    FT_ASSERT_EQ(22, source());
    return (1);
}

// FN-O18
FT_TEST(test_template_fn_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    fn_stats events{};
    callable input(events, 20);
    wrapper source(input);
    FT_ASSERT(source);
    FT_ASSERT_EQ(21, source());
    const auto moves = events.moves;
    const auto copies = events.copies;
    const auto attempts = heap.control.allocation_attempts;
    const auto drops = events.drops;
    wrapper &alias = source;
    source = ft_move(alias);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(moves, events.moves);
    FT_ASSERT_EQ(copies, events.copies);
    FT_ASSERT_EQ(drops, events.drops);
    FT_ASSERT_EQ(22, source());
    return (1);
}

// FN-O19
FT_TEST(test_template_fn_o19)
{
    ft_function<void()> empty;
    empty();
    FT_ASSERT(!empty);
    return (1);
}

// FN-O20
FT_TEST(test_template_fn_o20)
{
    struct record { int32_t key = 72; };
    ft_function<record()> empty;
    FT_ASSERT_EQ(72, empty().key);
    return (1);
}

// FN-O21
FT_TEST(test_template_fn_o21)
{
    int32_t hits = 0;
    ft_function<void()> call([&]() { ++hits; });
    call();
    FT_ASSERT_EQ(1, hits);
    return (1);
}

// FN-O22
FT_TEST(test_template_fn_o22)
{
    int32_t value = 5;
    ft_function<void(int32_t &)> call([](int32_t &v) { v *= 3; });
    call(value);
    FT_ASSERT_EQ(15, value);
    return (1);
}

// FN-O23
FT_TEST(test_template_fn_o23)
{
    const int32_t value = 5;
    ft_function<const int32_t *(const int32_t &)> call([](const int32_t &v) { return (&v); });
    FT_ASSERT(call(value) == &value);
    return (1);
}

// FN-O24
FT_TEST(test_template_fn_o24)
{
    wrapper call([count = 0]() mutable {
        if (++count == 1)
            throw rejected_copy{};
        return (count);
    });
    bool caught = false;
    try
    {
        (void)call();
    }
    catch (const rejected_copy &)
    {
        caught = true;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(2, call());
    return (1);
}

// FN-O25
FT_TEST(test_template_fn_o25)
{
    const wrapper call([count = 30]() mutable { return (++count); });
    FT_ASSERT_EQ(31, call());
    FT_ASSERT_EQ(32, call());
    return (1);
}
