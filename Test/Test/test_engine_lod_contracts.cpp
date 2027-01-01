#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/LOD/lod.hpp"

FT_TEST(test_engine_lod_hysteresis)
{
    ft_detail_band bands[3] = {{8,10,1,1},{18,20,3,2},{40,50,6,3}};
    ft_size_t level = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 3, 10, level));
    FT_ASSERT_EQ(0U, level);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 3, 11, level));
    FT_ASSERT_EQ(1U, level);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 3, 9, level));
    FT_ASSERT_EQ(1U, level);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 3, UINT32_MAX, level));
    FT_ASSERT_EQ(2U, level);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 3, 8, level));
    FT_ASSERT_EQ(0U, level);
    return (1);
}

FT_TEST(test_engine_lod_invalid)
{
    ft_detail_band bands[2] = {{8,10,1,1},{10,20,1,2}};
    ft_size_t level = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lod_select(bands, 2, 0, level));
    FT_ASSERT_EQ(1U, level);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lod_select(nullptr, 2, 0, level));
    bands[1].enter = 11;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lod_select(bands, 2, 0, level));
    FT_ASSERT_EQ(0U, level);
    return (1);
}
