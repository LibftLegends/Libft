#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Fluid/fluid.hpp"

FT_TEST(test_physics_fluid_additional_boundaries)
{
    double vx = 0.0, vy = 1.7e308;
    ft_fluid water{{0,0,2,2},0,0,0,-1.7e308};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, fluid_step({0,0,1,1},water,vx,vy));
    FT_ASSERT_EQ(1, (vy > 1e308));
    return (1);
}

FT_TEST(test_physics_fluid_submerged)
{
    ft_fluid water{{0,5,10,10},4,0,1,2};
    double vx = 0, vy = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fluid_step({0,0,10,10},water,vx,vy));
    FT_ASSERT_EQ(1, (vx > 1.99 && vx < 2.01 && vy < 0.01 && vy > -0.01));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fluid_step({0,5,10,10},water,vx,vy));
    FT_ASSERT_EQ(1, (vx > 3.99 && vy < -1.99));
    return (1);
}

FT_TEST(test_physics_fluid_dry)
{
    ft_fluid water{{0,5,10,10},4,0,1,2};
    double vx = 1, vy = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fluid_step({0,0,1,5},water,vx,vy));
    FT_ASSERT_EQ(1, (vx < 1.01 && vy > 1.99));
    water.drag = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fluid_step({0,5,1,5},water,vx,vy));
    return (1);
}
