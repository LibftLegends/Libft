#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_statistics_math_stat_fu_01_median)
{
    const double original[33] = {
        33.0, 1.0, 32.0, 2.0, 31.0, 3.0, 30.0, 4.0, 29.0, 5.0, 28.0,
        6.0, 27.0, 7.0, 26.0, 8.0, 25.0, 9.0, 24.0, 10.0, 23.0, 11.0,
        22.0, 12.0, 21.0, 13.0, 20.0, 14.0, 19.0, 15.0, 18.0, 16.0, 17.0
    };
    double values[33];
    ft_size_t index = 0;

    while (index < 33)
    {
        values[index] = original[index];
        ++index;
    }
    FT_ASSERT_DOUBLE_EQ(17.0, ft_median(values, 33));
    index = 0;
    while (index < 33)
    {
        FT_ASSERT_DOUBLE_EQ(original[index], values[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_math_statistics_math_stat_fu_02_mode)
{
    const double original[33] = {
        0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0,
        11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0, 20.0, 21.0,
        22.0, 23.0, 24.0, 25.0, 26.0, 27.0, 28.0, 29.0, 30.0, 7.0, 7.0
    };
    double values[33];
    ft_size_t index = 0;

    while (index < 33)
    {
        values[index] = original[index];
        ++index;
    }
    FT_ASSERT_DOUBLE_EQ(7.0, ft_mode(values, 33));
    index = 0;
    while (index < 33)
    {
        FT_ASSERT_DOUBLE_EQ(original[index], values[index]);
        ++index;
    }
    return (1);
}
