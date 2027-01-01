#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Regression/regression.hpp"

FT_TEST(test_development_regression_pixels)
{
    uint32_t expected[3]{0,255,1}, actual[3]{1,0,0xff000001};
    ft_regression_result result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, compare_frame(expected,actual,3,1,1,1,result));
    FT_ASSERT_EQ(1U, result.first);
    FT_ASSERT_EQ(2U, result.different);
    FT_ASSERT_EQ(255U, result.peak);
    FT_ASSERT_EQ(0, result.state_changed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, compare_frame(expected,expected,3,0,1,2,result));
    FT_ASSERT_EQ(SIZE_MAX, result.first);
    FT_ASSERT_EQ(1, result.state_changed);
    return (1);
}

FT_TEST(test_development_regression_invalid)
{
    ft_regression_result result{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, compare_frame(nullptr,nullptr,1,0,0,0,result));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, compare_frame(nullptr,nullptr,0,256,0,0,result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, compare_frame(nullptr,nullptr,0,0,0,0,result));
    FT_ASSERT_EQ(0U, result.different);
    return (1);
}
