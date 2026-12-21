#include "test_math_matrix_entries.hpp"

FT_TEST(test_math_matrix3_row_major_transform)
{
    const matrix3 mapping(2, 3, 5,
        7, 11, 13,
        17, 19, 23);
    const vector3 input(1, 2, 3);
    const vector3 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(23, result.get_x());
    FT_ASSERT_DOUBLE_EQ(68, result.get_y());
    FT_ASSERT_DOUBLE_EQ(124, result.get_z());
    return (1);
}

FT_TEST(test_math_matrix3_inverse_entries)
{
    const matrix3 input(1, 2, 3,
        0, 1, 4,
        5, 6, 0);
    const matrix3 result = input.invert();
    const double expected[3][3] = {
        {-24, 18, 5},
        {20, -15, -4},
        {-5, 4, 1}
    };

    return (check_matrix_entries(result, expected));
}

FT_TEST(test_math_matrix3_general_product)
{
    const matrix3 left(1, 2, 3,
        4, 5, 6,
        7, 8, 10);
    const matrix3 right(2, 0, 1,
        3, 1, 0,
        4, 2, 1);
    const matrix3 result = left.multiply(right);
    const double expected[3][3] = {
        {20, 8, 4},
        {47, 17, 10},
        {78, 28, 17}
    };

    return (check_matrix_entries(result, expected));
}

FT_TEST(test_math_matrix3_reversed_product)
{
    const matrix3 left(1, 2, 3,
        4, 5, 6,
        7, 8, 10);
    const matrix3 right(2, 0, 1,
        3, 1, 0,
        4, 2, 1);
    const matrix3 result = right.multiply(left);
    const double expected[3][3] = {
        {9, 12, 16},
        {7, 11, 15},
        {19, 26, 34}
    };

    return (check_matrix_entries(result, expected));
}
