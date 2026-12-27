#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/unordered_map.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>
#include "test_template_node_sample.hpp"
namespace
{
using table = ft_unordered_map<int32_t, int32_t>;
struct slots
{
    ft_pair<int32_t, int32_t> data[3]{{3, 5}, {0, 0}, {8, 11}};
    ft_bool used[3]{FT_TRUE, FT_FALSE, FT_TRUE};
};
}

// UMI-L08
FT_TEST(test_template_umi_l08)
{
    slots rows;
    table::iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UMI-L09
FT_TEST(test_template_umi_l09)
{
    slots rows;
    table::iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UMI-L10
FT_TEST(test_template_umi_l10)
{
    slots rows;
    table::iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UMI-L11
FT_TEST(test_template_umi_l11)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UMI-L12
FT_TEST(test_template_umi_l12)
{
    slots rows;
    table::iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    (void)owner.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UMI-L14
FT_TEST(test_template_umi_l14)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    table::iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(rows.data, rows.used, 3U, 3U));
    (void)peer.operator->();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// UMI-L29
FT_TEST(test_template_umi_l29)
{
    slots rows;
    table::iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(rows.data, rows.used, 3U, 3U));
    {
        table::iterator owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
        (void)peer.operator->();
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    return (1);
}

// UMI-O01
FT_TEST(test_template_umi_o01)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    ++owner;
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UMI-O02
FT_TEST(test_template_umi_o02)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    table::iterator end;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end.initialize(rows.data, rows.used, 3U, 3U));
    ++owner;
    FT_ASSERT(owner == end);
    return (1);
}

// UMI-O03
FT_TEST(test_template_umi_o03)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 3U, 3U));
    table::iterator end;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end.initialize(rows.data, rows.used, 3U, 3U));
    ++owner;
    FT_ASSERT(owner == end);
    return (1);
}

// UMI-O04
FT_TEST(test_template_umi_o04)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 1)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> other(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.insert(2, 45);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.get_error());
    auto &a = owner;
    auto &b = other;
    FT_ASSERT(!(a.end() == b.end()));
    return (1);
}

// UMI-O05
FT_TEST(test_template_umi_o05)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, rows.used, 0U, 3U));
    (void)*owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UMI-O06
FT_TEST(test_template_umi_o06)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, ft_nullptr, 0U, 3U));
    (void)*owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UMI-O07
FT_TEST(test_template_umi_o07)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, rows.used, 0U, 3U));
    (void)owner.operator->();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UMI-O08
FT_TEST(test_template_umi_o08)
{
    slots rows;
    table::iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, ft_nullptr, 0U, 3U));
    (void)owner.operator->();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UCI-L08
FT_TEST(test_template_uci_l08)
{
    slots rows;
    table::const_iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UCI-L09
FT_TEST(test_template_uci_l09)
{
    slots rows;
    table::const_iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UCI-L10
FT_TEST(test_template_uci_l10)
{
    slots rows;
    table::const_iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 2U, 3U));
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    (void)source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    return (1);
}

// UCI-L11
FT_TEST(test_template_uci_l11)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UCI-L12
FT_TEST(test_template_uci_l12)
{
    slots rows;
    table::const_iterator source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    (void)owner.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UCI-L14
FT_TEST(test_template_uci_l14)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    table::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(rows.data, rows.used, 3U, 3U));
    (void)peer.operator->();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// UCI-L29
FT_TEST(test_template_uci_l29)
{
    slots rows;
    table::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(rows.data, rows.used, 3U, 3U));
    {
        table::const_iterator owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
        (void)peer.operator->();
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, peer.get_error());
    return (1);
}

// UCI-O01
FT_TEST(test_template_uci_o01)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 0U, 3U));
    ++owner;
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UCI-O02
FT_TEST(test_template_uci_o02)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    table::const_iterator end;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end.initialize(rows.data, rows.used, 3U, 3U));
    ++owner;
    FT_ASSERT(owner == end);
    return (1);
}

// UCI-O03
FT_TEST(test_template_uci_o03)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 3U, 3U));
    table::const_iterator end;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end.initialize(rows.data, rows.used, 3U, 3U));
    ++owner;
    FT_ASSERT(owner == end);
    return (1);
}

// UCI-O04
FT_TEST(test_template_uci_o04)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 1)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> other(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.insert(2, 45);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.get_error());
    const auto &a = owner;
    const auto &b = other;
    FT_ASSERT(!(a.end() == b.end()));
    return (1);
}

// UCI-O05
FT_TEST(test_template_uci_o05)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, rows.used, 0U, 3U));
    (void)*owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UCI-O06
FT_TEST(test_template_uci_o06)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, ft_nullptr, 0U, 3U));
    (void)*owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UCI-O07
FT_TEST(test_template_uci_o07)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, rows.used, 0U, 3U));
    (void)owner.operator->();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UCI-O08
FT_TEST(test_template_uci_o08)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, ft_nullptr, 0U, 3U));
    (void)owner.operator->();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UCI-O09
FT_TEST(test_template_uci_o09)
{
    slots rows;
    table::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(rows.data, rows.used, 2U, 3U));
    FT_ASSERT(owner.operator->() == &rows.data[2]);
    FT_ASSERT_EQ(8, owner->first);
    FT_ASSERT_EQ(11, owner->second);
    return (1);
}

// UMP-O01
FT_TEST(test_template_ump_o01)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 1)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    auto proxy = owner[1];
    *proxy = 82;
    FT_ASSERT_EQ(82, owner.at(1));
    return (1);
}

// UMP-O02
FT_TEST(test_template_ump_o02)
{
    table::mapped_proxy proxy;
    int32_t result = proxy;
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
    return (1);
}

// UMP-O03
FT_TEST(test_template_ump_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 5)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto proxy = owner[6];
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, proxy.get_error());
    int32_t *fallback = proxy.operator->();
    FT_ASSERT(fallback != ft_nullptr);
    *fallback = 42;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
    FT_ASSERT(owner.find(6) == owner.end());
    return (1);
}

// UMP-O04
FT_TEST(test_template_ump_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 5)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto proxy = owner[6];
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, proxy.get_error());
    (void)*proxy;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
    FT_ASSERT(owner.find(6) == owner.end());
    return (1);
}

// UMP-O05
FT_TEST(test_template_ump_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 5)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto proxy = owner[6];
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, proxy.get_error());
    proxy = 77;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
    FT_ASSERT(owner.find(6) == owner.end());
    return (1);
}

// UMP-O06
FT_TEST(test_template_ump_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 5)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto proxy = owner[6];
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, proxy.get_error());
    int32_t result = proxy;
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, proxy.get_error());
    return (1);
}
