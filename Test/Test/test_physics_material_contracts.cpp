#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Material/material.hpp"

FT_TEST(test_physics_material_bounce)
{
    double normal = -8, tangent = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_response({0.5,0.25,2},normal,tangent));
    FT_ASSERT_EQ(1, (normal > 1.99 && normal < 2.01 && tangent > 2.99 && tangent < 3.01));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_response({1,1,7},normal,tangent));
    FT_ASSERT_EQ(1, (tangent < 3.01));
    return (1);
}

FT_TEST(test_physics_material_invalid)
{
    double normal = -1, tangent = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_response({-1,0,0},normal,tangent));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_response({0,0,0},normal,normal));
    FT_ASSERT_EQ(1, (normal < 0));
    return (1);
}
