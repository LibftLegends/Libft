#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Spatial/spatial.hpp"
#include <limits>

static int32_t check_gains(ft_audio_listener listener, ft_audio_source source,
    uint32_t left, uint32_t right)
{
    ft_stereo_gain result = {9999U, 9999U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_spatial_gains(listener, source, result));
    FT_ASSERT_EQ(left, result.left);
    FT_ASSERT_EQ(right, result.right);
    return (1);
}

FT_TEST(test_audio_spatial_coincident)
{
    return (check_gains({}, {{0, 0, 0}, 2.0, 10.0}, 1000U, 1000U));
}

FT_TEST(test_audio_spatial_inner_front)
{
    return (check_gains({}, {{0, 0, -2}, 2.0, 10.0}, 1000U, 1000U));
}

FT_TEST(test_audio_spatial_outer_boundary)
{
    return (check_gains({}, {{0, 0, 10}, 2.0, 10.0}, 0U, 0U));
}

FT_TEST(test_audio_spatial_outside)
{
    return (check_gains({}, {{11, 0, 0}, 2.0, 10.0}, 0U, 0U));
}

FT_TEST(test_audio_spatial_inner_left)
{
    return (check_gains({}, {{-1, 0, 0}, 2.0, 10.0}, 1000U, 500U));
}

FT_TEST(test_audio_spatial_inner_right)
{
    return (check_gains({}, {{1, 0, 0}, 2.0, 10.0}, 500U, 1000U));
}

FT_TEST(test_audio_spatial_hard_left)
{
    return (check_gains({}, {{-2, 0, 0}, 2.0, 10.0}, 1000U, 0U));
}

FT_TEST(test_audio_spatial_hard_right)
{
    return (check_gains({}, {{2, 0, 0}, 2.0, 10.0}, 0U, 1000U));
}

FT_TEST(test_audio_spatial_half_level)
{
    return (check_gains({}, {{0, 0, -6}, 2.0, 10.0}, 500U, 500U));
}

FT_TEST(test_audio_spatial_height)
{
    return (check_gains({}, {{0, 6, 0}, 2.0, 10.0}, 500U, 500U));
}

FT_TEST(test_audio_spatial_behind)
{
    return (check_gains({}, {{0, 0, 8}, 2.0, 10.0}, 250U, 250U));
}

FT_TEST(test_audio_spatial_off_axis)
{
    return (check_gains({}, {{3, 0, -4}, 2.0, 10.0}, 250U, 625U));
}

FT_TEST(test_audio_spatial_off_axis_mirror)
{
    return (check_gains({}, {{-3, 4, 0}, 2.0, 10.0}, 625U, 250U));
}

FT_TEST(test_audio_spatial_translated)
{
    return (check_gains({{10, 30, -90}, {1, 0, 0}}, {{13, 30, -94}, 2.0, 10.0}, 250U, 625U));
}

FT_TEST(test_audio_spatial_rotated_right)
{
    return (check_gains({{}, {0, 0, -5}}, {{0, 0, -6}, 2.0, 10.0}, 0U, 500U));
}

FT_TEST(test_audio_spatial_rotated_up)
{
    return (check_gains({{}, {0, -1, 0}}, {{0, 6, 0}, 2.0, 10.0}, 500U, 0U));
}

FT_TEST(test_audio_spatial_diagonal_axis)
{
    return (check_gains({{}, {3, 4, 0}}, {{4, -3, 0}, 2.0, 10.0}, 625U, 625U));
}

FT_TEST(test_audio_spatial_zero_inner_origin)
{
    return (check_gains({}, {{0, 0, 0}, 0.0, 10.0}, 1000U, 1000U));
}

FT_TEST(test_audio_spatial_zero_inner_cutoff)
{
    return (check_gains({}, {{-5, 0, 0}, 0.0, 10.0}, 500U, 0U));
}

FT_TEST(test_audio_spatial_huge_axis)
{
    return (check_gains({{}, {1e300, 0, 0}}, {{6, 0, 0}, 2.0, 10.0}, 0U, 500U));
}

FT_TEST(test_audio_spatial_tiny_axis)
{
    return (check_gains({{}, {-1e-300, 0, 0}}, {{6, 0, 0}, 2.0, 10.0}, 500U, 0U));
}

FT_TEST(test_audio_spatial_large_coordinates)
{
    return (check_gains({}, {{3e200, 4e200, 0}, 2e200, 1e201}, 250U, 625U));
}

FT_TEST(test_audio_spatial_small_coordinates)
{
    return (check_gains({}, {{3e-200, 4e-200, 0}, 2e-200, 1e-199}, 250U, 625U));
}

FT_TEST(test_audio_spatial_round_half_up)
{
    return (check_gains({}, {{0, 0, 1}, 0.0, 2000.0}, 1000U, 1000U));
}

FT_TEST(test_audio_spatial_round_below_half)
{
    return (check_gains({}, {{0, 0, 1999.1}, 0.0, 2000.0}, 0U, 0U));
}

static int32_t check_rejected(ft_audio_listener listener, ft_audio_source source, int32_t error)
{
    ft_stereo_gain result = {123U, 987U};

    FT_ASSERT_EQ(error, audio_spatial_gains(listener, source, result));
    FT_ASSERT_EQ(123U, result.left);
    FT_ASSERT_EQ(987U, result.right);
    return (1);
}

static constexpr double INFINITE_VALUE = std::numeric_limits<double>::infinity();
static constexpr double NOT_A_NUMBER = std::numeric_limits<double>::quiet_NaN();

FT_TEST(test_audio_spatial_reject_zero_axis)
{
    return (check_rejected({{}, {0, 0, 0}}, {}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_infinite_axis)
{
    return (check_rejected({{}, {1, INFINITE_VALUE, 0}}, {}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_nan_listener)
{
    return (check_rejected({{0, 0, NOT_A_NUMBER}}, {}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_infinite_source)
{
    return (check_rejected({}, {{-INFINITE_VALUE, 0, 1}}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_nan_source)
{
    return (check_rejected({}, {{1, NOT_A_NUMBER, 0}}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_negative_inner)
{
    return (check_rejected({}, {{}, -1, 2}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_equal_radii)
{
    return (check_rejected({}, {{}, 2, 2}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_reversed_radii)
{
    return (check_rejected({}, {{}, 2, 1}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_nan_inner)
{
    return (check_rejected({}, {{}, NOT_A_NUMBER, 2}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_infinite_outer)
{
    return (check_rejected({}, {{}, 0, INFINITE_VALUE}, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_spatial_reject_coordinate_overflow)
{
    return (check_rejected({{-1e308, 0, 0}}, {{1e308, 0, 0}}, FT_ERR_OUT_OF_RANGE));
}
