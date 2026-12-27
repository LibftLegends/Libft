#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/algorithm.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Template/pair.hpp"
#include "../../Modules/Template/invoke.hpp"
#include "../../Modules/Template/constructor.hpp"
#include "../../Modules/Template/math.hpp"
#include "../../Modules/Template/static_cast.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "../../Modules/Template/template_concepts.hpp"
#include "test_rng_test_utils.hpp"
#include <list>
#include <cstring>
#include <memory>

namespace
{
struct cursor
{
    int32_t *p;
    int32_t &operator*() const { return (*p); }
    cursor &operator++() { ++p; return (*this); }
    cursor operator+(int32_t n) const { return (cursor{p + n}); }
    bool operator!=(cursor other) const { return (p != other.p); }
};
struct member_probe
{
    int32_t n{};
    int32_t copies{};
    int32_t moves{};
    member_probe &operator=(const member_probe &other)
    {
        ++copies;
        n = other.n;
        return (*this);
    }
    member_probe &operator=(member_probe &&other)
    {
        ++moves;
        n = other.n;
        other.n = -1;
        return (*this);
    }
};
struct init_only
{
    int32_t n{};
    init_only() = default;
    init_only(const init_only &) = delete;
    init_only(init_only &&) = delete;
    int32_t initialize(init_only &&other)
    {
        n = other.n;
        other.n = -1;
        return (FT_ERR_SUCCESS);
    }
};
struct tracked
{
    static inline thread_local int32_t drops{};
    int32_t n{};
    tracked() = default;
    explicit tracked(std::unique_ptr<int32_t> v) : n(*v) {}
    tracked(const tracked &) = delete;
    tracked(tracked &&) = default;
    ~tracked() { ++drops; }
    void add(std::unique_ptr<int32_t> v) { n += *v; }
};
using plain = void(int32_t);
using safe = void(int32_t) noexcept;
// TUT-C01
static_assert(std::is_same_v<decltype(ft_move(std::declval<int32_t &>())), int32_t &&>);
// TUT-C02
static_assert(std::is_same_v<decltype(ft_move(std::declval<const int32_t &>())), const int32_t &&>);
// TUT-C03
static_assert(std::is_same_v<decltype(ft_make_pair(7, std::declval<plain &>())), Pair<int32_t, plain *>>);
// TUT-C04
static_assert(std::is_same_v<decltype(ft_make_pair(7, std::declval<safe &>())), Pair<int32_t, safe *>>);
#if FT_TEMPLATE_HAS_CONCEPTS
struct derived : tracked {};
// TUT-C05
static_assert(!ft_constructible_from<tracked, const char *>);
// TUT-C06
static_assert(!ft_convertible_to<tracked *, derived *>);
#endif
}

// TAL-O01
FT_TEST(test_template_tal_o01)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    int32_t calls = 0;
    ft_sort(a + 2, a + 2, [&](int32_t x, int32_t y) { ++calls; return (x < y); });
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// TAL-O02
FT_TEST(test_template_tal_o02)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_sort(a, a + 1);
    FT_ASSERT_EQ(71, a[0]);
    return (1);
}

// TAL-O03
FT_TEST(test_template_tal_o03)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_sort(cursor{a + 1}, cursor{a + 5});
    FT_ASSERT_EQ(71, a[0]);
    FT_ASSERT_EQ(1, a[1]);
    FT_ASSERT_EQ(2, a[2]);
    FT_ASSERT_EQ(3, a[3]);
    FT_ASSERT_EQ(4, a[4]);
    FT_ASSERT_EQ(93, a[5]);
    return (1);
}

// TAL-O04
FT_TEST(test_template_tal_o04)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_sort(a + 1, a + 5);
    FT_ASSERT_EQ(71, a[0]);
    FT_ASSERT_EQ(1, a[1]);
    FT_ASSERT_EQ(2, a[2]);
    FT_ASSERT_EQ(3, a[3]);
    FT_ASSERT_EQ(4, a[4]);
    FT_ASSERT_EQ(93, a[5]);
    return (1);
}

