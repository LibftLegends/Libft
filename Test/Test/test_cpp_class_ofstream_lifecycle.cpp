#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_ofstream.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

static ft_ofstream g_ofstream_lifecycle_object;
static ft_ofstream g_ofstream_uninitialised_object;

static void ofstream_move_uninitialised_self_aborts_operation(void)
{
    (void)g_ofstream_uninitialised_object.move(g_ofstream_uninitialised_object);
    return ;
}

FT_TEST(test_ft_ofstream_move_uninitialised_self_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_ofstream_uninitialised_object._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(ofstream_move_uninitialised_self_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_destroy_uninitialised_is_no_op)
{
    ft_ofstream stream_value;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream_value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream_value._initialised_state);
    return (1);
}

FT_TEST(test_ft_ofstream_move_initialised_self_is_no_op)
{
    ft_ofstream stream_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.move(stream_value));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream_value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_value.destroy());
    return (1);
}

FT_TEST(test_ft_ofstream_move_destroyed_source_replaces_initialised_destination)
{
    ft_ofstream source_stream;
    ft_ofstream destination_stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.move(source_stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination_stream._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        destination_stream._file._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.destroy());
    return (1);
}

FT_TEST(test_ft_ofstream_move_destroyed_source_to_fresh_destination)
{
    ft_ofstream source_stream;
    ft_ofstream destination_stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.move(source_stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination_stream._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED,
        destination_stream._file._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_stream.destroy());
    return (1);
}

static void ofstream_initialize_twice_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.initialize();
    return ;
}

static void ofstream_open_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.open(ft_nullptr);
    return ;
}

static void ofstream_write_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.write("payload");
    return ;
}

static void ofstream_close_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.close();
    return ;
}

static void ofstream_enable_thread_safety_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.enable_thread_safety();
    return ;
}

static void ofstream_disable_thread_safety_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.disable_thread_safety();
    return ;
}

static void ofstream_is_thread_safe_destroyed_aborts_operation(void)
{
    (void)g_ofstream_lifecycle_object.is_thread_safe();
    return ;
}

static int ofstream_expect_destroyed_abort(void (*operation)(void))
{
    int32_t initialize_error;
    int32_t destroy_error;
    int abort_result;

    (void)g_ofstream_lifecycle_object.destroy();
    initialize_error = g_ofstream_lifecycle_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_ofstream_lifecycle_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = test_expect_sigabrt_signal(operation);
    }
    if (abort_result == 0)
        (void)g_ofstream_lifecycle_object.destroy();
    if (initialize_error != FT_ERR_SUCCESS
        || destroy_error != FT_ERR_SUCCESS)
        return (0);
    return (abort_result);
}

FT_TEST(test_ft_ofstream_initialize_twice_aborts)
{
    int32_t initialize_error;
    int abort_result;

    (void)g_ofstream_lifecycle_object.destroy();
    initialize_error = g_ofstream_lifecycle_object.initialize();
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
        abort_result = test_expect_sigabrt_signal(
            ofstream_initialize_twice_aborts_operation);
    (void)g_ofstream_lifecycle_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_ft_ofstream_open_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_open_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_write_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_write_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_close_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_close_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_enable_thread_safety_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_enable_thread_safety_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_disable_thread_safety_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_disable_thread_safety_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_is_thread_safe_destroyed_aborts)
{
    FT_ASSERT_EQ(1, ofstream_expect_destroyed_abort(
        ofstream_is_thread_safe_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_ft_ofstream_destroyed_error_queries_and_reinitialize)
{
    int32_t initialize_error;
    int32_t error_setting_error;
    int32_t destroy_error;
    int32_t repeated_destroy_error;
    int32_t destroyed_error;
    const char *destroyed_error_string;
    int32_t reinitialize_error;
    int32_t final_destroy_error;

    (void)g_ofstream_lifecycle_object.destroy();
    initialize_error = g_ofstream_lifecycle_object.initialize();
    error_setting_error = g_ofstream_lifecycle_object.open(ft_nullptr);
    destroy_error = g_ofstream_lifecycle_object.destroy();
    repeated_destroy_error = g_ofstream_lifecycle_object.destroy();
    destroyed_error = g_ofstream_lifecycle_object.get_error();
    destroyed_error_string = g_ofstream_lifecycle_object.get_error_str();
    reinitialize_error = g_ofstream_lifecycle_object.initialize();
    final_destroy_error = g_ofstream_lifecycle_object.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_setting_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, repeated_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed_error);
    FT_ASSERT(destroyed_error_string != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_SUCCESS),
        destroyed_error_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reinitialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_destroy_error);
    return (1);
}

FT_TEST(test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart)
{
    int32_t initialize_error;
    int32_t enable_error;
    pt_recursive_mutex *installed_mutex;
    int32_t destroy_error;
    int32_t reinitialize_error;
    ft_bool reinitialized_thread_safe;
    int32_t final_destroy_error;

    (void)g_ofstream_lifecycle_object.destroy();
    initialize_error = g_ofstream_lifecycle_object.initialize();
    enable_error = g_ofstream_lifecycle_object.enable_thread_safety();
    installed_mutex = g_ofstream_lifecycle_object._mutex;
    destroy_error = g_ofstream_lifecycle_object.destroy();
    reinitialize_error = g_ofstream_lifecycle_object.initialize();
    reinitialized_thread_safe = g_ofstream_lifecycle_object.is_thread_safe();
    final_destroy_error = g_ofstream_lifecycle_object.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, enable_error);
    FT_ASSERT(installed_mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        g_ofstream_lifecycle_object._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, g_ofstream_lifecycle_object._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reinitialize_error);
    FT_ASSERT_EQ(FT_FALSE, reinitialized_thread_safe);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_destroy_error);
    return (1);
}
