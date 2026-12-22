#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_istringstream.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static int istringstream_expect_sigabrt(void (*operation)(void))
{
    return (test_expect_sigabrt_signal(operation));
}

static ft_bool g_istringstream_get_error_returned = FT_FALSE;
static int32_t g_istringstream_get_error_result = FT_ERR_SUCCESS;
static ft_bool g_istringstream_get_error_str_returned = FT_FALSE;
static const char *g_istringstream_get_error_str_result = ft_nullptr;
static ft_istringstream g_istringstream_inactive_stream;
static ft_istringstream g_istringstream_uninitialised_self_stream;
static int32_t g_istringstream_inactive_extraction_value = 0;
static ft_string g_istringstream_inactive_source_value;

static void istringstream_get_error_uninitialised_operation(void)
{
    ft_istringstream stream_value;

    g_istringstream_get_error_result = stream_value.get_error();
    g_istringstream_get_error_returned = FT_TRUE;
    return ;
}

static void istringstream_get_error_str_uninitialised_operation(void)
{
    ft_istringstream stream_value;

    g_istringstream_get_error_str_result = stream_value.get_error_str();
    g_istringstream_get_error_str_returned = FT_TRUE;
    return ;
}

static void istringstream_move_uninitialised_self_operation(void)
{
    g_istringstream_uninitialised_self_stream.move(
        g_istringstream_uninitialised_self_stream);
    return ;
}

static void istringstream_get_string_inactive_operation(void)
{
    g_istringstream_inactive_stream.get_string();
    return ;
}

static void istringstream_extract_inactive_operation(void)
{
    g_istringstream_inactive_stream >> g_istringstream_inactive_extraction_value;
    return ;
}

static void istringstream_get_string_destroyed_operation(void)
{
    g_istringstream_inactive_stream.get_string();
    return ;
}

static void istringstream_extract_destroyed_operation(void)
{
    g_istringstream_inactive_stream >> g_istringstream_inactive_extraction_value;
    return ;
}

FT_TEST(test_cpp_class_istringstream_initialize_destroy_cycle)
{
    ft_istringstream stream_value;
    ft_string source_value;
    int32_t parsed_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("123"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    parsed_value = 0;
    stream_value >> parsed_value;
    FT_ASSERT_EQ(123, parsed_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    parsed_value = 0;
    stream_value >> parsed_value;
    FT_ASSERT_EQ(123, parsed_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_destroy_default_preserves_default_state)
{
    ft_istringstream stream_value;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream_value._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, stream_value._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED,
        stream_value._buffer._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, stream_value._buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream_value._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, stream_value._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED,
        stream_value._buffer._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, stream_value._buffer._mutex);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_move_uninitialised_self_aborts)
{
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_move_uninitialised_self_operation));
    return (1);
}

FT_TEST(test_cpp_class_istringstream_get_string_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_get_string_inactive_operation));
    return (1);
}