// TAL-O05
FT_TEST(test_template_tal_o05)
{
    int32_t a[] = {2, 4, 6, 8, 10};
    FT_ASSERT(ft_binary_search(a, a + 5, 2));
    return (1);
}

// TAL-O06
FT_TEST(test_template_tal_o06)
{
    int32_t a[] = {2, 4, 6, 8, 10};
    FT_ASSERT(ft_binary_search(a, a + 5, 10));
    return (1);
}

// TAL-O07
FT_TEST(test_template_tal_o07)
{
    int32_t a[] = {2, 4, 6, 8, 10};
    FT_ASSERT(ft_binary_search(a, a + 1, 2));
    return (1);
}

// TAL-O08
FT_TEST(test_template_tal_o08)
{
    int32_t a[] = {2, 4, 6, 8, 10};
    FT_ASSERT(!ft_binary_search(a, a + 1, 4));
    return (1);
}

// TAL-O09
FT_TEST(test_template_tal_o09)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_rng_test_seed_engine(81U, "empty_shuffle");
    const auto expected = ft_random_int();
    ft_rng_test_seed_engine(81U, "empty_shuffle");
    ft_shuffle(a, a + 0);
    FT_ASSERT_EQ(expected, ft_random_int());
    FT_ASSERT_EQ(71, a[0]);
    return (1);
}

// TAL-O10
FT_TEST(test_template_tal_o10)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_rng_test_seed_engine(81U, "empty_shuffle");
    const auto expected = ft_random_int();
    ft_rng_test_seed_engine(81U, "empty_shuffle");
    ft_shuffle(a, a + 1);
    FT_ASSERT_EQ(expected, ft_random_int());
    FT_ASSERT_EQ(71, a[0]);
    return (1);
}

// TAL-O11
FT_TEST(test_template_tal_o11)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_reverse(a + 2, a + 2);
    FT_ASSERT_EQ(71, a[0]);
    FT_ASSERT_EQ(4, a[1]);
    FT_ASSERT_EQ(1, a[2]);
    FT_ASSERT_EQ(3, a[3]);
    FT_ASSERT_EQ(2, a[4]);
    FT_ASSERT_EQ(93, a[5]);
    return (1);
}

// TAL-O12
FT_TEST(test_template_tal_o12)
{
    int32_t a[] = {71, 4, 1, 3, 2, 93};
    ft_reverse(a + 1, a + 5);
    FT_ASSERT_EQ(71, a[0]);
    FT_ASSERT_EQ(2, a[1]);
    FT_ASSERT_EQ(3, a[2]);
    FT_ASSERT_EQ(1, a[3]);
    FT_ASSERT_EQ(4, a[4]);
    FT_ASSERT_EQ(93, a[5]);
    return (1);
}

// TAL-O13
FT_TEST(test_template_tal_o13)
{
    std::list<int32_t> a{1, 5, 3, 8, 4};
    ft_reverse(a.begin(), a.end());
    const std::list<int32_t> expected{4, 8, 3, 5, 1};
    FT_ASSERT(a == expected);
    return (1);
}

// TPR-O01
FT_TEST(test_template_tpr_o01)
{
    Pair<int32_t, int32_t> src(3, 5);
    Pair<int32_t, int32_t> dst(7, 9);
    FT_ASSERT(&(dst = src) == &dst);
    FT_ASSERT_EQ(3, dst.key);
    FT_ASSERT_EQ(5, dst.value);
    FT_ASSERT_EQ(3, src.key);
    FT_ASSERT_EQ(5, src.value);
    return (1);
}

// TPR-O02
FT_TEST(test_template_tpr_o02)
{
    Pair<member_probe, member_probe> pair;
    pair.key.n = 11;
    pair.value.n = 12;
    auto &alias = pair;
    pair = alias;
    FT_ASSERT_EQ(11, pair.key.n);
    FT_ASSERT_EQ(12, pair.value.n);
    FT_ASSERT_EQ(0, pair.key.copies + pair.key.moves + pair.value.copies + pair.value.moves);
    return (1);
}

