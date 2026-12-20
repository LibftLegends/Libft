#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/graph.hpp"

FT_TEST(test_template_graph_grf_g01u_add_vertex_uninitialised)
{
    ft_graph<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_vertex(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g01d_add_vertex_destroyed)
{
    ft_graph<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_vertex(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g02u_add_vertex_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_vertex(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g02d_add_vertex_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_vertex(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g03u_add_edge_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_edge(0, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g03d_add_edge_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_edge(0, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g04u_bfs_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.bfs(0, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g04d_bfs_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.bfs(0, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g05u_dfs_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dfs(0, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g05d_dfs_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dfs(0, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g06u_neighbors_uninitialised)
{
    ft_graph<int32_t> owner;
    ft_vector<ft_size_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.neighbors(0, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g06d_neighbors_destroyed)
{
    ft_graph<int32_t> owner;
    ft_vector<ft_size_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.neighbors(0, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g07u_size_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g07d_size_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g08u_empty_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g08d_empty_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g09u_clear_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g09d_clear_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g10u_enable_thread_safety_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g10d_enable_thread_safety_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g11u_is_thread_safe_uninitialised)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g11d_is_thread_safe_destroyed)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g12u_lock_uninitialised)
{
    ft_graph<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_g12d_lock_destroyed)
{
    ft_graph<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}
