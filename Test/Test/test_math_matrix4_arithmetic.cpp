#include "test_math_matrix_entries.hpp"

FT_TEST(test_math_matrix4_row_major_transform)
{
    const matrix4 mapping(1, 2, 0, 3,
        0, 1, 4, 5,
        2, 0, 1, 6,
        1, 1, 1, 2);
    const vector4 input(2, 3, 4, 2);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(14, result.get_x());
    FT_ASSERT_DOUBLE_EQ(29, result.get_y());
    FT_ASSERT_DOUBLE_EQ(20, result.get_z());
    FT_ASSERT_DOUBLE_EQ(13, result.get_w());
    return (1);
}

FT_TEST(test_math_matrix4_inverse_multiple_pivots)
{
    const matrix4 input(0, 1, 0, 0,
        0, 0, 1, 0,
        1, 0, 0, 0,
        0, 0, 0, 1);
    const matrix4 result = input.invert();
    const double expected[4][4] = {
        {0, 0, 1, 0},
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 0, 1}
    };

    return (check_matrix_entries(result, expected));
}

FT_TEST(test_math_matrix4_translate_direction)
{
    const matrix4 mapping = matrix4::make_translation(5, 7, 11);
    const vector4 input(1, 2, 3, 0);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(2, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    FT_ASSERT_DOUBLE_EQ(0, result.get_w());
    return (1);
}

FT_TEST(test_math_matrix4_scale_preserves_weight)
{
    const matrix4 mapping = matrix4::make_scale(2, 3, 4);
    const vector4 input(1, 2, 3, 2);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(12, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

FT_TEST(test_math_matrix4_rotation_x_preserves_weight)
{
    constexpr double QUARTER_TURN = 1.57079632679489661923;
    const matrix4 mapping = matrix4::make_rotation_x(QUARTER_TURN);
    const vector4 input(0, 1, 0, 2);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

FT_TEST(test_math_matrix4_rotation_y_preserves_weight)
{
    constexpr double QUARTER_TURN = 1.57079632679489661923;
    const matrix4 mapping = matrix4::make_rotation_y(QUARTER_TURN);
    const vector4 input(0, 0, 1, 2);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

FT_TEST(test_math_matrix4_rotation_z_preserves_weight)
{
    constexpr double QUARTER_TURN = 1.57079632679489661923;
    const matrix4 mapping = matrix4::make_rotation_z(QUARTER_TURN);
    const vector4 input(1, 0, 0, 2);
    const vector4 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}
