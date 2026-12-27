#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/circular_buffer.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <cstring>

namespace
{
struct ring_item
{
    static inline thread_local int32_t made{};
    static inline thread_local int32_t copies{};
    static inline thread_local int32_t moves{};
    static inline thread_local int32_t removed[6]{};
    static inline thread_local const ring_item *stored[6]{};
    int32_t id{};
    ft_bool input = FT_FALSE;

    ring_item() { ++made; }
    explicit ring_item(int32_t n) : id(n), input(FT_TRUE) { ++made; }
    ring_item(const ring_item &other) : id(other.id)
    {
        ++made;
        ++copies;
        stored[id] = this;
    }
    ring_item(ring_item &&other) : id(other.id)
    {
        ++made;
        ++moves;
        // A non-elided move of the pop result is not another stored slot.
        if (other.input && !stored[id])
            stored[id] = this;
        other.id = 0;
    }
    ring_item &operator=(ring_item &&other)
    {
        ++moves;
        id = other.id;
        other.id = 0;
        return (*this);
    }
    ~ring_item()
    {
        int32_t index = 1;
        while (index < 6)
        {
            if (stored[index] == this)
            {
                ++removed[index];
                stored[index] = ft_nullptr;
            }
            ++index;
        }
    }
};
using ring = ft_circular_buffer<ring_item>;
}

// CBUF-L03
FT_TEST(test_template_cbuf_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CBUF-L05
FT_TEST(test_template_cbuf_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U * sizeof(ring_item), heap.control.denied_size);
    return (1);
}

// CBUF-L06
FT_TEST(test_template_cbuf_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U * sizeof(ring_item), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_empty());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CBUF-L07
FT_TEST(test_template_cbuf_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto made = ring_item::made;
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(made, ring_item::made);
    return (1);
}

