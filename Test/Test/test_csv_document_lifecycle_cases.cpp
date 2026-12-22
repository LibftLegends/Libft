#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/CSV/csv.hpp"

FT_TEST(test_csv_document_csvg_001_row_count)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.row_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_002_row_count)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.row_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_003_column_count)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.column_count(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_004_column_count)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.column_count(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_005_has_header)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_header();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_006_has_header)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_header();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_007_delimiter)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.delimiter();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_008_delimiter)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.delimiter();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_009_get_row)
{
    ft_csv_document owner;
    ft_size_t count = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_row(0, &count);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_010_get_row)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_size_t count = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_row(0, &count);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_011_get_field)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_field(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_012_get_field)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_field(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_013_get_field_by_name)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_field_by_name(0, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_014_get_field_by_name)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_field_by_name(0, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_015_get_header)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_header(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_016_get_header)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_header(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_017_get_int64)
{
    ft_csv_document owner;
    int64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_int64(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_018_get_int64)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    int64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_int64(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_019_get_int64)
{
    ft_csv_document owner;
    int64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_int64(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_020_get_int64)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    int64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_int64(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_021_get_double)
{
    ft_csv_document owner;
    double result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_double(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_022_get_double)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    double result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_double(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_023_get_double)
{
    ft_csv_document owner;
    double result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_double(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_024_get_double)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    double result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_double(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_025_get_uint64)
{
    ft_csv_document owner;
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_uint64(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_026_get_uint64)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_uint64(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_027_get_uint64)
{
    ft_csv_document owner;
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_uint64(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_028_get_uint64)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_uint64(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_029_get_bool)
{
    ft_csv_document owner;
    ft_bool result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_bool(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_030_get_bool)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_bool(0, static_cast<ft_size_t>(0), &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_031_get_bool)
{
    ft_csv_document owner;
    ft_bool result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_bool(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_032_get_bool)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_bool(0, "key", &result);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_033_write_to_string)
{
    ft_csv_document owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string(output);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_034_write_to_string)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string(output);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_035_write_to_backend)
{
    ft_csv_document owner;
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_backend(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_036_write_to_backend)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_backend(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_037_write_to_file)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.csv");
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_038_write_to_file)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.csv");
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_039_get_error)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvg_041_get_error_str)
{
    ft_csv_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvl_03_duplicate_initialize)
{
    ft_csv_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_document_csvl_34_copy_source)
{
    ft_csv_document owner;
    ft_csv_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}
