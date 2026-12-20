#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/graph.hpp"

FT_TEST(test_template_graph_grf_l01_initialize_twice)
{
    ft_graph<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_graph_grf_l02_destroy_fresh_then_initialize)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_graph_grf_l04_reinitialize_after_population)
{
    ft_graph<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.add_vertex(7);
    FT_ASSERT_EQ(FT_FALSE, owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    return (1);
}

FT_TEST(test_template_graph_grf_l12_uninitialised_source)
{
    ft_graph<int32_t> owner;
    ft_graph<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
