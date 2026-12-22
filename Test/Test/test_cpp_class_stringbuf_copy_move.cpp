#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_stringbuf.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static int stringbuf_copy_move_expect_sigabrt(void (*operation)(void))
{
    return (test_expect_sigabrt_signal(operation));
}

static ft_bool g_stringbuf_get_error_returned = FT_FALSE;
static ft_bool g_stringbuf_get_error_str_returned = FT_FALSE;
static ft_bool g_stringbuf_guard_returned = FT_FALSE;
static int32_t g_stringbuf_guard_operation = 0;
static ft_stringbuf g_stringbuf_guard_buffer;
static ft_string g_stringbuf_guard_source_string;
static ft_string g_stringbuf_guard_output_string;
static char g_stringbuf_guard_read_buffer[1];

#define STRINGBUF_GUARD_READ 1
#define STRINGBUF_GUARD_GET_STRING 2
#define STRINGBUF_GUARD_IS_VALID 3
#define STRINGBUF_GUARD_ENABLE_THREAD_SAFETY 4
#define STRINGBUF_GUARD_DISABLE_THREAD_SAFETY 5
#define STRINGBUF_GUARD_IS_THREAD_SAFE 6

static void stringbuf_get_error_uninitialised_operation(void)
{
    ft_stringbuf buffer;

    (void)buffer.get_error();
    g_stringbuf_get_error_returned = FT_TRUE;
    return ;
}

static void stringbuf_get_error_str_uninitialised_operation(void)
{
    ft_stringbuf buffer;

    (void)buffer.get_error_str();
    g_stringbuf_get_error_str_returned = FT_TRUE;
    return ;
}

static void stringbuf_inactive_guard_operation(void)
{
    if (g_stringbuf_guard_operation == STRINGBUF_GUARD_READ)
        (void)g_stringbuf_guard_buffer.read(g_stringbuf_guard_read_buffer, 1);
    else if (g_stringbuf_guard_operation == STRINGBUF_GUARD_GET_STRING)
        (void)g_stringbuf_guard_buffer.get_string(g_stringbuf_guard_output_string);
    else if (g_stringbuf_guard_operation == STRINGBUF_GUARD_IS_VALID)
        (void)g_stringbuf_guard_buffer.is_valid();
    else if (g_stringbuf_guard_operation == STRINGBUF_GUARD_ENABLE_THREAD_SAFETY)
        (void)g_stringbuf_guard_buffer.enable_thread_safety();
    else if (g_stringbuf_guard_operation == STRINGBUF_GUARD_DISABLE_THREAD_SAFETY)
        (void)g_stringbuf_guard_buffer.disable_thread_safety();
    else if (g_stringbuf_guard_operation == STRINGBUF_GUARD_IS_THREAD_SAFE)
        (void)g_stringbuf_guard_buffer.is_thread_safe();
    g_stringbuf_guard_returned = FT_TRUE;
    return ;
}

static void stringbuf_uninitialised_self_move_operation(void)
{
    ft_stringbuf buffer;

    (void)buffer.move(buffer);
    g_stringbuf_guard_returned = FT_TRUE;
    return ;
}

