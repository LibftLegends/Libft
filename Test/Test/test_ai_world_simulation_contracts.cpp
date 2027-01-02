#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/WorldSimulation/world_simulation.hpp"

FT_TEST(test_ai_world_simulation_additional_boundaries)
{
    ft_population group{2,1,1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_population_step(nullptr,1,nullptr,0,1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_population_step(&group,1,nullptr,0,1));
    FT_ASSERT_EQ(2U, group.size);
    return (1);
}

FT_TEST(test_ai_world_simulation_migration)
{
    ft_population groups[3] = {{8,10,1},{4,5,0},{1,5,-1}};
    ft_population_flow routes[2] = {{0,1,3},{1,2,2}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_step(groups, 3, routes, 2, 2));
    FT_ASSERT_EQ(9U, groups[0].size);
    FT_ASSERT_EQ(1U, groups[1].size);
    FT_ASSERT_EQ(4U, groups[2].size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_step(groups, 3, routes, 2, 0));
    FT_ASSERT_EQ(1U, groups[1].size);
    return (1);
}

FT_TEST(test_ai_world_simulation_rollback)
{
    ft_population groups[2] = {{0,UINT32_MAX,INT32_MAX},{4,5,INT32_MIN}};
    ft_population_flow route{0,2,UINT32_MAX};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_population_step(groups, 2, &route, 1, UINT32_MAX));
    FT_ASSERT_EQ(4U, groups[1].size);
    route.destination = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_step(groups, 2, &route, 1, UINT32_MAX));
    FT_ASSERT_EQ(UINT32_MAX - 5U, groups[0].size);
    FT_ASSERT_EQ(5U, groups[1].size);
    return (1);
}

FT_TEST(test_ai_world_simulation_resume)
{
    ft_population groups[] = {{5, 5, 1}, {0, 20, 0}};
    const ft_population_flow flow{0, 1, 2};
    uint64_t last = 9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2, &flow, 1, 13, 0, last));
    FT_ASSERT_EQ(9U, last);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2, &flow, 1, 13, 2, last));
    FT_ASSERT_EQ(11U, last);
    FT_ASSERT_EQ(2U, groups[0].size);
    FT_ASSERT_EQ(4U, groups[1].size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2, &flow, 1, 13, 9, last));
    FT_ASSERT_EQ(13U, last);
    FT_ASSERT_EQ(0U, groups[0].size);
    FT_ASSERT_EQ(8U, groups[1].size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2, &flow, 1, 13, 9, last));
    FT_ASSERT_EQ(8U, groups[1].size);
    return (1);
}

FT_TEST(test_ai_world_simulation_catch_up_limits)
{
    ft_population groups[] = {{4, UINT32_MAX, INT32_MIN}, {2, UINT32_MAX, INT32_MAX}};
    ft_population_flow flows[] = {{1, 0, 2}, {0, 2, 1}};
    uint64_t last = UINT64_MAX - 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_population_catch_up(groups, 2,
            flows, 2, UINT64_MAX, 2, last));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_population_catch_up(groups, 2,
            nullptr, 0, 0, 2, last));
    FT_ASSERT_EQ(UINT64_MAX - 2, last);
    FT_ASSERT_EQ(4U, groups[0].size);
    FT_ASSERT_EQ(2U, groups[1].size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2,
            nullptr, 0, UINT64_MAX, UINT32_MAX, last));
    FT_ASSERT_EQ(UINT64_MAX, last);
    FT_ASSERT_EQ(0U, groups[0].size);
    FT_ASSERT_EQ(UINT32_MAX, groups[1].size);
    last = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_population_catch_up(groups, 2,
            nullptr, 0, UINT64_MAX, UINT32_MAX, last));
    FT_ASSERT_EQ(UINT32_MAX, last);
    FT_ASSERT_EQ(UINT32_MAX, groups[1].size);
    return (1);
}
