#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/WorldPartition/world_partition.hpp"

FT_TEST(test_engine_world_partition_signed_cells)
{
    ft_region_key region{}, offset{};
    int32_t value = -500;
    while (value <= 500)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, partition_local({value, -value, INT32_MIN},
            {7, 9, 3}, region, offset));
        FT_ASSERT_EQ(value, region.x * 7 + offset.x);
        FT_ASSERT_EQ(-value, region.y * 9 + offset.y);
        FT_ASSERT_EQ(1, offset.x >= 0 && offset.x < 7 && offset.y >= 0 && offset.y < 9);
        FT_ASSERT_EQ(1, offset.z);
        value++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, partition_local({}, {}, region, offset));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, partition_local({}, {1, 1, 1}, region, region));
    FT_ASSERT_EQ(1, offset.z);
    return (1);
}

FT_TEST(test_engine_world_partition_prediction)
{
    ft_partition grid{{10, 10, 1}, {2, 1, 0}, 6, 3};
    ft_region_window target{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, partition_window(grid, {-1, 20, 0}, {-2, 9, 0}, target));
    FT_ASSERT_EQ(-1, target.center.x);
    FT_ASSERT_EQ(2, target.center.y);
    FT_ASSERT_EQ(-2, target.ahead.x);
    FT_ASSERT_EQ(3, target.ahead.y);
    grid.radius.y = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, partition_window(grid, {}, {}, target));
    FT_ASSERT_EQ(3, target.ahead.y);
    return (1);
}
