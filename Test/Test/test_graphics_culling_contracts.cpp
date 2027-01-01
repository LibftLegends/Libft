#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Culling/culling.hpp"

FT_TEST(test_graphics_culling_edges)
{
    ft_bool visible = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cull_visible({0,0,10,10},{10,0,5,5},visible));
    FT_ASSERT_EQ(0, visible);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cull_visible({0,0,10,10},{-2,-2,3,3},visible));
    FT_ASSERT_EQ(1, visible);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cull_visible({0,0,10,10},{1,1,0,1},visible));
    FT_ASSERT_EQ(0, visible);
    return (1);
}

FT_TEST(test_graphics_culling_overflow)
{
    ft_bool visible = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cull_visible({INT32_MAX,0,2,2},{INT32_MAX,1,9,1},visible));
    FT_ASSERT_EQ(1, visible);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cull_visible({},{},visible));
    FT_ASSERT_EQ(1, visible);
    return (1);
}
