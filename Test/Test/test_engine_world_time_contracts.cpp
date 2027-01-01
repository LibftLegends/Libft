#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/WorldTime/world_time.hpp"

FT_TEST(test_engine_world_time_fraction_pause_resume)
{
    ft_world_clock clock{0, 0, 5, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_advance(clock, 1));
    FT_ASSERT_EQ(1U, clock.ticks);
    FT_ASSERT_EQ(2U, clock.remainder);
    clock.numerator = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_advance(clock, UINT32_MAX));
    FT_ASSERT_EQ(2U, clock.remainder);
    clock.numerator = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_advance(clock, 2));
    FT_ASSERT_EQ(5U, clock.ticks);
    FT_ASSERT_EQ(0U, clock.remainder);
    return (1);
}

FT_TEST(test_engine_world_time_overflow_recovery)
{
    ft_world_clock clock{UINT64_MAX, 1, UINT32_MAX, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_advance(clock, 1));
    clock.denominator = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_advance(clock, 1));
    clock.denominator = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, world_advance(clock, UINT32_MAX));
    FT_ASSERT_EQ(1U, clock.remainder);
    FT_ASSERT_EQ(UINT64_MAX, clock.ticks);
    clock.ticks = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_advance(clock, UINT32_MAX));
    FT_ASSERT_EQ(UINT32_MAX, clock.ticks);
    return (1);
}

FT_TEST(test_engine_world_time_calendar_boundaries)
{
    ft_world_date date{};
    uint32_t tick = 0;
    while (tick < 2400)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, world_calendar(tick, 24, 10, 20, 6, date));
        FT_ASSERT_EQ(tick / 240, date.year);
        FT_ASSERT_EQ(tick / 24 % 10, date.day);
        FT_ASSERT_EQ(tick % 24, date.tick);
        FT_ASSERT_EQ(tick % 24 < 6 || tick % 24 >= 20, date.daylight);
        tick++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_calendar(0, 0, 1, 0, 1, date));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_calendar(0, 1, 0, 0, 1, date));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_calendar(0, 1, 1, 1, 2, date));
    FT_ASSERT_EQ(23U, date.tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_calendar(0, 1, 1, 0, 0, date));
    FT_ASSERT_EQ(0, date.daylight);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_calendar(0, 1, 1, 0, 1, date));
    FT_ASSERT_EQ(1, date.daylight);
    return (1);
}
