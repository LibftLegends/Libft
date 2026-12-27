#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/trie.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <cstring>

// TRI-L03
FT_TEST(test_template_tri_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TRI-L04
FT_TEST(test_template_tri_l04)
{
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search("ab"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("c", &payload, 3));
    const auto recordc = owner.search("c");
    FT_ASSERT(recordc);
    FT_ASSERT_EQ(1U, recordc->_key_length);
    FT_ASSERT_EQ(3, recordc->_unset_value);
    FT_ASSERT(recordc->_value_pointer == &payload);
    return (1);
}

// TRI-L05
FT_TEST(test_template_tri_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT(!owner.search("ab"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// TRI-L06
FT_TEST(test_template_tri_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
    FT_ASSERT(heap.control.allocation_slots >= 6U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TRI-L07
FT_TEST(test_template_tri_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        int32_t payload = 8;
        ft_trie<int32_t> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
        const auto recordab = owner.search("ab");
        FT_ASSERT(recordab);
        FT_ASSERT_EQ(2U, recordab->_key_length);
        FT_ASSERT_EQ(3, recordab->_unset_value);
        FT_ASSERT(recordab->_value_pointer == &payload);
        const auto record = owner.search("");
        FT_ASSERT(record);
        FT_ASSERT_EQ(0U, record->_key_length);
        FT_ASSERT_EQ(3, record->_unset_value);
        FT_ASSERT(record->_value_pointer == &payload);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TRI-L08
FT_TEST(test_template_tri_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        int32_t payload = 8;
        ft_trie<int32_t> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
        const auto recordab = owner.search("ab");
        FT_ASSERT(recordab);
        FT_ASSERT_EQ(2U, recordab->_key_length);
        FT_ASSERT_EQ(3, recordab->_unset_value);
        FT_ASSERT(recordab->_value_pointer == &payload);
        const auto record = owner.search("");
        FT_ASSERT(record);
        FT_ASSERT_EQ(0U, record->_key_length);
        FT_ASSERT_EQ(3, record->_unset_value);
        FT_ASSERT(record->_value_pointer == &payload);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TRI-L09
FT_TEST(test_template_tri_l09)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search("ab"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    {
        ft_trie<int32_t> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// TRI-L11
FT_TEST(test_template_tri_l11)
{
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(recordab == owner.search("ab"));
    return (1);
}

// TRI-L12
FT_TEST(test_template_tri_l12)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TRI-L13
FT_TEST(test_template_tri_l13)
{
    ft_trie<int32_t> owner;
    ft_trie<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// TRI-L14
FT_TEST(test_template_tri_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
    ft_trie<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TRI-L15
FT_TEST(test_template_tri_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.insert("ab", &payload, 3));
    const auto original = source.search("ab");
    const auto live = heap.control.allocation_slots;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    FT_ASSERT(original == recordab);
    FT_ASSERT(!owner.search("x"));
    return (1);
}

// TRI-L16
FT_TEST(test_template_tri_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.insert("ab", &payload, 3));
    const auto original = source.search("ab");
    const auto live = heap.control.allocation_slots;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("x", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    FT_ASSERT(original == recordab);
    FT_ASSERT(!owner.search("x"));
    return (1);
}

// TRI-L17
FT_TEST(test_template_tri_l17)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// TRI-L18
FT_TEST(test_template_tri_l18)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TRI-O01
FT_TEST(test_template_tri_o01)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// TRI-O02
FT_TEST(test_template_tri_o02)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search("ab"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// TRI-O03
FT_TEST(test_template_tri_o03)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search(""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TRI-O04
FT_TEST(test_template_tri_o04)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("n", ft_nullptr, 19));
    const auto recordn = owner.search("n");
    FT_ASSERT(recordn);
    FT_ASSERT_EQ(1U, recordn->_key_length);
    FT_ASSERT_EQ(19, recordn->_unset_value);
    FT_ASSERT(recordn->_value_pointer == ft_nullptr);
    return (1);
}

// TRI-O05
FT_TEST(test_template_tri_o05)
{
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    int32_t other = 27;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("a", &other, 4));
    const auto recorda = owner.search("a");
    FT_ASSERT(recorda);
    FT_ASSERT_EQ(1U, recorda->_key_length);
    FT_ASSERT_EQ(4, recorda->_unset_value);
    FT_ASSERT(recorda->_value_pointer == &other);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O06
FT_TEST(test_template_tri_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    int32_t other = 33;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &other, 9));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(9, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &other);
    return (1);
}

// TRI-O07
FT_TEST(test_template_tri_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.insert("", &payload, 5));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner.search(""));
    FT_ASSERT_EQ(sizeof(*owner.search("")), heap.control.denied_size);
    return (1);
}

// TRI-O08
FT_TEST(test_template_tri_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.insert("b", &payload, 5));
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner.search("b"));
    FT_ASSERT_EQ(sizeof(ft_trie<int32_t>), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(live + 1U, heap.control.live_before_request[attempts + 1U]);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O09
FT_TEST(test_template_tri_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.insert("a", &payload, 5));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner.search("a"));
    FT_ASSERT_EQ(sizeof(*owner.search("")), heap.control.denied_size);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O10
FT_TEST(test_template_tri_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.insert("a", &payload, 5));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!owner.search("a"));
    FT_ASSERT_EQ(sizeof(*owner.search("")), heap.control.denied_size);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("a", &payload, 5));
    const auto recorda = owner.search("a");
    FT_ASSERT(recorda);
    FT_ASSERT_EQ(1U, recorda->_key_length);
    FT_ASSERT_EQ(5, recorda->_unset_value);
    FT_ASSERT(recorda->_value_pointer == &payload);
    return (1);
}

// TRI-O11
FT_TEST(test_template_tri_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.insert("ab", ft_nullptr, 7));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O12
FT_TEST(test_template_tri_o12)
{
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.search("ab"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O13
FT_TEST(test_template_tri_o13)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!acquired);
    return (1);
}

// TRI-O14
FT_TEST(test_template_tri_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    const auto recordab = owner.search("ab");
    FT_ASSERT(recordab);
    FT_ASSERT_EQ(2U, recordab->_key_length);
    FT_ASSERT_EQ(3, recordab->_unset_value);
    FT_ASSERT(recordab->_value_pointer == &payload);
    return (1);
}

// TRI-O15
FT_TEST(test_template_tri_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// TRI-O16
FT_TEST(test_template_tri_o16)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.search("ab"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str()));
    return (1);
}

// TRI-O17
FT_TEST(test_template_tri_o17)
{
    node_sample payload(65);
    ft_trie<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("ab", &payload, 3));
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(65, payload.value);
    return (1);
}

// TRI-O18
FT_TEST(test_template_tri_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t payload = 8;
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("a", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("c", &payload, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("d", &payload, 3));
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.insert("b", &payload, 3));
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(ft_trie<int32_t>), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(sizeof(*owner.search("b")), heap.control.request_bytes[attempts + 1U]);
    const auto recordb = owner.search("b");
    FT_ASSERT(recordb);
    FT_ASSERT_EQ(1U, recordb->_key_length);
    FT_ASSERT_EQ(3, recordb->_unset_value);
    FT_ASSERT(recordb->_value_pointer == &payload);
    const auto recordc = owner.search("c");
    FT_ASSERT(recordc);
    FT_ASSERT_EQ(1U, recordc->_key_length);
    FT_ASSERT_EQ(3, recordc->_unset_value);
    FT_ASSERT(recordc->_value_pointer == &payload);
    return (1);
}
