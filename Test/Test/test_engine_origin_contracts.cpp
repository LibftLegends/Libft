#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Origin/origin.hpp"

FT_TEST(test_engine_origin_additional_boundaries)
{
    ft_region_key local{3,4,5};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, world_local({INT64_MAX,0,0},{INT64_MIN,0,0},local));
    FT_ASSERT_EQ(5, local.z);
    return (1);
}

FT_TEST(test_engine_origin_rebase_extremes)
{
    ft_world_point origin{INT64_MAX, INT64_MIN, 1};
    ft_world_point point{};
    ft_region_key local{INT32_MIN, INT32_MAX, -1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_absolute(local, origin, point));
    FT_ASSERT_EQ(0, point.z);
    ft_region_key result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_local(point, origin, result));
    FT_ASSERT_EQ(INT32_MIN, result.x);
    FT_ASSERT_EQ(INT32_MAX, result.y);
    FT_ASSERT_EQ(-1, result.z);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, world_local({}, origin, result));
    FT_ASSERT_EQ(INT32_MIN, result.x);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, world_absolute({1, 0, 0}, origin, origin));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, world_absolute({0, -1, 0}, origin, origin));
    FT_ASSERT_EQ(INT64_MAX, origin.x);
    FT_ASSERT_EQ(INT64_MIN, origin.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_absolute({-1, 1, 1}, origin, origin));
    FT_ASSERT_EQ(INT64_MAX - 1, origin.x);
    return (1);
}
