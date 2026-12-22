#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_data_buffer.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include <cstring>

static DataBuffer g_data_buffer_uninitialised_object;
static DataBuffer g_data_buffer_lifecycle_object;
static DataBuffer g_data_buffer_copy_destination;
static DataBuffer g_data_buffer_move_destination;

static void data_buffer_initialize_twice_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.initialize();
    return ;
}

static void data_buffer_clear_destroyed_aborts_operation(void)
{
    g_data_buffer_lifecycle_object.clear();
    return ;
}

static void data_buffer_size_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.size();
    return ;
}

static void data_buffer_data_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.data();
    return ;
}

static void data_buffer_tell_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.tell();
    return ;
}

static void data_buffer_seek_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.seek(0U);
    return ;
}

static void data_buffer_bool_destroyed_aborts_operation(void)
{
    (void)static_cast<ft_bool>(g_data_buffer_lifecycle_object);
    return ;
}

static void data_buffer_good_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.good();
    return ;
}

static void data_buffer_bad_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.bad();
    return ;
}

static void data_buffer_write_destroyed_aborts_operation(void)
{
    (void)(g_data_buffer_lifecycle_object << 1);
    return ;
}

static void data_buffer_read_destroyed_aborts_operation(void)
{
    int value;

    value = 0;
    (void)(g_data_buffer_lifecycle_object >> value);
    return ;
}

static void data_buffer_enable_thread_safety_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.enable_thread_safety();
    return ;
}

static void data_buffer_disable_thread_safety_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.disable_thread_safety();
    return ;
}

static void data_buffer_is_thread_safe_destroyed_aborts_operation(void)
{
    (void)g_data_buffer_lifecycle_object.is_thread_safe();
    return ;
}

static void data_buffer_get_operation_error_uninitialised_aborts_operation(void)
{
    (void)g_data_buffer_uninitialised_object.get_operation_error();
    return ;
}

static void data_buffer_get_operation_error_str_uninitialised_aborts_operation(void)
{
    (void)g_data_buffer_uninitialised_object.get_operation_error_str();
    return ;
}

static void data_buffer_copy_from_uninitialised_source_aborts_operation(void)
{
    (void)g_data_buffer_copy_destination.initialize(
        g_data_buffer_uninitialised_object);
    return ;
}

static void data_buffer_move_from_uninitialised_source_aborts_operation(void)
{
    (void)g_data_buffer_move_destination.move(
        g_data_buffer_uninitialised_object);
    return ;
}

static int data_buffer_expect_destroyed_abort(void (*operation)(void))
{
    int32_t initialize_error;
    int32_t destroy_error;
    int abort_result;

    (void)g_data_buffer_lifecycle_object.destroy();
    initialize_error = g_data_buffer_lifecycle_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_data_buffer_lifecycle_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = test_expect_sigabrt_signal(operation);
    }
    if (abort_result == 0)
        (void)g_data_buffer_lifecycle_object.destroy();
    if (initialize_error != FT_ERR_SUCCESS
        || destroy_error != FT_ERR_SUCCESS)
        return (0);
    return (abort_result);
}

static int data_buffer_expect_initialize_twice_abort(void)
{
    int32_t initialize_error;
    int abort_result;

    (void)g_data_buffer_lifecycle_object.destroy();
    initialize_error = g_data_buffer_lifecycle_object.initialize();
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
        abort_result = test_expect_sigabrt_signal(
            data_buffer_initialize_twice_aborts_operation);
    (void)g_data_buffer_lifecycle_object.destroy();
    if (initialize_error != FT_ERR_SUCCESS)
        return (0);
    return (abort_result);
}

FT_TEST(test_data_buffer_initialize_twice_aborts)
{
    FT_ASSERT_EQ(1, data_buffer_expect_initialize_twice_abort());
    return (1);
}

FT_TEST(test_data_buffer_destroyed_state_accessors_abort)
{
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_clear_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_size_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_data_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_tell_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_seek_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_bool_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_good_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_bad_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_write_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_read_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_enable_thread_safety_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_disable_thread_safety_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, data_buffer_expect_destroyed_abort(
        data_buffer_is_thread_safe_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_data_buffer_uninitialised_operation_error_queries_abort)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        data_buffer_get_operation_error_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        data_buffer_get_operation_error_str_uninitialised_aborts_operation));
    return (1);
}

static void data_buffer_get_error_uninitialised_aborts_operation(void)
{
    (void)g_data_buffer_uninitialised_object.get_error();
    return ;
}

FT_TEST(test_data_buffer_error_query_checks_instance_lifecycle)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(data_buffer_get_error_uninitialised_aborts_operation));
    DataBuffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_FALSE, buffer.seek(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.get_error());
    return (1);
}

FT_TEST(test_data_buffer_copy_move_from_uninitialised_source_abort_after_setup)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        data_buffer_copy_from_uninitialised_source_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        data_buffer_move_from_uninitialised_source_aborts_operation));
    return (1);
}

FT_TEST(test_data_buffer_operation_diagnostics_restore_after_destroy_and_reinitialize)
{
    DataBuffer buffer_value;
    int32_t initialize_error;
    ft_bool invalid_seek_result;
    int32_t error_before_destroy;
    int32_t destroy_error;
    int32_t destroyed_error;
    const char *destroyed_error_string;
    int32_t reinitialize_error;
    int32_t reinitialized_error;
    ft_size_t reinitialized_size;
    ft_size_t reinitialized_cursor;
    int32_t final_destroy_error;

    initialize_error = buffer_value.initialize();
    invalid_seek_result = buffer_value.seek(1U);
    error_before_destroy = buffer_value.get_operation_error();
    destroy_error = buffer_value.destroy();
    destroyed_error = buffer_value.get_operation_error();
    destroyed_error_string = buffer_value.get_operation_error_str();
    reinitialize_error = buffer_value.initialize();
    reinitialized_error = buffer_value.get_operation_error();
    reinitialized_size = buffer_value.size();
    reinitialized_cursor = buffer_value.tell();
    final_destroy_error = buffer_value.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_FALSE, invalid_seek_result);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_before_destroy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed_error);
    FT_ASSERT(destroyed_error_string != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_SUCCESS),
        destroyed_error_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reinitialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reinitialized_error);
    FT_ASSERT_EQ(0U, reinitialized_size);
    FT_ASSERT_EQ(0U, reinitialized_cursor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_destroy_error);
    return (1);
}

FT_TEST(test_data_buffer_copy_from_destroyed_source_propagates_destroyed_state)
{
    DataBuffer source_buffer;
    DataBuffer destination_buffer;
    int32_t source_initialize_error;
    int32_t source_destroy_error;
    int32_t copy_error;
    uint8_t destination_state;
    int32_t source_final_destroy_error;
    int32_t destination_final_destroy_error;

    source_initialize_error = source_buffer.initialize();
    source_destroy_error = source_buffer.destroy();
    copy_error = destination_buffer.initialize(source_buffer);
    destination_state = destination_buffer._initialised_state;
    source_final_destroy_error = source_buffer.destroy();
    destination_final_destroy_error = destination_buffer.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_final_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_final_destroy_error);
    return (1);
}
