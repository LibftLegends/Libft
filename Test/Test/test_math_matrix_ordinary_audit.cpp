#include "test_math_matrix_entries.hpp"

FT_TEST(test_math_matrix2_row_major_transform)
{
    const matrix2 mapping(2, 3,
        5, 7);
    const vector2 input(11, 13);
    const vector2 result = mapping.transform(input);

    FT_ASSERT_DOUBLE_EQ(61, result.get_x());
    FT_ASSERT_DOUBLE_EQ(146, result.get_y());
    return (1);
}

FT_TEST(test_math_matrix2_inverse_entries)
{
    const matrix2 input(4, 7,
        2, 6);
    const matrix2 result = input.invert();
    const double expected[2][2] = {
        {0.6, -0.7},
        {-0.2, 0.4}
    };

    return (check_matrix_entries(result, expected));
}

FT_TEST(test_math_matrix2_general_product)
{
    const matrix2 left(1, 2,
        3, 4);
    const matrix2 right(5, 6,
        7, 8);
    const matrix2 result = left.multiply(right);
    const double expected[2][2] = {
        {19, 22},
        {43, 50}
    };

    return (check_matrix_entries(result, expected));
}

FT_TEST(test_math_matrix2_reversed_product)
{
    const matrix2 left(1, 2,
        3, 4);
    const matrix2 right(5, 6,
        7, 8);
    const matrix2 result = right.multiply(left);
    const double expected[2][2] = {
        {23, 34},
        {31, 46}
    };

    return (check_matrix_entries(result, expected));
}
