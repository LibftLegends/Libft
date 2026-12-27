#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/pool.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>
#include <memory>

namespace
{
struct pooled
{
    static inline thread_local int32_t made{};
    static inline thread_local int32_t drops{};
    int32_t value;

    explicit pooled(int32_t n) : value(n) { ++made; }
    pooled(int32_t n, std::unique_ptr<int32_t> extra) : value(n + *extra) { ++made; }
    ~pooled() { ++drops; }
};
using objects = Pool<pooled>;
}

// POL-L02
FT_TEST(test_template_pol_l02)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    return (1);
}

// POL-L03
FT_TEST(test_template_pol_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(32U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// POL-L04
FT_TEST(test_template_pol_l04)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    {
        objects::Object handles[2];
        ft_size_t slot = 0;
        while (slot < 2U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-L05
FT_TEST(test_template_pol_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    return (1);
}

// POL-L06
FT_TEST(test_template_pol_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        objects owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.resize(32U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// POL-L07
FT_TEST(test_template_pol_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        objects owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.resize(32U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// POL-L08
FT_TEST(test_template_pol_l08)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    {
        objects fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// POL-L10
FT_TEST(test_template_pol_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    {
        objects::Object handles[3];
        ft_size_t slot = 0;
        while (slot < 3U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-L11
FT_TEST(test_template_pol_l11)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// POL-L12
FT_TEST(test_template_pol_l12)
{
    objects owner;
    objects source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// POL-L13
FT_TEST(test_template_pol_l13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(32U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    objects source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// POL-L14
FT_TEST(test_template_pol_l14)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    objects source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.resize(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    {
        objects::Object handles[3];
        ft_size_t slot = 0;
        while (slot < 3U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-L15
FT_TEST(test_template_pol_l15)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// POL-L16
FT_TEST(test_template_pol_l16)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// POL-HL01
FT_TEST(test_template_pol_hl01)
{
    objects::Object item;
    FT_ASSERT(!item.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, item.get_error());
    return (1);
}

// POL-HL02
FT_TEST(test_template_pol_hl02)
{
    objects::Object item;
    FT_ASSERT(!item);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, item.get_error());
    return (1);
}

// POL-HL03
FT_TEST(test_template_pol_hl03)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = pooled::drops;
    {
        auto item = owner.acquire(12);
        FT_ASSERT(item);
    }
    FT_ASSERT_EQ(before + 1, pooled::drops);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-HL04
FT_TEST(test_template_pol_hl04)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    objects::Object next(ft_move(item));
    FT_ASSERT(!item && next.operator->() == ptr);
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// POL-HL05
FT_TEST(test_template_pol_hl05)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    objects::Object empty;
    objects::Object moved(ft_move(empty));
    FT_ASSERT(!empty && !moved);
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// POL-HL06
FT_TEST(test_template_pol_hl06)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto before = pooled::drops;
    objects::Object empty;
    item = ft_move(empty);
    FT_ASSERT(!item);
    FT_ASSERT_EQ(before + 1, pooled::drops);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-HL07
FT_TEST(test_template_pol_hl07)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    auto incoming = owner.acquire(42);
    FT_ASSERT(incoming);
    const auto before = pooled::drops;
    const auto ptr = incoming.operator->();
    item = ft_move(incoming);
    FT_ASSERT(!incoming);
    FT_ASSERT(item.operator->() == ptr);
    FT_ASSERT_EQ(before + 1, pooled::drops);
    FT_ASSERT_EQ(42, item->value);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-HL08
FT_TEST(test_template_pol_hl08)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    objects other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    auto incoming = other.acquire(42);
    FT_ASSERT(incoming);
    const auto before = pooled::drops;
    const auto ptr = incoming.operator->();
    item = ft_move(incoming);
    FT_ASSERT(!incoming);
    FT_ASSERT(item.operator->() == ptr);
    FT_ASSERT_EQ(before + 1, pooled::drops);
    FT_ASSERT_EQ(42, item->value);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    FT_ASSERT(!other.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, other.get_error());
    return (1);
}

// POL-HL09
FT_TEST(test_template_pol_hl09)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    const auto before = pooled::drops;
    auto &alias = item;
    item = ft_move(alias);
    FT_ASSERT(item.operator->() == ptr);
    FT_ASSERT_EQ(before, pooled::drops);
    return (1);
}

// POL-HL10
FT_TEST(test_template_pol_hl10)
{
    objects::Object item;
    auto &alias = item;
    item = ft_move(alias);
    FT_ASSERT(!item);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, item.get_error());
    return (1);
}

// POL-HL11
FT_TEST(test_template_pol_hl11)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    objects::Object next(ft_move(item));
    auto dest = owner.acquire(12);
    FT_ASSERT(dest);
    const auto before = pooled::drops;
    dest = ft_move(item);
    FT_ASSERT(!dest && next);
    FT_ASSERT_EQ(before + 1, pooled::drops);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-HL12
FT_TEST(test_template_pol_hl12)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    objects::Object next(ft_move(item));
    FT_ASSERT(!item.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, item.get_error());
    FT_ASSERT(next);
    return (1);
}

// POL-O01
FT_TEST(test_template_pol_o01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.resize(64U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(64U * sizeof(ft_size_t), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(64U * sizeof(pooled *), heap.control.denied_size);
    FT_ASSERT(item.operator->() == ptr);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O02
FT_TEST(test_template_pol_o02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.resize(64U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(64U * sizeof(ft_size_t), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(64U * sizeof(pooled *), heap.control.denied_size);
    FT_ASSERT(item.operator->() == ptr);
    owner.resize(64U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    {
        objects::Object handles[63];
        ft_size_t slot = 0;
        while (slot < 63U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    FT_ASSERT(item.operator->() == ptr);
    return (1);
}

// POL-O03
FT_TEST(test_template_pol_o03)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    {
        objects::Object handles[3];
        ft_size_t slot = 0;
        while (slot < 3U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    owner.resize(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    {
        objects::Object handles[2];
        ft_size_t slot = 0;
        while (slot < 2U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O04
FT_TEST(test_template_pol_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    const auto attempts = heap.control.allocation_attempts;
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(item.operator->() == ptr);
    return (1);
}

// POL-O05
FT_TEST(test_template_pol_o05)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto payload = std::make_unique<int32_t>(24);
    const auto made = pooled::made;
    auto item = owner.acquire(7, ft_move(payload));
    FT_ASSERT(item && !payload);
    FT_ASSERT_EQ(made + 1, pooled::made);
    FT_ASSERT_EQ(31, item->value);
    return (1);
}

// POL-O06
FT_TEST(test_template_pol_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto made = pooled::made;
    auto item = owner.acquire(39);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!item);
    FT_ASSERT_EQ(sizeof(pooled), heap.control.denied_size);
    FT_ASSERT_EQ(made, pooled::made);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O07
FT_TEST(test_template_pol_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// POL-O08
FT_TEST(test_template_pol_o08)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    const auto ptr = item.operator->();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.resize(4U);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(item.operator->() == ptr);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O09
FT_TEST(test_template_pol_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        auto denied = owner.acquire(22);
        FT_ASSERT(!denied);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O10
FT_TEST(test_template_pol_o10)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    return (1);
}

// POL-O12
FT_TEST(test_template_pol_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    {
        objects::Object handles[1];
        ft_size_t slot = 0;
        while (slot < 1U)
        {
            handles[slot] = owner.acquire(7);
            FT_ASSERT(handles[slot]);
            ++slot;
        }
        FT_ASSERT(!owner.acquire(91));
        FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    }
    return (1);
}

// POL-O14
FT_TEST(test_template_pol_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// POL-O11
FT_TEST(test_template_pol_o11)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, item.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, item.get_error());
    }
    return (1);
}

// POL-O13
FT_TEST(test_template_pol_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, item.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!item.is_thread_safe());
    FT_ASSERT_EQ(12, item->value);
    return (1);
}

// POL-O15
FT_TEST(test_template_pol_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.resize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    auto item = owner.acquire(12);
    FT_ASSERT(item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(item.is_thread_safe());
    return (1);
}

// POL-O16
FT_TEST(test_template_pol_o16)
{
    objects::Object item;
    FT_ASSERT(!item);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_HANDLE), item.get_error_str()));
    return (1);
}

// POL-O17
FT_TEST(test_template_pol_o17)
{
    objects owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.acquire(91));
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_EMPTY), owner.get_error_str()));
    return (1);
}
