#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/graph.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

// GRF-L03
FT_TEST(test_template_grf_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// GRF-L05
FT_TEST(test_template_grf_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// GRF-L06
FT_TEST(test_template_grf_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// GRF-L07
FT_TEST(test_template_grf_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// GRF-L08
FT_TEST(test_template_grf_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// GRF-L09
FT_TEST(test_template_grf_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_graph<node_sample> owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.add_edge(0U, 1U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// GRF-L10
FT_TEST(test_template_grf_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t before = 0;
    {
        ft_graph<node_sample> owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        owner.add_edge(0U, 1U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        before = node_sample::drops;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// GRF-L11
FT_TEST(test_template_grf_l11)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.add_edge(0, 1);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    {
        ft_graph<node_sample> fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// GRF-L13
FT_TEST(test_template_grf_l13)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-L14
FT_TEST(test_template_grf_l14)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GRF-L15
FT_TEST(test_template_grf_l15)
{
    ft_graph<node_sample> owner(2U);
    ft_graph<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// GRF-L16
FT_TEST(test_template_grf_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_graph<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GRF-L17
FT_TEST(test_template_grf_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_graph<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(1U, source.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const node_sample *original = ft_nullptr;
    source.bfs(0U, [&](const node_sample &v) {
        if (v.value == 4)
            original = &v;
    });
    FT_ASSERT(original);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    const node_sample *current = ft_nullptr;
    owner.bfs(0U, [&](const node_sample &v) {
        if (v.value == 4)
            current = &v;
    });
    FT_ASSERT(current == original);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-L18
FT_TEST(test_template_grf_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_graph<node_sample> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(1U, source.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const node_sample *original = ft_nullptr;
    source.bfs(0U, [&](const node_sample &v) {
        if (v.value == 4)
            original = &v;
    });
    FT_ASSERT(original);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    const node_sample *current = ft_nullptr;
    owner.bfs(0U, [&](const node_sample &v) {
        if (v.value == 4)
            current = &v;
    });
    FT_ASSERT(current == original);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-L19
FT_TEST(test_template_grf_l19)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

// GRF-L20
FT_TEST(test_template_grf_l20)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// GRF-O01
FT_TEST(test_template_grf_o01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    owner.bfs(0U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// GRF-O02
FT_TEST(test_template_grf_o02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    owner.dfs(0U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// GRF-O03
FT_TEST(test_template_grf_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    owner.bfs(2U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// GRF-O04
FT_TEST(test_template_grf_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    owner.dfs(2U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// GRF-O05
FT_TEST(test_template_grf_o05)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(2, 0);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    return (1);
}

// GRF-O06
FT_TEST(test_template_grf_o06)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0, 2);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    return (1);
}

// GRF-O07
FT_TEST(test_template_grf_o07)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O08
FT_TEST(test_template_grf_o08)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_vector<ft_size_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    owner.neighbors(1U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(81U, output[0]);
    return (1);
}

// GRF-O09
FT_TEST(test_template_grf_o09)
{
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    ft_vector<ft_size_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    owner.neighbors(2U, output);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(81U, output[0]);
    return (1);
}

// GRF-O10
FT_TEST(test_template_grf_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    owner.add_vertex(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > sizeof(node_sample));
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O11
FT_TEST(test_template_grf_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    owner.add_vertex(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > sizeof(node_sample));
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O12
FT_TEST(test_template_grf_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.add_vertex(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O13
FT_TEST(test_template_grf_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.add_vertex(ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O14
FT_TEST(test_template_grf_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    owner.add_vertex(input);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(node_sample), heap.control.denied_size);
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    FT_ASSERT_EQ(2U, owner.add_vertex(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GRF-O15
FT_TEST(test_template_grf_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U * sizeof(ft_size_t), heap.control.denied_size);
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(0U, output.size());
    }
    return (1);
}

// GRF-O16
FT_TEST(test_template_grf_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(4U * sizeof(ft_size_t), heap.control.denied_size);
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(2U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
        FT_ASSERT_EQ(0U, output[1]);
    }
    return (1);
}

// GRF-O17
FT_TEST(test_template_grf_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(4U * sizeof(ft_size_t), heap.control.denied_size);
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(3U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
        FT_ASSERT_EQ(0U, output[1]);
        FT_ASSERT_EQ(1U, output[2]);
    }
    return (1);
}

// GRF-O18
FT_TEST(test_template_grf_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.bfs(0U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O19
FT_TEST(test_template_grf_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.dfs(0U, [&](const node_sample &) { ++calls; });
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O20
FT_TEST(test_template_grf_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = node_sample::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(8)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    return (1);
}

// GRF-O21
FT_TEST(test_template_grf_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.add_vertex(input);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O22
FT_TEST(test_template_grf_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    node_sample input(12);
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.add_vertex(ft_move(input));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(12, input.value);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O23
FT_TEST(test_template_grf_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.add_edge(0, 0);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O24
FT_TEST(test_template_grf_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.bfs(0U, [&](const node_sample &) { ++calls; });

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O25
FT_TEST(test_template_grf_o25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t calls = 0;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.dfs(0U, [&](const node_sample &) { ++calls; });

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O26
FT_TEST(test_template_grf_o26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_vector<ft_size_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.neighbors(0, output);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(81U, output[0]);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> adjacent;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, adjacent.initialize());
        owner.neighbors(0U, adjacent);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, adjacent.size());
        FT_ASSERT_EQ(1U, adjacent[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O27
FT_TEST(test_template_grf_o27)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O28
FT_TEST(test_template_grf_o28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O29
FT_TEST(test_template_grf_o29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O30
FT_TEST(test_template_grf_o30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O31
FT_TEST(test_template_grf_o31)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}

// GRF-O32
FT_TEST(test_template_grf_o32)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_graph<node_sample> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.add_vertex(node_sample(4)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.add_vertex(node_sample(7)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(2U, owner.size());
    {
        ft_vector<ft_size_t> output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        owner.neighbors(0U, output);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(1U, output.size());
        FT_ASSERT_EQ(1U, output[0]);
    }
    int32_t trace = 0;
    owner.bfs(0U, [&](const node_sample &item) { trace = trace * 10 + item.value; });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(47, trace);
    return (1);
}
