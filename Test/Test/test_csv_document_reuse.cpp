#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"

static int32_t check_empty_csv(const ft_csv_document &document)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, document._initialised_state);
    FT_ASSERT_EQ(0U, document.row_count());
    FT_ASSERT_EQ(',', document.delimiter());
    FT_ASSERT_EQ(FT_FALSE, document.has_header());
    return (1);
}

static int32_t check_replacement_csv(const ft_csv_document &document)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, document._initialised_state);
    FT_ASSERT_EQ(2U, document.row_count());
    FT_ASSERT_EQ(';', document.delimiter());
    FT_ASSERT_EQ(FT_TRUE, document.has_header());
    const ft_string *field = document.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    return (1);
}

FT_TEST(test_csv_initialize_default_metadata)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_reset_destroyed_metadata)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_destroy_fresh)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    return (1);
}

FT_TEST(test_csv_destroy_twice)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    return (1);
}

FT_TEST(test_csv_destroy_resets_metadata)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(',', document._delimiter);
    FT_ASSERT_EQ(FT_FALSE, document._has_header);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.row_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_rvalue_fresh_source_aborts)
{
    ft_csv_document document;

    ft_csv_document source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.initialize(static_cast<ft_csv_document &&>(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_move_fresh_source_aborts)
{
    ft_csv_document document;

    ft_csv_document source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_csv_destructor_preserves_diagnostic)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    {
        ft_csv_document temporary;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, temporary.initialize("some,fields"));
        FT_ASSERT(document.get_field(1, 0) == ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, document.get_error());
    return (1);
}

FT_TEST(test_csv_destructor_fresh)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;
    ft_size_t before = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        ft_csv_document document;
        before = controller.allocation_slots;
    }
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(before == 0U);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    return (1);
}

FT_TEST(test_csv_fresh_malformed)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        document.initialize("\"open"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_fresh_invalid_delimiter)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.initialize("x", '\n'));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_csv_document::_last_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_fresh_null_path)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.initialize_from_file(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_csv_document::_last_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_fresh_source_error)
{
    ft_csv_document document;

    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data(ft_nullptr, 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.initialize(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_csv_document::_last_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_fresh_missing_file)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED,
        document.initialize_from_file("tmp/no_csv_fixture_74ac/missing.csv"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, ft_csv_document::_last_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_fresh_null_text)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.initialize(static_cast<const char *>(ft_nullptr)));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_destructor_destroyed)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;
    ft_size_t before = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        ft_csv_document document;
        status = document.initialize("a,b\n1,2");
        if (status == FT_ERR_SUCCESS)
            status = document.destroy();
        before = controller.allocation_slots;
    }
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(before == 0U);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

FT_TEST(test_csv_replace_destroyed_content)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT(check_replacement_csv(document));
    return (1);
}

FT_TEST(test_csv_replace_destroyed_memory_source)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("a;b\n1;new", 9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(source, ';', FT_TRUE));
    FT_ASSERT(check_replacement_csv(document));
    return (1);
}

FT_TEST(test_csv_destructor_live)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;
    ft_size_t before = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        ft_csv_document document;
        status = document.initialize("a,b\n1,2");
        before = controller.allocation_slots;
    }
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(before > 0U);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

FT_TEST(test_csv_replace_live_content)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT(check_replacement_csv(document));
    return (1);
}

FT_TEST(test_csv_replace_live_memory_source)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("old"));
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("a;b\n1;new", 9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(source, ';', FT_TRUE));
    FT_ASSERT(check_replacement_csv(document));
    return (1);
}

FT_TEST(test_csv_live_malformed)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        document.initialize("\"open"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_live_invalid_delimiter)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.initialize("x", '\n'));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT(check_replacement_csv(document));
    return (1);
}

FT_TEST(test_csv_live_null_path)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        document.initialize_from_file(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_live_source_error)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data(ft_nullptr, 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        document.initialize(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_live_missing_file)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED,
        document.initialize_from_file("tmp/no_csv_fixture_74ac/missing.csv"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, document.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT(check_empty_csv(document));
    return (1);
}

FT_TEST(test_csv_destroyed_message)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), document.get_error_str());
    return (1);
}

FT_TEST(test_csv_destroyed_diagnostic)
{
    ft_csv_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}
