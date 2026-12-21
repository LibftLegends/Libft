#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_csv_indexed_int64_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n42", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_int64(1, static_cast<ft_size_t>(0), ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("42", field->c_str());
    return (1);
}

FT_TEST(test_csv_indexed_int64_invalid)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n12x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_indexed_int64_overflow)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n9223372036854775808", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_indexed_int64_underflow)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n-9223372036854775809", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_indexed_int64_maximum)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n9223372036854775807", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        document.get_int64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_LLONG_MAX, value);
    return (1);
}

FT_TEST(test_csv_indexed_int64_minimum)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n-9223372036854775808", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        document.get_int64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_LLONG_MIN, value);
    return (1);
}

FT_TEST(test_csv_named_int64_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n42", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_int64(1, "n", ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("42", field->c_str());
    return (1);
}

FT_TEST(test_csv_named_int64_invalid)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n12x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_named_int64_overflow)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n9223372036854775808", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_named_int64_underflow)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n-9223372036854775809", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_int64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_named_int64_maximum)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n9223372036854775807", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        document.get_int64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_LLONG_MAX, value);
    return (1);
}

FT_TEST(test_csv_named_int64_minimum)
{
    ft_csv_document document;
    int64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n-9223372036854775808", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        document.get_int64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_LLONG_MIN, value);
    return (1);
}

FT_TEST(test_csv_indexed_uint64_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n42", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_uint64(1, static_cast<ft_size_t>(0), ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("42", field->c_str());
    return (1);
}

FT_TEST(test_csv_indexed_uint64_invalid)
{
    ft_csv_document document;
    uint64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n12x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_uint64(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_named_uint64_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n42", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_uint64(1, "n", ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("42", field->c_str());
    return (1);
}

FT_TEST(test_csv_named_uint64_invalid)
{
    ft_csv_document document;
    uint64_t value = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n12x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_uint64(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77, value);
    return (1);
}

FT_TEST(test_csv_indexed_double_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1.25", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_double(1, static_cast<ft_size_t>(0), ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("1.25", field->c_str());
    return (1);
}

FT_TEST(test_csv_indexed_double_invalid)
{
    ft_csv_document document;
    double value = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1.5x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_double(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77.0, value);
    return (1);
}

FT_TEST(test_csv_indexed_double_overflow)
{
    ft_csv_document document;
    double value = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1e999", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_double(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77.0, value);
    return (1);
}

FT_TEST(test_csv_named_double_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1.25", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_double(1, "n", ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("1.25", field->c_str());
    return (1);
}

FT_TEST(test_csv_named_double_invalid)
{
    ft_csv_document document;
    double value = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1.5x", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_double(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77.0, value);
    return (1);
}

FT_TEST(test_csv_named_double_overflow)
{
    ft_csv_document document;
    double value = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\n1e999", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_double(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(77.0, value);
    return (1);
}

FT_TEST(test_csv_indexed_bool_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\ntrue", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_bool(1, static_cast<ft_size_t>(0), ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("true", field->c_str());
    return (1);
}

FT_TEST(test_csv_indexed_bool_invalid)
{
    ft_csv_document document;
    ft_bool value = 7;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\nmaybe", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_bool(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(7, value);
    return (1);
}

FT_TEST(test_csv_indexed_bool_true)
{
    ft_csv_document document;
    ft_bool value = 7;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\ntrue", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        document.get_bool(1, static_cast<ft_size_t>(0), &value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, value);
    return (1);
}

FT_TEST(test_csv_named_bool_null_output)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\ntrue", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.get_bool(1, "n", ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(1, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("true", field->c_str());
    return (1);
}

FT_TEST(test_csv_named_bool_invalid)
{
    ft_csv_document document;
    ft_bool value = 7;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("n\nmaybe", ',', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.get_bool(1, "n", &value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(7, value);
    return (1);
}
