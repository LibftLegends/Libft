#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation2D/navigation2d.hpp"

FT_TEST(test_ai_navigation2d_additional_boundaries)
{
    ft_route_cost result{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_platform_route(nullptr,0,nullptr,0,0,0,15,result));
    return (1);
}

FT_TEST(test_ai_navigation2d_alternatives)
{
    ft_platform_link links[5] = {{0,1,FT_WALK,4},{1,2,FT_CLIMB,4},{0,2,FT_JUMP,5},{2,3,FT_DROP,2},{2,0,FT_DROP,1}};
    ft_route_cost scratch[4]{}, result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_platform_route(links, 5, scratch, 4, 0, 3, 15, result));
    FT_ASSERT_EQ(2U, result.first);
    FT_ASSERT_EQ(7U, result.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_platform_route(links, 5, scratch, 4, 0, 3, 13, result));
    FT_ASSERT_EQ(0U, result.first);
    FT_ASSERT_EQ(10U, result.ticks);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_platform_route(links, 5, scratch, 4, 0, 3, 7, result));
    FT_ASSERT_EQ(10U, result.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_platform_route(links, 5, scratch, 4, 3, 3, 0, result));
    FT_ASSERT_EQ(SIZE_MAX, result.first);
    FT_ASSERT_EQ(0U, result.ticks);
    return (1);
}

FT_TEST(test_ai_navigation2d_bad_link)
{
    ft_platform_link edge{0,1,3,1};
    ft_route_cost scratch[2]{}, result{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_platform_route(&edge, 1, scratch, 2, 0, 1, 15, result));
    edge.action = FT_JUMP;
    edge.ticks = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_platform_route(&edge, 1, scratch, 2, 0, 1, 15, result));
    edge.ticks = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_platform_route(&edge, 1, scratch, 2, 0, 1, 15, result));
    FT_ASSERT_EQ(UINT32_MAX, result.ticks);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_platform_route(&edge, 1, scratch, 2, 1, 0, 15, result));
    return (1);
}