// TPR-O03
FT_TEST(test_template_tpr_o03)
{
    Pair<member_probe, member_probe> pair;
    pair.key.n = 11;
    pair.value.n = 12;
    auto &alias = pair;
    pair = ft_move(alias);
    FT_ASSERT_EQ(11, pair.key.n);
    FT_ASSERT_EQ(12, pair.value.n);
    FT_ASSERT_EQ(0, pair.key.copies + pair.key.moves + pair.value.copies + pair.value.moves);
    return (1);
}

// TPR-O04
FT_TEST(test_template_tpr_o04)
{
    Pair<member_probe, member_probe> pair;
    pair.key.n = 11;
    pair.value.n = 12;
    member_probe input;
    input.n = 39;
    pair.set_key(input);
    FT_ASSERT_EQ(39, input.n);
    FT_ASSERT_EQ(39, pair.key.n);
    FT_ASSERT_EQ(1, pair.key.copies);
    FT_ASSERT_EQ(0, pair.key.moves);
    return (1);
}

// TPR-O06
FT_TEST(test_template_tpr_o06)
{
    Pair<std::unique_ptr<tracked>, std::unique_ptr<tracked>> pair;
    pair.key = std::make_unique<tracked>();
    auto input = std::make_unique<tracked>();
    const auto ptr = input.get();
    const auto before = tracked::drops;
    pair.set_key(ft_move(input));
    FT_ASSERT(!input && pair.key.get() == ptr);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    return (1);
}

// TPR-O05
FT_TEST(test_template_tpr_o05)
{
    Pair<member_probe, member_probe> pair;
    pair.key.n = 11;
    pair.value.n = 12;
    member_probe input;
    input.n = 39;
    pair.set_value(input);
    FT_ASSERT_EQ(39, input.n);
    FT_ASSERT_EQ(39, pair.value.n);
    FT_ASSERT_EQ(1, pair.value.copies);
    FT_ASSERT_EQ(0, pair.value.moves);
    return (1);
}

// TPR-O07
FT_TEST(test_template_tpr_o07)
{
    Pair<std::unique_ptr<tracked>, std::unique_ptr<tracked>> pair;
    pair.value = std::make_unique<tracked>();
    auto input = std::make_unique<tracked>();
    const auto ptr = input.get();
    const auto before = tracked::drops;
    pair.set_value(ft_move(input));
    FT_ASSERT(!input && pair.value.get() == ptr);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    return (1);
}

// TPR-O08
FT_TEST(test_template_tpr_o08)
{
    init_only input;
    input.n = 44;
    Pair<int32_t, init_only> pair(1, ft_move(input));
    FT_ASSERT_EQ(44, pair.value.n);
    FT_ASSERT_EQ(-1, input.n);
    return (1);
}

// TPR-O09
FT_TEST(test_template_tpr_o09)
{
    Pair<int32_t, ft_sharedptr<tracked>> src;
    Pair<int32_t, ft_sharedptr<tracked>> dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, src.value.initialize(new tracked()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.value.initialize(new tracked()));
    const auto ptr = src.value.get();
    const auto before = tracked::drops;
    dst = src;
    FT_ASSERT_EQ(before + 1, tracked::drops);
    FT_ASSERT(dst.value.get() == ptr);
    FT_ASSERT_EQ(2, dst.value.use_count());
    FT_ASSERT(src.value.get() == ptr);
    FT_ASSERT_EQ(2, src.value.use_count());
    return (1);
}

// TPR-O10
FT_TEST(test_template_tpr_o10)
{
    Pair<int32_t, ft_sharedptr<tracked>> src;
    Pair<int32_t, ft_sharedptr<tracked>> dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, src.value.initialize(new tracked()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.value.initialize(new tracked()));
    const auto ptr = src.value.get();
    const auto before = tracked::drops;
    dst = ft_move(src);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    FT_ASSERT(dst.value.get() == ptr);
    FT_ASSERT_EQ(1, dst.value.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, src.value.get_lifecycle_state());
    return (1);
}

