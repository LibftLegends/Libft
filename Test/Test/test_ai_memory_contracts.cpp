#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Memory/memory.hpp"

FT_TEST(test_ai_memory_additional_boundaries)
{
    ft_ai_memory result{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_recall({},0,0,0,result));
    return (1);
}

FT_TEST(test_ai_memory_expiry)
{
    ft_ai_memory item{}, result{};
    ft_ai_memories table{&item, 1};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_recall(table, 1, 0, 0, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_remember(table, {1,0,-4,5,8,2}, 8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_recall(table, 1, 0, 9, result));
    FT_ASSERT_EQ(-4, result.x);
    FT_ASSERT_EQ(FT_ERR_FULL, ai_remember(table, {2,0,1,1,9,3}, 9));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_recall(table, 1, 0, 10, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_remember(table, {2,0,1,1,9,3}, 10));
    FT_ASSERT_EQ(2U, item.subject);
    return (1);
}

FT_TEST(test_ai_memory_stale)
{
    ft_ai_memory item{};
    ft_ai_memories table{&item, 1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_remember({}, {}, 0));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_remember(table, {1,2,0,0,3,2}, 5));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_remember(table, {1,2,0,0,6,2}, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_remember(table, {1,2,0,0,4,8}, 5));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, ai_remember(table, {1,2,9,9,3,8}, 5));
    FT_ASSERT_EQ(0, item.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_remember(table, {1,2,9,9,UINT64_MAX,8}, UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_recall(table, 1, 2, UINT64_MAX, item));
    FT_ASSERT_EQ(9, item.x);
    return (1);
}
