#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Group/group.hpp"

FT_TEST(test_ai_group_additional_boundaries)
{
    ft_ai_member member{};
    ft_ai_destination destination{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_formation(&member,1,0,0,1,&destination));
    return (1);
}

FT_TEST(test_ai_group_regroup)
{
    ft_ai_member pack[2] = {{7,5,-2,3,1},{1,5,4,0,1}};
    ft_ai_destination targets[2]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_formation(pack, 2, 8, 0, -1, targets));
    FT_ASSERT_EQ(1U, targets[0].leader);
    FT_ASSERT_EQ(10, targets[0].x);
    FT_ASSERT_EQ(3, targets[0].y);
    pack[1].available = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_formation(pack, 2, 8, 0, 1, targets));
    FT_ASSERT_EQ(7U, targets[0].leader);
    FT_ASSERT_EQ(8, targets[0].x);
    FT_ASSERT_EQ(0U, targets[1].leader);
    return (1);
}

FT_TEST(test_ai_group_rollback)
{
    ft_ai_member pack[2] = {{7,5,0,0,1},{1,4,INT32_MIN,0,1}};
    ft_ai_destination targets[2]{};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_formation(pack, 2, 0, 0, -1, targets));
    FT_ASSERT_EQ(0U, targets[0].leader);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_formation(pack, 2, 0, 0, 0, targets));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_formation(pack, 0, 0, 0, 1, targets));
    return (1);
}
