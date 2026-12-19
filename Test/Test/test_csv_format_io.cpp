#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "test_cma_failure_injection.hpp"

FT_TEST(test_csv_quoted_empty_column)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("left,\"\",right"));
    FT_ASSERT_EQ(3U, document.column_count(0));
    const ft_string *field = document.get_field(0, 1);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_EQ(0U, field->size());
    return (1);
}

FT_TEST(test_csv_serialize_empty_field)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,,b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("stale"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("a,\"\",b", output.c_str());
    return (1);
}

FT_TEST(test_csv_serialize_leading_space)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("\" abc\""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("stale"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("\" abc\"", output.c_str());
    ft_csv_document reparsed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reparsed.initialize(output.c_str()));
    const ft_string *field = reparsed.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ(" abc", field->c_str());
    return (1);
}

FT_TEST(test_csv_serialize_trailing_space)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("\"abc \""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("stale"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("\"abc \"", output.c_str());
    ft_csv_document reparsed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reparsed.initialize(output.c_str()));
    const ft_string *field = reparsed.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("abc ", field->c_str());
    return (1);
}

FT_TEST(test_csv_serialize_stale_output)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("stale"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("a,b", output.c_str());
    return (1);
}

FT_TEST(test_csv_serialize_fresh_output)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("a,b", output.c_str());
    return (1);
}

FT_TEST(test_csv_serialize_destroyed_output)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("stale"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_STR_EQ("a,b", output.c_str());
    return (1);
}

FT_TEST(test_csv_duplicate_header_first_match)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("key,key\nfirst,second", ',', FT_TRUE));
    const ft_string *first = document.get_field_by_name(1, "key");
    const ft_string *second = document.get_field(1, 1);
    FT_ASSERT(first != ft_nullptr && second != ft_nullptr);
    FT_ASSERT_STR_EQ("first", first->c_str());
    FT_ASSERT_STR_EQ("second", second->c_str());
    return (1);
}

FT_TEST(test_csv_split_empty_clears_fields)
{
    ft_vector<ft_string> fields;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fields.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("old", fields));
    FT_ASSERT_EQ(1U, fields.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("", fields));
    FT_ASSERT_EQ(0U, fields.size());
    return (1);
}

FT_TEST(test_csv_split_null_preserves_fields)
{
    ft_vector<ft_string> fields;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fields.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("old", fields));
    FT_ASSERT_EQ(1U, fields.size());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, csv_split_line(ft_nullptr, fields));
    FT_ASSERT_EQ(1U, fields.size());
    FT_ASSERT_STR_EQ("old", fields[0].c_str());
    return (1);
}

FT_TEST(test_csv_escape_null_input)
{
    FT_ASSERT(csv_escape_field(ft_nullptr) == ft_nullptr);
    return (1);
}

FT_TEST(test_csv_initialize_file_into_destroyed)
{
    ft_csv_document document;
    char path[512];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "csv_replace_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    const int32_t write_status = file_write_all(path, "a;b\n1;new", 9);
    const int32_t status = document.initialize_from_file(path, ';', FT_TRUE);
    const int32_t cleanup = file_delete(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, document.row_count());
    const ft_string *field = document.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    return (1);
}

FT_TEST(test_csv_initialize_file_into_live)
{
    ft_csv_document document;
    char path[512];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "csv_replace_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    const int32_t write_status = file_write_all(path, "a;b\n1;new", 9);
    const int32_t status = document.initialize_from_file(path, ';', FT_TRUE);
    const int32_t cleanup = file_delete(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, document.row_count());
    const ft_string *field = document.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    return (1);
}

FT_TEST(test_csv_write_file_exact_bytes)
{
    ft_csv_document document;
    ft_string contents;
    char path[512];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,b\n1,2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "csv_output_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    const int32_t status = document.write_to_file(path);
    const int32_t diagnostic = document.get_error();
    const int32_t read_status = file_read_all(path, contents);
    const int32_t cleanup = file_delete(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(7U, contents.size());
    FT_ASSERT_STR_EQ("a,b\n1,2", contents.c_str());
    return (1);
}

FT_TEST(test_csv_write_file_allocation_preserves_bytes)
{
    ft_csv_document document;
    ft_string contents;
    char path[512];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a,b\n1,2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "csv_output_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old", 3));
    cma_set_alloc_limit(1);
    const int32_t status = document.write_to_file(path);
    cma_set_alloc_limit(0);
    const int32_t diagnostic = document.get_error();
    const int32_t read_status = file_read_all(path, contents);
    const int32_t cleanup = file_delete(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(3U, contents.size());
    FT_ASSERT_STR_EQ("old", contents.c_str());
    return (1);
}

FT_TEST(test_csv_write_file_open_failure)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED,
        document.write_to_file("tmp/no_csv_fixture_74ac/output.csv"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, document.get_error());
    FT_ASSERT_EQ(1U, document.row_count());
    return (1);
}

FT_TEST(test_csv_unbound_memory_sink)
{
    ft_csv_document document;
    ft_memory_document_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, document.write_to_backend(sink));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, document.get_error());
    FT_ASSERT_EQ(1U, document.row_count());
    return (1);
}

FT_TEST(test_csv_backend_serialization_denied)
{
    ft_csv_document document;
    ft_memory_document_sink sink;
    ft_string storage;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, storage.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&storage);
    cma_set_alloc_limit(1);
    const int32_t status = document.write_to_backend(sink);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_STR_EQ("sentinel", storage.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_backend(sink));
    FT_ASSERT_STR_EQ("a", storage.c_str());
    return (1);
}
