#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/WorldInspector/world_inspector.hpp"

FT_TEST(test_development_world_inspector_detached)
{
    ft_region_slot slots[2]{};
    slots[0].phase.store(FT_REGION_RESIDENT);
    slots[0].dirty = 1;
    slots[1].phase.store(FT_REGION_LOADING);
    ft_region_pool pool{slots,2,{}};
    ft_world_actor actors[2] = {{1,{},0,1},{2,{1,0,0},0,1}};
    ft_world_report report{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inspect_world(pool,{actors,2,nullptr,nullptr,nullptr},report));
    FT_ASSERT_EQ(2U, report.active);
    FT_ASSERT_EQ(1U, report.resident);
    FT_ASSERT_EQ(1U, report.dirty);
    FT_ASSERT_EQ(1U, report.pending);
    FT_ASSERT_EQ(1U, report.detached);
    actors[1].active = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inspect_world(pool,{actors,2,nullptr,nullptr,nullptr},report));
    FT_ASSERT_EQ(0U, report.detached);
    return (1);
}

FT_TEST(test_development_world_inspector_invalid)
{
    ft_world_report report{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, inspect_world({}, {}, report));
    FT_ASSERT_EQ(0U, report.actors);
    return (1);
}
