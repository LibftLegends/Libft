#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Environment/environment.hpp"

FT_TEST(test_engine_environment_interpolate)
{
    ft_climate sample{-20,-10,0,500};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, climate_transition(sample,{40,6,800,400},500,sample));
    FT_ASSERT_EQ(10, sample.temperature);
    FT_ASSERT_EQ(-2, sample.wind);
    FT_ASSERT_EQ(400U, sample.precipitation);
    FT_ASSERT_EQ(450U, sample.fog);
    return (1);
}

FT_TEST(test_engine_environment_invalid)
{
    ft_climate sample{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, climate_transition({}, {0,0,0,1001}, 0, sample));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, climate_transition({}, {INT32_MIN,INT32_MAX,0,0}, 1000, sample));
    FT_ASSERT_EQ(INT32_MAX, sample.wind);
    FT_ASSERT_EQ(INT32_MIN, sample.temperature);
    return (1);
}