static int stringbuf_expect_inactive_guard(int32_t operation, ft_bool destroyed_state)
{
    int32_t abort_result;

    if (g_stringbuf_guard_buffer.destroy() != FT_ERR_SUCCESS
        || g_stringbuf_guard_output_string.destroy() != FT_ERR_SUCCESS
        || g_stringbuf_guard_source_string.destroy() != FT_ERR_SUCCESS)
        return (0);
    if (g_stringbuf_guard_output_string.initialize("sentinel") != FT_ERR_SUCCESS)
        return (0);
    if (g_stringbuf_guard_source_string.initialize("value") != FT_ERR_SUCCESS)
        return (0);
    if (g_stringbuf_guard_buffer.initialize(
            g_stringbuf_guard_source_string) != FT_ERR_SUCCESS)
        return (0);
    if (destroyed_state == FT_FALSE)
        g_stringbuf_guard_buffer._initialised_state = FT_CLASS_STATE_UNINITIALISED;
    else
        g_stringbuf_guard_buffer._initialised_state = FT_CLASS_STATE_DESTROYED;
    g_stringbuf_guard_operation = operation;
    g_stringbuf_guard_returned = FT_FALSE;
    abort_result = stringbuf_copy_move_expect_sigabrt(
        stringbuf_inactive_guard_operation);
    g_stringbuf_guard_buffer._initialised_state = FT_CLASS_STATE_INITIALISED;
    if (g_stringbuf_guard_buffer.destroy() != FT_ERR_SUCCESS
        || g_stringbuf_guard_output_string.destroy() != FT_ERR_SUCCESS
        || g_stringbuf_guard_source_string.destroy() != FT_ERR_SUCCESS)
        return (0);
    if (abort_result != 1 || g_stringbuf_guard_returned != FT_FALSE)
        return (0);
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_default_destroy_is_noop)
{
    ft_stringbuf buffer;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, buffer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, buffer._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, buffer._mutex);
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_uninitialised_self_move_aborts)
{
    g_stringbuf_guard_returned = FT_FALSE;
    FT_ASSERT_EQ(1, stringbuf_copy_move_expect_sigabrt(
        stringbuf_uninitialised_self_move_operation));
    FT_ASSERT_EQ(FT_FALSE, g_stringbuf_guard_returned);
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_read_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_READ, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_get_string_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_GET_STRING, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_is_valid_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_IS_VALID, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_enable_thread_safety_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_ENABLE_THREAD_SAFETY, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_disable_thread_safety_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_DISABLE_THREAD_SAFETY, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_is_thread_safe_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_IS_THREAD_SAFE, FT_FALSE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_read_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_READ, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_get_string_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_GET_STRING, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_is_valid_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_IS_VALID, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_enable_thread_safety_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_ENABLE_THREAD_SAFETY, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_disable_thread_safety_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_DISABLE_THREAD_SAFETY, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_is_thread_safe_destroyed_aborts)
{
    FT_ASSERT_EQ(1, stringbuf_expect_inactive_guard(
        STRINGBUF_GUARD_IS_THREAD_SAFE, FT_TRUE));
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_error_queries_follow_lifecycle_contract)
{
    ft_string source_string;
    ft_stringbuf buffer;

    g_stringbuf_get_error_returned = FT_FALSE;
    g_stringbuf_get_error_str_returned = FT_FALSE;
    FT_ASSERT_EQ(1, stringbuf_copy_move_expect_sigabrt(
        stringbuf_get_error_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_stringbuf_get_error_returned);
    FT_ASSERT_EQ(1, stringbuf_copy_move_expect_sigabrt(
        stringbuf_get_error_str_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_stringbuf_get_error_str_returned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_string.initialize("abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(source_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.get_error());
    FT_ASSERT_EQ(0, ft_strcmp(buffer.get_error_str(), ft_strerror(FT_ERR_SUCCESS)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_string.destroy());
    return (1);
}

FT_TEST(test_cpp_class_stringbuf_move_constructor_transfers_state)
{
    ft_string source_string;
    ft_string remaining_string;
    ft_stringbuf source_buffer;
    char prefix_buffer[3];
    ssize_t bytes_read;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_string.initialize("abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remaining_string.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_buffer.initialize(source_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_buffer.enable_thread_safety());
    pt_recursive_mutex *source_mutex = source_buffer._mutex;
    bytes_read = source_buffer.read(prefix_buffer, 2);
    FT_ASSERT_EQ(2, static_cast<int>(bytes_read));
    prefix_buffer[2] = '\0';
    FT_ASSERT_EQ(0, ft_strcmp(prefix_buffer, "ab"));

    ft_stringbuf moved_buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_buffer.initialize(source_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_buffer.move(source_buffer));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source_buffer._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, source_buffer._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, moved_buffer._initialised_state);
    FT_ASSERT_EQ(2U, moved_buffer._position);
    FT_ASSERT_EQ(FT_TRUE, moved_buffer.is_thread_safe());
    FT_ASSERT_EQ(source_mutex, moved_buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_buffer.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_buffer.get_string(remaining_string));
    FT_ASSERT_EQ(0, ft_strcmp(remaining_string.c_str(), "cdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_buffer.initialize(source_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remaining_string.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_string.destroy());
    return (1);
}
