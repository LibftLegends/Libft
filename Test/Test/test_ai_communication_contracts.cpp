#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Communication/communication.hpp"

FT_TEST(test_ai_communication_additional_boundaries)
{
    ft_ai_memory item{};
    ft_ai_listener sender{1,1,1,{}};
    ft_ai_listener other{0,-1,-1,{&item,1}};
    ft_size_t cursor = 0;
    ft_ai_memory fact{1,0,9,9,1,8};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_broadcast(sender,&other,1,3,fact,2,cursor));
    other.id = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_broadcast(sender,&other,1,3,fact,2,cursor));
    FT_ASSERT_EQ(9, item.x);
    FT_ASSERT_EQ(1U, cursor);
    return (1);
}

FT_TEST(test_ai_communication_retry)
{
    ft_ai_memory items[3]{};
    ft_ai_listener group[3] = {{1,0,0,{items,1}},{2,3,4,{items+1,1}},{3,6,0,{items+2,1}}};
    items[1] = {8,0,0,0,0,9};
    ft_size_t cursor = 0;
    ft_ai_memory fact{9,2,7,8,2,5};
    FT_ASSERT_EQ(FT_ERR_FULL, ai_broadcast(group[0], group, 3, 5, fact, 4, cursor));
    FT_ASSERT_EQ(1U, cursor);
    items[1] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_broadcast(group[0], group, 3, 5, fact, 4, cursor));
    FT_ASSERT_EQ(3U, cursor);
    FT_ASSERT_EQ(0U, items[0].subject);
    FT_ASSERT_EQ(2U, items[1].observed);
    FT_ASSERT_EQ(0U, items[2].subject);
    return (1);
}

FT_TEST(test_ai_communication_extremes)
{
    ft_ai_memory item{};
    ft_ai_listener sender{1,INT32_MIN,INT32_MIN,{}};
    ft_ai_listener other{2,INT32_MAX,INT32_MAX,{&item,1}};
    ft_size_t cursor = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_broadcast(sender, &other, 1, UINT32_MAX, {2,0,0,0,0,1}, 0, cursor));
    FT_ASSERT_EQ(0U, item.subject);
    cursor = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_broadcast(sender, &other, 1, 0, {}, 0, cursor));
    FT_ASSERT_EQ(0U, cursor);
    return (1);
}