// TUT-O01
FT_TEST(test_template_tut_o01)
{
    auto p = std::make_unique<int32_t>(4);
    const auto n = ft_invoke([](std::unique_ptr<int32_t> v) { return (*v + 3); }, ft_move(p));
    FT_ASSERT(!p);
    FT_ASSERT_EQ(7, n);
    return (1);
}

// TUT-O02
FT_TEST(test_template_tut_o02)
{
    tracked obj;
    ft_invoke(&tracked::add, &obj, std::make_unique<int32_t>(45));
    FT_ASSERT_EQ(45, obj.n);
    return (1);
}

// TUT-O03
FT_TEST(test_template_tut_o03)
{
    const tracked obj{};
    const auto member = &tracked::n;
    static_assert(std::is_same_v<decltype(ft_invoke(member, obj)), const int32_t &>);
    FT_ASSERT(&ft_invoke(member, obj) == &obj.n);
    return (1);
}

// TUT-O04
FT_TEST(test_template_tut_o04)
{
    alignas(tracked) unsigned char storage[sizeof(tracked)];
    auto raw = reinterpret_cast<tracked *>(storage);
    const auto before = tracked::drops;
    auto p = std::make_unique<int32_t>(37);
    auto installed = ::construct_at(raw, ft_move(p));
    FT_ASSERT(!p && installed == raw);
    FT_ASSERT_EQ(37, installed->n);
    ::destroy_at(installed);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    return (1);
}

// TUT-O05
FT_TEST(test_template_tut_o05)
{
    alignas(int32_t) unsigned char storage[sizeof(int32_t)];
    std::memset(storage, 0x55, sizeof(storage));
    auto raw = reinterpret_cast<int32_t *>(storage);
    auto p = construct_default_at(raw);
    FT_ASSERT(p == raw);
    FT_ASSERT_EQ(0, *p);
    return (1);
}

// TUT-O06
FT_TEST(test_template_tut_o06)
{
    alignas(tracked) unsigned char storage[sizeof(tracked)];
    auto raw = reinterpret_cast<tracked *>(storage);
    const auto before = tracked::drops;
    auto p = construct_default_at(raw);
    ::destroy_at(p);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    return (1);
}

// TUT-O07
FT_TEST(test_template_tut_o07)
{
    auto left = std::make_unique<tracked>();
    auto right = std::make_unique<tracked>();
    const auto a = left.get();
    const auto b = right.get();
    const auto before = tracked::drops;
    ft_swap(left, right);
    FT_ASSERT(left.get() == b && right.get() == a);
    FT_ASSERT_EQ(before, tracked::drops);
    return (1);
}

// TUT-O08
FT_TEST(test_template_tut_o08)
{
    alignas(tracked) unsigned char storage[sizeof(tracked)];
    auto raw = reinterpret_cast<tracked *>(storage);
    const auto before = tracked::drops;
    void *address = storage;
    auto p = static_cast_or_construct<tracked>(address);
    FT_ASSERT(p == raw);
    FT_ASSERT_EQ(0, p->n);
    ::destroy_at(p);
    FT_ASSERT_EQ(before + 1, tracked::drops);
    return (1);
}

// TUT-O09
FT_TEST(test_template_tut_o09)
{
    struct item { int32_t rank; int32_t id; };
    const item a{4, 17};
    const item b{4, 36};
    const auto out = ft_max(a, b, [](item x, item y) { return (x.rank < y.rank); });
    FT_ASSERT_EQ(17, out.id);
    return (1);
}

// TUT-O10
FT_TEST(test_template_tut_o10)
{
    struct item { int32_t rank; int32_t id; };
    const item a{4, 17};
    const item b{4, 36};
    const auto out = ft_min(a, b, [](item x, item y) { return (x.rank < y.rank); });
    FT_ASSERT_EQ(17, out.id);
    return (1);
}
