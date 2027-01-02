#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/PlatformNavigation/platform_navigation.hpp"

FT_TEST(test_physics_platform_navigation_additional_boundaries)
{
    ft_box2d surfaces[2] = {{0,0,1,1},{}};
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platform_connections(nullptr,1,nullptr,0,{},nullptr,0,count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platform_connections(surfaces,2,nullptr,0,{},nullptr,0,count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platform_connections(surfaces,1,surfaces+1,1,{},nullptr,0,count));
    return (1);
}

FT_TEST(test_physics_platform_navigation_ladder)
{
    ft_box2d surfaces[2] = {{0,0,10,1},{0,10,10,1}};
    ft_box2d ladder{3,0,1,10};
    ft_platform_connection edges[2]{};
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connections(surfaces,2,&ladder,1,{0,4,3,12,10},edges,2,count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(4U, edges[1].action);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connections(surfaces,2,nullptr,0,{0,4,3,12,10},edges,2,count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(8U, edges[0].action);
    return (1);
}

FT_TEST(test_physics_platform_navigation_gap)
{
    ft_box2d surfaces[2] = {{0,0,10,1},{13,0,10,1}};
    ft_platform_connection edges[2]{};
    ft_size_t count = 9;
    FT_ASSERT_EQ(FT_ERR_FULL, platform_connections(surfaces,2,nullptr,0,{0,3,1,1,0},edges,1,count));
    FT_ASSERT_EQ(9U, count);
    FT_ASSERT_EQ(0U, edges[0].action);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connections(surfaces,2,nullptr,0,{0,3,1,1,0},edges,2,count));
    FT_ASSERT_EQ(2U, edges[0].action);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connections(surfaces,2,nullptr,0,{3,3,1,1,0},edges,2,count));
    FT_ASSERT_EQ(1U, edges[0].action);
    return (1);
}

FT_TEST(test_physics_platform_navigation_alternatives)
{
    const ft_box2d surfaces[2] = {{0, 0, 10, 1}, {0, 4, 10, 1}};
    const ft_box2d ladders[2] = {{1, 0, 1, 4}, {6, 0, 1, 4}};
    const ft_platform_limits limits{0, 3, 4, 4, 4};
    ft_platform_connection edges[5]{};
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connection_options(surfaces, 2, ladders, 2,
            limits, nullptr, 0, count));
    FT_ASSERT_EQ(5U, count);
    FT_ASSERT_EQ(FT_ERR_FULL, platform_connection_options(surfaces, 2, ladders, 2,
            limits, edges, 4, count));
    FT_ASSERT_EQ(5U, count);
    FT_ASSERT_EQ(0U, edges[0].action);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connection_options(surfaces, 2, ladders, 2,
            limits, edges, 5, count));
    const uint32_t expected[5] = {4, 8, 2, 4, 2};
    ft_size_t index = 0;
    while (index < count)
    {
        FT_ASSERT_EQ(expected[index], edges[index].action);
        FT_ASSERT_EQ(index / 3, edges[index].from);
        FT_ASSERT_EQ(1U - index / 3, edges[index].to);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connections(surfaces, 2, ladders, 2,
            limits, edges, 2, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(4U, edges[0].action);
    FT_ASSERT_EQ(4U, edges[1].action);
    return (1);
}

FT_TEST(test_physics_platform_navigation_walk_or_jump)
{
    const ft_box2d surfaces[2] = {{0, 0, 4, 1}, {5, 0, 4, 1}};
    ft_platform_connection edges[4]{};
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connection_options(surfaces, 2, nullptr, 0,
            {1, 2, 3, 4, 0}, edges, 4, count));
    FT_ASSERT_EQ(4U, count);
    FT_ASSERT_EQ(1U, edges[0].action);
    FT_ASSERT_EQ(2U, edges[1].action);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platform_connection_options(surfaces, 2, nullptr, 0,
            {1, 2, 3, 4, 0}, nullptr, 4, count));
    FT_ASSERT_EQ(4U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platform_connection_options(surfaces, 2, nullptr, 0,
            {}, nullptr, 0, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}
