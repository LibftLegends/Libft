#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Relationships/relationships.hpp"

FT_TEST(test_ai_relationships_directed)
{
    ft_ai_bond bonds[2]{};
    ft_size_t index = 7;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_influence(bonds, 2, {2,5,-2,7,9}, index));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_influence(bonds, 2, {3,1,1,1,1}, index));
    bonds[0].subject = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_influence(bonds, 2, {3,INT32_MIN,INT32_MAX,-1,3}, index));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(-1000, bonds[1].trust);
    FT_ASSERT_EQ(1000, bonds[1].hostility);
    FT_ASSERT_EQ(0, bonds[1].loyalty);
    FT_ASSERT_EQ(4, bonds[1].reputation);
    return (1);
}

FT_TEST(test_ai_relationships_capacity)
{
    ft_ai_bond bond{2,9,0,0,0};
    ft_size_t index = 4;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_influence(&bond, 1, {}, index));
    FT_ASSERT_EQ(FT_ERR_FULL, ai_influence(&bond, 1, {1,1,1,1,1}, index));
    FT_ASSERT_EQ(4U, index);
    bond.subject = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_influence(&bond, 1, {1,1,1,1,1}, index));
    FT_ASSERT_EQ(1, bond.trust);
    return (1);
}