FT_TEST(test_cpp_class_istringstream_extract_uninitialised_aborts_without_changing_output)
{
    g_istringstream_inactive_extraction_value = 73;
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_extract_inactive_operation));
    FT_ASSERT_EQ(73, g_istringstream_inactive_extraction_value);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_get_string_destroyed_aborts)
{
    (void)g_istringstream_inactive_source_value.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_istringstream_inactive_source_value.initialize("inactive"));
    (void)g_istringstream_inactive_stream.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_istringstream_inactive_stream.initialize(
        g_istringstream_inactive_source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_istringstream_inactive_stream.destroy());
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_get_string_destroyed_operation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_istringstream_inactive_source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_extract_destroyed_aborts_without_changing_output)
{
    g_istringstream_inactive_extraction_value = 73;
    (void)g_istringstream_inactive_source_value.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_istringstream_inactive_source_value.initialize("inactive"));
    (void)g_istringstream_inactive_stream.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_istringstream_inactive_stream.initialize(
        g_istringstream_inactive_source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_istringstream_inactive_stream.destroy());
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_extract_destroyed_operation));
    FT_ASSERT_EQ(73, g_istringstream_inactive_extraction_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_istringstream_inactive_source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_destroy_is_no_op_after_destroy)
{
    ft_istringstream stream_value;
    ft_string source_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_get_error_uninitialised_aborts)
{
    g_istringstream_get_error_returned = FT_FALSE;
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_get_error_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_istringstream_get_error_returned);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_get_error_str_uninitialised_aborts)
{
    g_istringstream_get_error_str_returned = FT_FALSE;
    FT_ASSERT_EQ(1, istringstream_expect_sigabrt(
        istringstream_get_error_str_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_istringstream_get_error_str_returned);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_error_queries_work_after_destroy)
{
    ft_istringstream stream_value;
    ft_string source_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("17"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.get_error());
    FT_ASSERT_EQ(0, ft_strcmp(stream_value.get_error_str(),
        ft_strerror(FT_ERR_SUCCESS)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_move_transfers_buffer)
{
    ft_istringstream source_stream;
    ft_istringstream destination_stream;
    ft_string source_value;
    int32_t parsed_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("42"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.move(source_stream));
    parsed_value = 0;
    destination_stream >> parsed_value;
    FT_ASSERT_EQ(42, parsed_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_move_constructor_transfers_buffer)
{
    ft_istringstream source_stream;
    ft_string source_value;
    int32_t parsed_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("84"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize(source_value));
    {
        ft_istringstream moved_stream;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.initialize(source_value));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.move(source_stream));
        parsed_value = 0;
        moved_stream >> parsed_value;
        FT_ASSERT_EQ(84, parsed_value);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source_stream._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.destroy());
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_move_self_is_noop_and_preserves_content)
{
    ft_istringstream stream_value;
    ft_string source_value;
    ft_string *content_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("self"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.move(stream_value));
    content_value = stream_value.get_string();
    FT_ASSERT(content_value != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content_value->get_error());
    FT_ASSERT_EQ(0, ft_strcmp(content_value->c_str(), "self"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content_value->destroy());
    delete content_value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_destroy_clears_buffer_lifecycle_state)
{
    ft_istringstream stream_value;
    ft_string source_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("gone"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream_value._buffer._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, stream_value._buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_reinitialize_after_destroy_restores_content)
{
    ft_istringstream stream_value;
    ft_string source_value;
    int32_t parsed_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("901"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize(source_value));
    parsed_value = 0;
    stream_value >> parsed_value;
    FT_ASSERT_EQ(901, parsed_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_move_into_destroyed_destination_transfers_content)
{
    ft_istringstream source_stream;
    ft_istringstream destination_stream;
    ft_string source_value;
    int32_t parsed_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("305"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.move(source_stream));
    parsed_value = 0;
    destination_stream >> parsed_value;
    FT_ASSERT_EQ(305, parsed_value);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source_stream._buffer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_get_string_after_move_constructor_matches_source)
{
    ft_istringstream source_stream;
    ft_istringstream moved_stream;
    ft_string source_value;
    ft_string *content_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.initialize("alpha beta"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize(source_value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.move(source_stream));
    content_value = moved_stream.get_string();
    FT_ASSERT(content_value != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content_value->get_error());
    FT_ASSERT_EQ(0, ft_strcmp(content_value->c_str(), "alpha beta"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content_value->destroy());
    delete content_value;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source_stream._buffer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_value.destroy());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_extraction_preserves_remaining_text_and_cursor)
{
    ft_istringstream input;
    ft_string source;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("prefix -42tail"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(source));
    char prefix[6];
    input.read(prefix, sizeof(prefix));
    FT_ASSERT_EQ(sizeof(prefix), input.gcount());
    FT_ASSERT_EQ(0, ft_memcmp("prefix", prefix, sizeof(prefix)));
    int32_t number = 0;
    input >> number;
    FT_ASSERT_EQ(-42, number);
    input >> output;
    FT_ASSERT(output == " -42tail");
    char next = '\0';
    input.read(&next, 1);
    FT_ASSERT_EQ(' ', next);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_failed_extraction_leaves_outputs_unchanged)
{
    ft_istringstream input;
    ft_string source;
    ft_string output;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("12345678"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(source));
    int32_t number = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    // Let the returned ft_string object allocate before failing its backing storage.
    const int32_t fail_copy = test_cma_failure_controller_fail_after(controller,
        TEST_CMA_FAILURE_ALLOCATE, 1U);
    ft_string *owned = input.get_string();
    const int32_t copy_error = input.get_error();
    const ft_bool copy_failed = (owned == ft_nullptr);
    delete owned;
    const ft_size_t copy_attempts = controller.allocation_attempts;
    const int32_t fail_number = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    input >> number;
    const int32_t number_error = input.get_error();
    const ft_size_t number_attempts = controller.allocation_attempts - copy_attempts;
    const int32_t fail_string = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    input >> output;
    const int32_t string_error = input.get_error();
    const ft_size_t string_attempts = controller.allocation_attempts
        - number_attempts - copy_attempts;
    const ft_size_t live_allocations = controller.allocation_slots;
    const ft_bool output_unchanged = (output == "original");
    if (live_allocations != 0U)
        (void)output.destroy();
    const int32_t controller_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_copy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_number);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_string);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, number_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, string_error);
    FT_ASSERT_EQ(2U, copy_attempts);
    FT_ASSERT_EQ(1U, number_attempts);
    FT_ASSERT_EQ(1U, string_attempts);
    FT_ASSERT_EQ(0U, live_allocations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_status);
    FT_ASSERT_EQ(FT_TRUE, copy_failed);
    FT_ASSERT_EQ(-1, number);
    FT_ASSERT_EQ(FT_TRUE, output_unchanged);
    input >> number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    FT_ASSERT_EQ(12345678, number);
    FT_ASSERT_EQ(0U, input.gcount());
    return (1);
}

FT_TEST(test_cpp_class_istringstream_initialize_allocation_failure_can_be_retried)
{
    const char *text = "source text that requires owned storage";
    ft_string source;
    ft_istringstream input;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t inject_status = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    const int32_t initialize_error = input.initialize(source);
    const int32_t observed_error = input.get_error();
    const uint8_t stream_state = input._initialised_state;
    const uint8_t buffer_state = input._buffer._initialised_state;
    const ft_size_t failed_attempts = controller.allocation_attempts;
    const ft_size_t failed_allocation_slots = controller.allocation_slots;
    const int32_t retry_status = input.initialize(source);
    char contents[64] = {};
    ssize_t read_size = -1;
    if (retry_status == FT_ERR_SUCCESS)
        read_size = input.read(contents, sizeof(contents) - 1U);
    const int32_t destroy_status = input.destroy();
    const ft_size_t remaining_slots = controller.allocation_slots;
    const int32_t controller_status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inject_status);
    FT_ASSERT_EQ(1U, failed_attempts);
    FT_ASSERT_EQ(0U, failed_allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, initialize_error);
    FT_ASSERT_EQ(initialize_error, observed_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, buffer_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(ft_strlen_size_t(text), static_cast<ft_size_t>(read_size));
    FT_ASSERT_EQ(0, ft_strcmp(text, contents));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_status);
    FT_ASSERT_EQ(0U, remaining_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_status);
    return (1);
}

FT_TEST(test_cpp_class_istringstream_failed_buffer_lock_keeps_source_for_retry)
{
    ft_string value;
    ft_istringstream source;
    ft_istringstream destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    char first = '\0';
    FT_ASSERT_EQ(1, source.read(&first, 1));
    FT_ASSERT_EQ('a', first);
    FT_ASSERT_EQ(ft_nullptr, source._mutex);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._buffer._initialised_state);
    FT_ASSERT_EQ(1U, source.gcount());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    char rest[3] = {};
    FT_ASSERT_EQ(2, destination.read(rest, sizeof(rest)));
    FT_ASSERT_EQ(0, ft_strcmp("bc", rest));
    return (1);
}

FT_TEST(test_cpp_class_istringstream_copy_remaining_uses_stream_mutex)
{
    ft_string value;
    ft_istringstream input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("1234"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    int32_t number = -1;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    input >> number;
    const int32_t error = input.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(-1, number);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    input >> number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    FT_ASSERT_EQ(1234, number);
    FT_ASSERT_EQ(0U, input.gcount());
    return (1);
}
