#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/ScenarioBuilder/scenario_builder.hpp"

FT_TEST(test_development_scenario_builder_additional_boundaries)
{
    ft_scenario_action actions[4]{};
    ft_scenario_builder builder{actions,0,4,10};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scenario_hold(builder,1,3,2));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, scenario_hold(builder,1,2,6));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, scenario_hold(builder, 1, 4, 1));
    FT_ASSERT_EQ(2U, builder.count);
    return (1);
}

FT_TEST(test_development_scenario_builder_order)
{
    ft_scenario_action actions[5]{};
    ft_scenario_builder builder{actions,0,5,10};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scenario_hold(builder,1,7,3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scenario_hold(builder,1,4,3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scenario_hold(builder,2,2,5));
    FT_ASSERT_EQ(2U, actions[0].tick);
    FT_ASSERT_EQ(1, actions[4].pressed);
    FT_ASSERT_EQ(5U, builder.count);
    FT_ASSERT_EQ(FT_ERR_FULL, scenario_hold(builder,3,1,2));
    return (1);
}

FT_TEST(test_development_scenario_builder_overlap)
{
    ft_scenario_action actions[4]{};
    ft_scenario_builder builder{actions,0,4,10};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scenario_hold(builder,1,3,2));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, scenario_hold(builder,1,4,2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scenario_hold(builder,64,1,2));
    FT_ASSERT_EQ(2U, builder.count);
    return (1);
}
