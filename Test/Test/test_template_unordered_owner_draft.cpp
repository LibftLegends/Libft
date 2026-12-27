#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/unordered_map.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>
#include "test_template_node_sample.hpp"

// UMAP-LC-005
FT_TEST(test_template_umap_lc_005)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    const auto previous = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.initialize();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(heap.control.allocation_attempts >= 3U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-031
FT_TEST(test_template_umap_lc_031)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    const auto previous = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// UMAP-LC-007
FT_TEST(test_template_umap_lc_007)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-012
FT_TEST(test_template_umap_lc_012)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_unordered_map<int32_t, int32_t> owner(10U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        int32_t key = 1;
        while (key <= 2)
        {
            owner.insert(key, key * 7);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
            ++key;
        }
        FT_ASSERT_EQ(2U, owner.size());
        FT_ASSERT_EQ(7, owner.at(1));
        FT_ASSERT_EQ(14, owner.at(2));
        FT_ASSERT(heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-013
FT_TEST(test_template_umap_lc_013)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto attempts = heap.control.allocation_attempts;
    auto &alias = owner;
    const auto first = &owner.at(1);
    owner = alias;
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(first == &owner.at(1));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-019
FT_TEST(test_template_umap_lc_019)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto attempts = heap.control.allocation_attempts;
    auto &alias = owner;
    const auto first = &owner.at(1);
    owner = ft_move(alias);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(first == &owner.at(1));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-021
FT_TEST(test_template_umap_lc_021)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> source(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    owner = ft_move(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-034
FT_TEST(test_template_umap_lc_034)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// UMAP-TS-034
FT_TEST(test_template_umap_ts_034)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// UMAP-LF-01
FT_TEST(test_template_umap_lf_01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(10U * sizeof(ft_bool), heap.control.denied_size);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    return (1);
}

// UMAP-OF-01
FT_TEST(test_template_umap_of_01)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 4)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(10U, owner.bucket_count());
    owner.insert(5, 35);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT_EQ(21, owner.at(3));
    FT_ASSERT_EQ(28, owner.at(4));
    FT_ASSERT_EQ(35, owner.at(5));
    return (1);
}

// UMAP-OF-02
FT_TEST(test_template_umap_of_02)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 5)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(10U, owner.bucket_count());
    owner.insert(6, 42);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(20U, owner.bucket_count());
    FT_ASSERT_EQ(6U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT_EQ(21, owner.at(3));
    FT_ASSERT_EQ(28, owner.at(4));
    FT_ASSERT_EQ(35, owner.at(5));
    FT_ASSERT_EQ(42, owner.at(6));
    return (1);
}

// UMAP-OF-03
FT_TEST(test_template_umap_of_03)
{
    ft_unordered_map<int32_t, int32_t> owner(5U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(5U, owner.bucket_count());
    owner.insert(3, 21);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(5U, owner.bucket_count());
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT_EQ(21, owner.at(3));
    return (1);
}

// UMAP-OF-04
FT_TEST(test_template_umap_of_04)
{
    ft_unordered_map<int32_t, int32_t> owner(5U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 3)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT_EQ(5U, owner.bucket_count());
    owner.insert(4, 28);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT_EQ(4U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT_EQ(21, owner.at(3));
    FT_ASSERT_EQ(28, owner.at(4));
    return (1);
}

// UMAP-OF-05
FT_TEST(test_template_umap_of_05)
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
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(3, 73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(73, owner.at(3));
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// UMAP-OF-06
FT_TEST(test_template_umap_of_06)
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
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto proxy = owner[3];
    FT_ASSERT(proxy.is_valid());
    FT_ASSERT_EQ(21, *proxy);
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// UMAP-OF-07
FT_TEST(test_template_umap_of_07)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    auto it = view.find(2);
    FT_ASSERT(it != view.end());
    FT_ASSERT_EQ(2, it->first);
    FT_ASSERT_EQ(14, it->second);
    return (1);
}

// UMAP-OF-08
FT_TEST(test_template_umap_of_08)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    FT_ASSERT(view.find(17) == view.end());
    return (1);
}

// UMAP-OF-09
FT_TEST(test_template_umap_of_09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> source(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        source.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner = source;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(7, source.at(1));
    FT_ASSERT_EQ(14, source.at(2));
    return (1);
}

// UMAP-LC-052
FT_TEST(test_template_umap_lc_052)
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
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    const auto first = &owner.at(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.insert(6, 42);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(20U * sizeof(ft_bool), heap.control.denied_size);
    FT_ASSERT_EQ(live + 1U, heap.control.live_before_request[attempts + 1U]);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT(first == &owner.at(1));
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT_EQ(21, owner.at(3));
    FT_ASSERT_EQ(28, owner.at(4));
    FT_ASSERT_EQ(35, owner.at(5));
    return (1);
}

// UMAP-LC-089
FT_TEST(test_template_umap_lc_089)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t> peer(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    (void)peer.at(31);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// UMAP-LC-091
FT_TEST(test_template_umap_lc_091)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t> peer(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    (void)peer.at(31);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str()));
    return (1);
}

// UMAP-LC-009
FT_TEST(test_template_umap_lc_009)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.destroy());
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-018
FT_TEST(test_template_umap_lc_018)
{
    ft_unordered_map<int32_t, int32_t> source(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        source.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(99, 9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    {
        parser_lock_error fault;
        owner = source;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(7, source.at(1));
    FT_ASSERT_EQ(14, source.at(2));
    return (1);
}

// UMAP-LC-028
FT_TEST(test_template_umap_lc_028)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unordered_map::enable_thread_safety",
        "ft_unordered_map::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UMAP-LC-093
FT_TEST(test_template_umap_lc_093)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unordered_map::begin",
        "ft_unordered_map::begin", [&]() { (void)owner.begin(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UMAP-LC-103
FT_TEST(test_template_umap_lc_103)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto &view = owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unordered_map::at const",
        "ft_unordered_map::at const", [&]() { (void)view.at(2); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UMAP-LC-030
FT_TEST(test_template_umap_lc_030)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// UMAP-LC-038U
FT_TEST(test_template_umap_lc_038u)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.is_initialised());
    return (1);
}

// UMAP-LC-038D
FT_TEST(test_template_umap_lc_038d)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    return (1);
}

// UMAP-LC-038I
FT_TEST(test_template_umap_lc_038i)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.is_initialised());
    return (1);
}

// UMAP-LC-041
FT_TEST(test_template_umap_lc_041)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// UMAP-LR-01
FT_TEST(test_template_umap_lr_01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    ft_unordered_map<int32_t, int32_t> source(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    owner = source;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UMAP-LC-043
FT_TEST(test_template_umap_lc_043)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!acquired);
    return (1);
}

// UMAP-OR-01
FT_TEST(test_template_umap_or_01)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        owner.insert(8, 77);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT(owner.find(8) == owner.end());
    return (1);
}

// UMAP-FIND-058M
FT_TEST(test_template_umap_find_058m)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    auto end = owner.end();
    {
        parser_lock_error fault;
        auto result = owner.find(1);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT(result == end);
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-FIND-058C
FT_TEST(test_template_umap_find_058c)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    auto end = view.end();
    {
        parser_lock_error fault;
        auto result = view.find(1);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT(result == end);
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-063
FT_TEST(test_template_umap_lc_063)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        owner.erase(1);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-065
FT_TEST(test_template_umap_lc_065)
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
    owner.insert(11, 77);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t out = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.erase_and_copy(1, out));
    FT_ASSERT_EQ(7, out);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(77, owner.at(11));
    FT_ASSERT(owner.find(1) == owner.end());
    return (1);
}

// UMAP-LC-066
FT_TEST(test_template_umap_lc_066)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    int32_t out = -1;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.erase_and_copy(3, out));
    FT_ASSERT_EQ(-1, out);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-067
FT_TEST(test_template_umap_lc_067)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    int32_t out = -1;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.erase_and_copy(1, out));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(-1, out);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-070
FT_TEST(test_template_umap_lc_070)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    FT_ASSERT(!owner.empty());
    return (1);
}

