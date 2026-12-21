#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <thread>

FT_TEST(test_csv_column_count_past_end)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.column_count(1) == 0);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_row_past_end)
{
    ft_csv_document document;
    ft_size_t count = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_row(1, &count) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_csv_field_row_past_end)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_field(1, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_field_column_past_end)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_field(0, 1) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_null_field_name)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_field_by_name(0, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    return (1);
}

FT_TEST(test_csv_name_without_header)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_FALSE));
    FT_ASSERT(document.get_field_by_name(0, "x") == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, document.get_error());
    return (1);
}

FT_TEST(test_csv_unknown_name)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_field_by_name(0, "missing") == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, document.get_error());
    return (1);
}

FT_TEST(test_csv_named_row_past_end)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_field_by_name(1, "x") == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_header_disabled)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_FALSE));
    FT_ASSERT(document.get_header(0) == ft_nullptr);
    return (1);
}

FT_TEST(test_csv_header_past_end)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x", ',', FT_TRUE));
    FT_ASSERT(document.get_header(1) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_row_count_clears_error)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x;y\n1;2", ';', FT_TRUE));
    FT_ASSERT(document.get_field(2, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    FT_ASSERT_EQ(2U, document.row_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}

FT_TEST(test_csv_has_header_clears_error)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x;y\n1;2", ';', FT_TRUE));
    FT_ASSERT(document.get_field(2, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, document.has_header());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}

FT_TEST(test_csv_delimiter_clears_error)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x;y\n1;2", ';', FT_TRUE));
    FT_ASSERT(document.get_field(2, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    FT_ASSERT_EQ(';', document.delimiter());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}

FT_TEST(test_csv_null_file_reports_error)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.write_to_file(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    const ft_string *field = document.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("x", field->c_str());
    return (1);
}

FT_TEST(test_csv_thread_local_diagnostics)
{
    ft_csv_document document;
    int32_t worker_error = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("x"));
    FT_ASSERT(document.get_field(1, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    std::thread worker([&worker_error]()
    {
        ft_csv_document other;

        worker_error = other.initialize("value");
        if (worker_error == FT_ERR_SUCCESS)
        {
            (void)other.get_field_by_name(0, ft_nullptr);
            worker_error = other.get_error();
        }
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, worker_error);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}
