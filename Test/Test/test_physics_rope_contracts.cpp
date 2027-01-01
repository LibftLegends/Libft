#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Rope/rope.hpp"

FT_TEST(test_physics_rope_additional_boundaries)
{
    ft_rope_node nodes[2] = {{0,0,0,0,0},{6,0,6,0,0}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rope_step(nodes,2,2,0,1,1));
    FT_ASSERT_EQ(1, (nodes[0].x > 1.99 && nodes[1].x < 4.01));
    return (1);
}

FT_TEST(test_physics_rope_swing)
{
    ft_rope_node nodes[2] = {{0,0,0,0,1},{3,0,3,0,0}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rope_step(nodes,2,5,4,1,8));
    FT_ASSERT_EQ(1, (nodes[1].y > 3.99 && nodes[1].y < 4.01));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rope_step(nodes,2,5,4,1,8));
    FT_ASSERT_EQ(1, (nodes[1].x < 3 && nodes[1].y < 5));
    FT_ASSERT_EQ(1, (nodes[0].y < 0.01));
    return (1);
}

FT_TEST(test_physics_rope_invalid)
{
    ft_rope_node nodes[2] = {{},{0,0,0,0,2}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rope_step(nodes,2,1,1,1,1));
    FT_ASSERT_EQ(1, (nodes[0].y < 0.01));
    nodes[1].fixed = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rope_step(nodes,2,1,0,1,1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rope_step(nodes,2,0,0,1,1));
    return (1);
}