// UMAP-LC-071
FT_TEST(test_template_umap_lc_071)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-075
FT_TEST(test_template_umap_lc_075)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-079
FT_TEST(test_template_umap_lc_079)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-083
FT_TEST(test_template_umap_lc_083)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.bucket_count());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-087
FT_TEST(test_template_umap_lc_087)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.has_valid_storage());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-074
FT_TEST(test_template_umap_lc_074)
{
    ft_unordered_map<int32_t, node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, node_sample(33));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, node_sample(36));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(10U, owner.bucket_count());
    FT_ASSERT(owner.empty() && owner.has_valid_storage());
    owner.insert(1, node_sample(43));
    FT_ASSERT_EQ(43, owner.at(1).value);
    return (1);
}

// UMAP-LC-086
FT_TEST(test_template_umap_lc_086)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.has_valid_storage());
    return (1);
}

// UMAP-OR-02
FT_TEST(test_template_umap_or_02)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    FT_ASSERT_EQ(7, view.at(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UMAP-OR-03
FT_TEST(test_template_umap_or_03)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    (void)view.at(6);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// UMAP-OR-04
FT_TEST(test_template_umap_or_04)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto first = &owner.at(1);
    {
        parser_lock_error fault;
        FT_ASSERT(first != &owner.at(1));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-OR-05
FT_TEST(test_template_umap_or_05)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    const auto &view = owner;
    const auto first = &owner.at(1);
    {
        parser_lock_error fault;
        FT_ASSERT(first != &view.at(1));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    return (1);
}

// UMAP-LC-112
FT_TEST(test_template_umap_lc_112)
{
    ft_unordered_map<int32_t, int32_t> owner(10U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t key = 1;
    while (key <= 2)
    {
        owner.insert(key, key * 7);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        ++key;
    }
    {
        parser_lock_error fault;
        auto proxy = owner[8];
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
        FT_ASSERT(!proxy.is_valid());
    }
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(7, owner.at(1));
    FT_ASSERT_EQ(14, owner.at(2));
    FT_ASSERT(owner.find(8) == owner.end());
    return (1);
}
