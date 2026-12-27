#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/roll.hpp"
#include "../../Modules/Math/math_internal.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>


// MROLL-01
FT_TEST(test_math_roll_expression_positive)
{
    int32_t *value = math_roll("+7");
    FT_ASSERT(value != ft_nullptr);
    const int32_t result = *value;
    cma_free(value);
    FT_ASSERT_EQ(7, result);
    return (1);
}

// MROLL-02
FT_TEST(test_math_roll_expression_implicit_count)
{
    int32_t *value = math_roll("d6");
    FT_ASSERT(value != ft_nullptr);
    const int32_t result = *value;
    cma_free(value);
    FT_ASSERT(result >= 1 && result <= 6);
    return (1);
}

// MROLL-03
FT_TEST(test_math_roll_expression_zero_count)
{
    int32_t *value = math_roll("0d6");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-04
FT_TEST(test_math_roll_expression_zero_faces)
{
    int32_t *value = math_roll("d0");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-05
FT_TEST(test_math_roll_expression_trailing_operator)
{
    int32_t *value = math_roll("1+");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-06
FT_TEST(test_math_roll_expression_double_product)
{
    int32_t *value = math_roll("1**2");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-07
FT_TEST(test_math_roll_expression_double_sign)
{
    int32_t *value = math_roll("++2");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-08
FT_TEST(test_math_roll_expression_unmatched_open)
{
    int32_t *value = math_roll("(1+2");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-09
FT_TEST(test_math_roll_expression_negative_divisor)
{
    int32_t *value = math_roll("1/(-2)");
    FT_ASSERT(value != ft_nullptr);
    const int32_t result = *value;
    cma_free(value);
    FT_ASSERT_EQ(0, result);
    return (1);
}

// MROLL-10
FT_TEST(test_math_eval_expression_positive)
{
    int32_t *value = math_eval("+7");
    FT_ASSERT(value != ft_nullptr);
    const int32_t result = *value;
    cma_free(value);
    FT_ASSERT_EQ(7, result);
    return (1);
}

// MROLL-11
FT_TEST(test_math_eval_expression_null)
{
    int32_t *value = math_eval(ft_nullptr);
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-12
FT_TEST(test_math_eval_expression_empty)
{
    int32_t *value = math_eval("");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MROLL-13
FT_TEST(test_math_eval_expression_zero_divisor)
{
    int32_t *value = math_eval("1/0");
    if (value != ft_nullptr)
        cma_free(value);
    FT_ASSERT(value == ft_nullptr);
    return (1);
}

// MRHF-01
FT_TEST(test_math_roll_reader_empty)
{
    char input[] = "";
    FT_ASSERT_EQ(0, math_check_string_number(input));
    return (1);
}

// MRHF-02
FT_TEST(test_math_roll_reader_positive)
{
    char input[] = "+678";
    FT_ASSERT_EQ(1, math_check_string_number(input));
    return (1);
}

// MRHF-03
FT_TEST(test_math_roll_reader_previous_plus)
{
    char input[] = "+3d4";
    int32_t error = 0;
    int32_t index = 1;
    FT_ASSERT_EQ(3, math_roll_convert_previous(input, &index, &error));
    FT_ASSERT_EQ(0, index);
    FT_ASSERT_EQ(0, error);
    return (1);
}

// MRHF-04
FT_TEST(test_math_roll_reader_previous_minimum)
{
    char input[] = "-2147483648d1";
    int32_t error = 0;
    int32_t index = 10;
    FT_ASSERT_EQ(INT32_MIN, math_roll_convert_previous(input, &index, &error));
    FT_ASSERT_EQ(0, index);
    FT_ASSERT_EQ(0, error);
    return (1);
}

// MRHF-05
FT_TEST(test_math_roll_reader_next_negative)
{
    char input[] = "d-3+1";
    int32_t error = 0;
    FT_ASSERT_EQ(-3, math_roll_convert_next(input, 1, &error));
    FT_ASSERT_EQ(0, error);
    return (1);
}

// MRHF-06
FT_TEST(test_math_roll_reader_next_plus)
{
    char input[] = "d+3";
    int32_t error = 0;
    FT_ASSERT_EQ(3, math_roll_convert_next(input, 1, &error));
    FT_ASSERT_EQ(0, error);
    return (1);
}

// MRHF-07
FT_TEST(test_math_roll_append_minimum)
{
    char buffer[16] = {};
    int32_t index = 0;
    FT_ASSERT_EQ(0, math_roll_itoa(INT32_MIN, &index, buffer));
    FT_ASSERT_EQ(11, index);
    FT_ASSERT_EQ(0, std::strcmp("-2147483648", buffer));
    return (1);
}

// MRHF-08
FT_TEST(test_math_roll_free_null)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_free_parse(ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRHF-09
FT_TEST(test_math_roll_free_empty)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char **list = static_cast<char **>(cma_malloc(sizeof(char *)));
    FT_ASSERT(list != ft_nullptr);
    list[0] = ft_nullptr;
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    math_free_parse(list);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRHF-10a
FT_TEST(test_math_roll_unary_after_leading)
{
    FT_ASSERT_EQ(1, math_is_unary_sign("-3+4", 0));
    return (1);
}

// MRHF-10b
FT_TEST(test_math_roll_unary_after_digit)
{
    FT_ASSERT_EQ(0, math_is_unary_sign("-3+4", 2));
    return (1);
}

// MRHF-10c
FT_TEST(test_math_roll_unary_after_operator)
{
    FT_ASSERT_EQ(1, math_is_unary_sign("1+-2", 2));
    return (1);
}

// MRHF-11
FT_TEST(test_math_roll_unary_after_opening)
{
    FT_ASSERT_EQ(1, math_is_unary_sign("(-3)", 1));
    return (1);
}

// MRHF-12
FT_TEST(test_math_roll_unary_after_closing)
{
    FT_ASSERT_EQ(0, math_is_unary_sign("(3)-4", 3));
    return (1);
}
