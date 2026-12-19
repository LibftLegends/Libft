#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"

// Capture the slot count before controller teardown can release leaked storage.
template <typename Operation>
static int32_t check_csv_denial(ft_size_t call, ft_size_t request,
    Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    const int32_t status = operation();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(call, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, live);
    if (request != 0)
    {
        FT_ASSERT_EQ(request, failure.size);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    }
    return (1);
}

static int32_t check_csv_parse_denial(const char *input, ft_size_t call,
    ft_size_t request, ft_size_t rows, ft_size_t columns, const char *expected)
{
    ft_csv_document document;

    FT_ASSERT(check_csv_denial(call, request, [&]()
    {
        return (document.initialize(input));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, document.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(input));
    FT_ASSERT_EQ(rows, document.row_count());
    FT_ASSERT_EQ(columns, document.column_count(0));
    const ft_string *field = document.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ(expected, field->c_str());
    return (1);
}

FT_TEST(test_csv_parse_denied_plain_growth)
{
    return (check_csv_parse_denial("x", 1,
        0, 1, 1, "x"));
}

FT_TEST(test_csv_parse_denied_stored_copy)
{
    return (check_csv_parse_denial("x", 2,
        0, 1, 1, "x"));
}

FT_TEST(test_csv_parse_denied_quoted_growth)
{
    return (check_csv_parse_denial("\"abc\"", 1,
        0, 1, 1, "abc"));
}

FT_TEST(test_csv_parse_denied_escaped_quote)
{
    return (check_csv_parse_denial("\"a\"\"b\"", 1,
        0, 1, 1, "a\"b"));
}

FT_TEST(test_csv_parse_denied_field_growth)
{
    return (check_csv_parse_denial(",,,,,,,,", 1,
        16 * sizeof(ft_string), 1, 9, ""));
}

FT_TEST(test_csv_parse_denied_offset_growth)
{
    return (check_csv_parse_denial("\n\n\n\n\n\n\n\n\n", 2,
        16 * sizeof(ft_size_t), 9, 1, ""));
}

FT_TEST(test_csv_parse_denied_length_growth)
{
    return (check_csv_parse_denial("\n\n\n\n\n\n\n\n\n", 3,
        16 * sizeof(ft_size_t), 9, 1, ""));
}

FT_TEST(test_csv_copy_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (destination.initialize(source));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("abc", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_replacement_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (destination.initialize(source));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("abc", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_offset_copy_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("\n\n\n\n\n\n\n\n\n"));
    FT_ASSERT(check_csv_denial(2, 16 * sizeof(ft_size_t), [&]()
    {
        return (destination.initialize(source));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(9U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(9U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_length_copy_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("\n\n\n\n\n\n\n\n\n"));
    FT_ASSERT(check_csv_denial(3, 16 * sizeof(ft_size_t), [&]()
    {
        return (destination.initialize(source));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(9U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(9U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_move_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (destination.move(source));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("abc", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_rvalue_allocation_failure)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("abc"));
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (destination.initialize(static_cast<ft_csv_document &&>(source)));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source.row_count());
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("abc", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(1U, destination.row_count());
    return (1);
}

FT_TEST(test_csv_split_denied_initial_growth)
{
    ft_vector<ft_string> fields;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fields.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("old", fields));
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (csv_split_line("a", fields));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, fields.is_initialised());
    FT_ASSERT_EQ(0U, fields.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("a", fields));
    FT_ASSERT_EQ(1U, fields.size());
    return (1);
}

FT_TEST(test_csv_split_denied_field_growth)
{
    ft_vector<ft_string> fields;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fields.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line("old", fields));
    FT_ASSERT(check_csv_denial(1, 16 * sizeof(ft_string), [&]()
    {
        return (csv_split_line(",,,,,,,,", fields));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, fields.is_initialised());
    FT_ASSERT_EQ(0U, fields.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, csv_split_line(",,,,,,,,", fields));
    FT_ASSERT_EQ(9U, fields.size());
    return (1);
}

FT_TEST(test_csv_escape_denied_plain)
{
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1);
    char *result = csv_escape_field("plain");
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(6U, failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    result = csv_escape_field("plain");
    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "plain");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_csv_escape_denied_quote)
{
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1);
    char *result = csv_escape_field("\"");
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(5U, failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    result = csv_escape_field("\"");
    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "\"\"\"\"");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_csv_serialize_denied_first_growth)
{
    ft_csv_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("plain"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT(check_csv_denial(1, 0, [&]()
    {
        return (document.write_to_string(output));
    }));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, document.get_error());
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_STR_EQ("plain", output.c_str());
    return (1);
}

FT_TEST(test_csv_backend_denied_storage_growth)
{
    const char input[] = "long enough to force the storage buffer to grow";
    ft_csv_document document;
    ft_memory_document_sink sink;
    ft_string storage;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t setup = storage.initialize("old");
    sink.set_storage(&storage);
    const char *original = storage.c_str();
    const int32_t status = document.write_to_backend(sink);
    const int32_t diagnostic = document.get_error();
    const ft_bool preserved = original == storage.c_str() && storage == "old";
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const int32_t retry = document.write_to_backend(sink);
    const ft_bool written = storage == input;
    const int32_t destroy_status = storage.destroy();
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(1U, reallocations);
    FT_ASSERT_EQ(1U, live);
    FT_ASSERT(preserved);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT(written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_status);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}
