#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Schedule/schedule.hpp"

FT_TEST(test_ai_schedule_overnight)
{
    ft_ai_routine jobs[2] = {{20,8,1,1},{0,2,2,2}};
    uint32_t action = 0, left = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_routine_at(jobs, 2, 24, 49, action, left));
    FT_ASSERT_EQ(2U, action);
    FT_ASSERT_EQ(1U, left);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_routine_at(jobs, 2, 24, 50, action, left));
    FT_ASSERT_EQ(1U, action);
    FT_ASSERT_EQ(2U, left);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_routine_at(jobs, 2, 24, 52, action, left));
    FT_ASSERT_EQ(2U, left);
    return (1);
}

FT_TEST(test_ai_schedule_invalid)
{
    ft_ai_routine jobs[2] = {{0,24,1,1},{24,1,2,2}};
    uint32_t action = 9, left = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_routine_at(jobs, 2, 24, 1, action, left));
    FT_ASSERT_EQ(9U, action);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_routine_at(jobs, 1, 0, 0, action, left));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_routine_at(jobs, 1, 24, UINT64_MAX, action, left));
    FT_ASSERT_EQ(1U, action);
    return (1);
}
