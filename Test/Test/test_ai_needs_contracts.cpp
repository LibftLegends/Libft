#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Needs/needs.hpp"

FT_TEST(test_ai_needs_rest)
{
    ft_ai_needs needs{40,60,8,2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_advance_needs(needs, {3,-2,-4,1}, 10));
    FT_ASSERT_EQ(70, needs.hunger);
    FT_ASSERT_EQ(40, needs.fatigue);
    FT_ASSERT_EQ(0, needs.danger);
    FT_ASSERT_EQ(12, needs.exposure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_advance_needs(needs, {INT32_MIN,INT32_MAX,1,0}, UINT32_MAX));
    FT_ASSERT_EQ(0, needs.hunger);
    FT_ASSERT_EQ(1000, needs.fatigue);
    FT_ASSERT_EQ(1000, needs.danger);
    FT_ASSERT_EQ(12, needs.exposure);
    return (1);
}

FT_TEST(test_ai_needs_invalid)
{
    ft_ai_needs needs{40,0,0,-1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_advance_needs(needs, {2,2,2,2}, 10));
    FT_ASSERT_EQ(40, needs.hunger);
    needs.exposure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_advance_needs(needs, {2,2,2,2}, 0));
    FT_ASSERT_EQ(40, needs.hunger);
    return (1);
}
