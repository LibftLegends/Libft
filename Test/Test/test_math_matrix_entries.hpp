#ifndef TEST_MATH_MATRIX_ENTRIES_HPP
# define TEST_MATH_MATRIX_ENTRIES_HPP

#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

template <typename Matrix, ft_size_t Dimension>
static int32_t check_matrix_entries(const Matrix &result,
    const double (&expected)[Dimension][Dimension])
{
    ft_size_t row = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    while (row < Dimension)
    {
        ft_size_t column = 0;
        while (column < Dimension)
        {
            FT_ASSERT_DOUBLE_EQ(expected[row][column], result._m[row][column]);
            ++column;
        }
        ++row;
    }
    return (1);
}

#endif