// CBUF-L08
FT_TEST(test_template_cbuf_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// CBUF-L09
FT_TEST(test_template_cbuf_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto retired2 = ring_item::removed[2];
    const auto retired3 = ring_item::removed[3];
    const auto retired4 = ring_item::removed[4];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(retired3 + 1, ring_item::removed[3]);
    FT_ASSERT_EQ(retired4 + 1, ring_item::removed[4]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CBUF-L10
FT_TEST(test_template_cbuf_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto retired1 = ring_item::removed[1];
    const auto retired2 = ring_item::removed[2];
    {
        ring owner(3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(ring_item(1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ring_item(2));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    }
    FT_ASSERT_EQ(retired1 + 1, ring_item::removed[1]);
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CBUF-L11
FT_TEST(test_template_cbuf_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto retired1 = ring_item::removed[1];
    const auto retired2 = ring_item::removed[2];
    {
        ring owner(3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.push(ring_item(1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.push(ring_item(2));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(retired1 + 1, ring_item::removed[1]);
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CBUF-L12
FT_TEST(test_template_cbuf_l12)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.pop();
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    {
        ring fresh(1U);
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.get_error());
    return (1);
}

// CBUF-L14
FT_TEST(test_template_cbuf_l14)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-L15
FT_TEST(test_template_cbuf_l15)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    return (1);
}

// CBUF-L16
FT_TEST(test_template_cbuf_l16)
{
    ring owner(2U);
    ring source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.is_empty());
    return (1);
}

// CBUF-L17
FT_TEST(test_template_cbuf_l17)
{
    ring owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ring source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.is_empty());
    return (1);
}

// CBUF-L18
FT_TEST(test_template_cbuf_l18)
{
    ring owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto retired1 = ring_item::removed[1];
    const auto retired2 = ring_item::removed[2];
    ring source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(retired1 + 1, ring_item::removed[1]);
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(3U, owner.capacity());
    FT_ASSERT(owner.is_empty());
    return (1);
}

// CBUF-L19
FT_TEST(test_template_cbuf_l19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ring source(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(1, source.pop().id);
    source.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    const auto attempts = heap.control.allocation_attempts;
    const auto retired2 = ring_item::removed[2];
    const auto retired3 = ring_item::removed[3];
    const auto retired4 = ring_item::removed[4];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(copies, ring_item::copies);
    FT_ASSERT_EQ(moves, ring_item::moves);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(retired3 + 1, ring_item::removed[3]);
    FT_ASSERT_EQ(retired4 + 1, ring_item::removed[4]);
    return (1);
}

// CBUF-L20
FT_TEST(test_template_cbuf_l20)
{
    ring owner(3U);
    ring source(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.is_empty());
    FT_ASSERT_EQ(0U, owner.capacity());
    return (1);
}

// CBUF-L21
FT_TEST(test_template_cbuf_l21)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// CBUF-L22
FT_TEST(test_template_cbuf_l22)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// CBUF-O01
FT_TEST(test_template_cbuf_o01)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ring_item input(5);
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    owner.push(input);
    FT_ASSERT_EQ(FT_ERR_FULL, owner.get_error());
    FT_ASSERT_EQ(copies, ring_item::copies);
    FT_ASSERT_EQ(moves, ring_item::moves);
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O02
FT_TEST(test_template_cbuf_o02)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ring_item input(5);
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_FULL, owner.get_error());
    FT_ASSERT_EQ(copies, ring_item::copies);
    FT_ASSERT_EQ(moves, ring_item::moves);
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O03
FT_TEST(test_template_cbuf_o03)
{
    ring owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ring_item input(5);
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    owner.push(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_FULL, owner.get_error());
    FT_ASSERT_EQ(copies, ring_item::copies);
    FT_ASSERT_EQ(moves, ring_item::moves);
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT(owner.is_empty());
    return (1);
}

// CBUF-O04
FT_TEST(test_template_cbuf_o04)
{
    ring owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto slot = ring_item::stored[1];
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(slot && slot == ring_item::stored[2]);
    FT_ASSERT_EQ(2, owner.pop().id);
    return (1);
}

// CBUF-O05
FT_TEST(test_template_cbuf_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ring_item input(5);
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    const auto attempts = heap.control.allocation_attempts;
    owner.push(input);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT_EQ(copies + 1, ring_item::copies);
    FT_ASSERT_EQ(moves + 0, ring_item::moves);
    FT_ASSERT_EQ(5, owner.pop().id);
    return (1);
}

// CBUF-O06
FT_TEST(test_template_cbuf_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ring_item input(5);
    const auto copies = ring_item::copies;
    const auto moves = ring_item::moves;
    const auto attempts = heap.control.allocation_attempts;
    owner.push(ft_move(input));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, input.id);
    FT_ASSERT_EQ(copies + 0, ring_item::copies);
    FT_ASSERT_EQ(moves + 1, ring_item::moves);
    FT_ASSERT_EQ(5, owner.pop().id);
    return (1);
}

// CBUF-O07
FT_TEST(test_template_cbuf_o07)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto retired1 = ring_item::removed[1];
    auto output = owner.pop();
    FT_ASSERT_EQ(1, output.id);
    FT_ASSERT_EQ(retired1 + 1, ring_item::removed[1]);
    return (1);
}

// CBUF-O08
FT_TEST(test_template_cbuf_o08)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto retired2 = ring_item::removed[2];
    const auto retired3 = ring_item::removed[3];
    const auto retired4 = ring_item::removed[4];
    owner.clear();
    FT_ASSERT_EQ(retired2 + 1, ring_item::removed[2]);
    FT_ASSERT_EQ(retired3 + 1, ring_item::removed[3]);
    FT_ASSERT_EQ(retired4 + 1, ring_item::removed[4]);
    FT_ASSERT(owner.is_empty());
    return (1);
}

// CBUF-O09
FT_TEST(test_template_cbuf_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    owner.clear();
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(1, owner.pop().id);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CBUF-O10
FT_TEST(test_template_cbuf_o10)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.clear();
    FT_ASSERT(owner.is_thread_safe());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired);
    return (1);
}

// CBUF-O11
FT_TEST(test_template_cbuf_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto retired1 = ring_item::removed[1];
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.clear();
    owner.clear();
    FT_ASSERT_EQ(retired1 + 1, ring_item::removed[1]);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CBUF-O12
FT_TEST(test_template_cbuf_o12)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ring_item input(5);
    {
        parser_lock_error fault;
        owner.push(input);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O13
FT_TEST(test_template_cbuf_o13)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ring_item input(5);
    {
        parser_lock_error fault;
        owner.push(ft_move(input));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(5, input.id);
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O14
FT_TEST(test_template_cbuf_o14)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.pop().id);

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O15
FT_TEST(test_template_cbuf_o15)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.is_full());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O16
FT_TEST(test_template_cbuf_o16)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.is_empty());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O17
FT_TEST(test_template_cbuf_o17)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O18
FT_TEST(test_template_cbuf_o18)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.capacity());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O19
FT_TEST(test_template_cbuf_o19)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O20
FT_TEST(test_template_cbuf_o20)
{
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.push(ring_item(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, owner.pop().id);
    owner.push(ring_item(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2, owner.pop().id);
    FT_ASSERT_EQ(3, owner.pop().id);
    FT_ASSERT_EQ(4, owner.pop().id);
    return (1);
}

// CBUF-O21
FT_TEST(test_template_cbuf_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CBUF-O22
FT_TEST(test_template_cbuf_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ring owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// CBUF-O23
FT_TEST(test_template_cbuf_o23)
{
    ring owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(ring_item(1));
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_FULL), owner.get_error_str()));
    return (1);
}

// CBUF-O24
FT_TEST(test_template_cbuf_o24)
{
    ring owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_empty());
    FT_ASSERT(owner.is_full());
    return (1);
}
