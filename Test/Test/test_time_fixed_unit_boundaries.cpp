#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Time/time.hpp"

FT_TEST(test_time_fixed_unit_tar_01_time_add_seconds)
{
    FT_ASSERT_EQ(INT64_MAX, time_add_seconds(INT64_MAX, 1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_02_time_add_seconds)
{
    FT_ASSERT_EQ(INT64_MIN, time_add_seconds(INT64_MIN, -1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_03_time_add_minutes)
{
    FT_ASSERT_EQ(INT64_MAX, time_add_minutes(INT64_MAX, 1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_04_time_add_minutes)
{
    FT_ASSERT_EQ(INT64_MIN, time_add_minutes(INT64_MIN, -1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_05_time_add_hours)
{
    FT_ASSERT_EQ(INT64_MAX, time_add_hours(INT64_MAX, 1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_06_time_add_hours)
{
    FT_ASSERT_EQ(INT64_MIN, time_add_hours(INT64_MIN, -1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_07_time_add_weeks)
{
    FT_ASSERT_EQ(INT64_MAX, time_add_weeks(INT64_MAX, 1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_08_time_add_weeks)
{
    FT_ASSERT_EQ(INT64_MIN, time_add_weeks(INT64_MIN, -1));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_09_time_floor_to_hour)
{
    FT_ASSERT_EQ(INT64_MIN, time_floor_to_hour(INT64_MIN));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_10_time_floor_to_day)
{
    FT_ASSERT_EQ(INT64_MIN, time_floor_to_day(INT64_MIN));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_11_time_floor_to_week)
{
    FT_ASSERT_EQ(INT64_MIN, time_floor_to_week(INT64_MIN));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_12_time_ceiling_to_hour)
{
    FT_ASSERT_EQ(INT64_MAX, time_ceiling_to_hour(INT64_MAX));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_13_time_ceiling_to_day)
{
    FT_ASSERT_EQ(INT64_MAX, time_ceiling_to_day(INT64_MAX));
    return (1);
}

FT_TEST(test_time_fixed_unit_tar_14_time_ceiling_to_week)
{
    FT_ASSERT_EQ(INT64_MAX, time_ceiling_to_week(INT64_MAX));
    return (1);
}
