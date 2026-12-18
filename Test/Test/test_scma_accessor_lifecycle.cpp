#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include <csetjmp>
#include <csignal>
#include <cstring>
#include <type_traits>
#include "../../Modules/Basic/class_nullptr.hpp"

#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/SCMA/SCMA.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static sigjmp_buf g_scma_accessor_abort_jump;

static void __attribute__((unused)) scma_accessor_abort_handler(int /*signal*/)
{
    siglongjmp(g_scma_accessor_abort_jump, 1);
}

static int scma_accessor_expect_sigabrt_in_state(
    void (*operation)(scma_handle_accessor<int> &), ft_bool destroy_before_operation)
{
    scma_handle_accessor<int> accessor;
    struct sigaction action;
    struct sigaction backup;
    int32_t saved_stderr;
    int32_t pipe_read_descriptor;
    int32_t pipe_write_descriptor;
    char output_buffer[8192];
    int setup_error;
    int destroy_error;
    volatile sig_atomic_t result;

    if (scma_test_initialize(64) != FT_ERR_SUCCESS)
        return (0);
    setup_error = accessor.initialize();
    if (setup_error != FT_ERR_SUCCESS)
    {
        scma_shutdown();
        return (0);
    }
    if (destroy_before_operation == FT_TRUE)
    {
        setup_error = accessor.destroy();
        if (setup_error != FT_ERR_SUCCESS)
        {
            scma_shutdown();
            return (0);
        }
    }
    memset(&action, 0, sizeof(action));
    action.sa_handler = scma_accessor_abort_handler;
    sigemptyset(&action.sa_mask);
    result = 0;

    if (sigaction(SIGABRT, &action, &backup) != 0)
    {
        (void)accessor.destroy();
        scma_shutdown();
        return (0);
    }
    if (test_capture_abort_output_begin(saved_stderr,
            pipe_read_descriptor, pipe_write_descriptor) == 0)
    {
        (void)sigaction(SIGABRT, &backup, ft_nullptr);
        (void)accessor.destroy();
        scma_shutdown();
        return (0);
    }
    if (sigsetjmp(g_scma_accessor_abort_jump, 1) == 0)
    {
        operation(accessor);
    }
    else
    {
        result = 1;
    }
    if (test_capture_abort_output_end(saved_stderr, pipe_read_descriptor,
            pipe_write_descriptor, output_buffer, sizeof(output_buffer)) == 0)
    {
        (void)sigaction(SIGABRT, &backup, ft_nullptr);
        (void)accessor.destroy();
        scma_shutdown();
        return (0);
    }
    if (sigaction(SIGABRT, &backup, ft_nullptr) != 0)
    {
        (void)accessor.destroy();
        scma_shutdown();
        return (0);
    }
    destroy_error = accessor.destroy();
    scma_shutdown();
    if (destroy_error != FT_ERR_SUCCESS)
        return (0);
    return (result);
}

static void scma_accessor_initialize_twice_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.initialize();
    return ;
}

static void scma_accessor_is_bound_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_bound();
    return ;
}

static void scma_accessor_is_initialised_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_initialised();
    return ;
}

static void scma_accessor_get_handle_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.get_handle();
    return ;
}

static void scma_accessor_bind_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    scma_handle handle = scma_invalid_handle();

    (void)accessor.bind(handle);
    return ;
}

static void scma_accessor_enable_thread_safety_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.enable_thread_safety();
    return ;
}

static void scma_accessor_disable_thread_safety_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.disable_thread_safety();
    return ;
}

static void scma_accessor_is_thread_safe_on_destroyed_aborts_operation(
    scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_thread_safe();
    return ;
}

static void scma_accessor_move_from_uninitialised_source_aborts_operation(
        scma_handle_accessor<int> &accessor)
{
    scma_handle_accessor<int> source;

    (void)accessor.move(source);
    return ;
}

FT_TEST(test_scma_accessor_initialize_destroy_reinitialize_success)
{
    scma_handle_accessor<int> accessor;

    FT_ASSERT_EQ(0, scma_test_initialize(64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize());
    FT_ASSERT_EQ(1, accessor.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), accessor._handle.index);
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), accessor._handle.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize());
    FT_ASSERT_EQ(1, accessor.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_accessor_initialize_with_handle_binds)
{
    scma_handle_accessor<int> accessor;
    scma_handle handle;

    FT_ASSERT_EQ(0, scma_test_initialize(128));
    handle = scma_allocate(sizeof(int));
    FT_ASSERT_EQ(1, scma_handle_is_valid(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize(handle));
    FT_ASSERT_EQ(1, accessor.is_initialised());
    FT_ASSERT_EQ(1, accessor.is_bound());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    FT_ASSERT_EQ(0, scma_free(handle));
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_accessor_initialize_invalid_handle_sets_error_and_unbinds)
{
    scma_handle_accessor<int> accessor;
    scma_handle invalid_handle;

    FT_ASSERT_EQ(0, scma_test_initialize(64));
    invalid_handle.index = FT_SYSTEM_SIZE_MAX;
    invalid_handle.generation = FT_SYSTEM_SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, accessor.initialize(invalid_handle));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, accessor._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, accessor.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize());
    FT_ASSERT_EQ(0, accessor.is_bound());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_accessor_initialize_with_inactive_handle_leaves_destroyed_state)
{
    scma_handle_accessor<int> accessor;
    scma_handle inactive_handle;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64));
    inactive_handle = scma_allocate(sizeof(int));
    FT_ASSERT_EQ(1, scma_handle_is_valid(inactive_handle));
    scma_shutdown();
    FT_ASSERT_EQ(0, scma_handle_is_valid(inactive_handle));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, accessor.initialize(inactive_handle));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, accessor._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, accessor.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64));
    FT_ASSERT_EQ(0, scma_handle_is_valid(inactive_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, accessor._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_accessor_move_from_destroyed_source_propagates_destroyed_state)
{
    scma_handle_accessor<int> source;
    scma_handle_accessor<int> destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_accessor_move_from_uninitialised_source_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_move_from_uninitialised_source_aborts_operation,
        FT_FALSE));
    return (1);
}

FT_TEST(test_scma_accessor_initialize_twice_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_initialize_twice_aborts_operation, FT_FALSE));
    return (1);
}

FT_TEST(test_scma_accessor_is_bound_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_is_bound_on_destroyed_aborts_operation, FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_is_initialised_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_is_initialised_on_destroyed_aborts_operation, FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_get_handle_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_get_handle_on_destroyed_aborts_operation, FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_bind_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_bind_on_destroyed_aborts_operation, FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_enable_thread_safety_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_enable_thread_safety_on_destroyed_aborts_operation,
        FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_disable_thread_safety_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_disable_thread_safety_on_destroyed_aborts_operation,
        FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_is_thread_safe_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state(
        scma_accessor_is_thread_safe_on_destroyed_aborts_operation,
        FT_TRUE));
    return (1);
}

FT_TEST(test_scma_accessor_destroy_is_idempotent_in_uninitialised_and_destroyed_states)
{
    scma_handle_accessor<int> accessor;
    int32_t uninitialised_destroy_error;
    int32_t initialize_error;
    int32_t first_destroy_error;
    int32_t second_destroy_error;

    if (scma_test_initialize(64) != FT_ERR_SUCCESS)
        return (0);
    uninitialised_destroy_error = accessor.destroy();
    initialize_error = accessor.initialize();
    first_destroy_error = accessor.destroy();
    second_destroy_error = accessor.destroy();
    scma_shutdown();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, uninitialised_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_destroy_error);
    return (1);
}

FT_TEST(test_scma_accessor_destroyed_state_allows_error_queries)
{
    scma_handle_accessor<int> accessor;
    scma_handle invalid_handle = scma_invalid_handle();
    int32_t initialize_error;
    int32_t destroyed_error;
    int32_t destroy_error;
    const char *destroyed_error_string;

    if (scma_test_initialize(64) != FT_ERR_SUCCESS)
        return (0);
    initialize_error = accessor.initialize(invalid_handle);
    destroyed_error = accessor.get_error();
    destroyed_error_string = accessor.get_error_str();
    destroy_error = accessor.destroy();
    scma_shutdown();

    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, initialize_error);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, destroyed_error);
    FT_ASSERT(destroyed_error_string != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_HANDLE),
        destroyed_error_string));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    return (1);
}

FT_TEST(test_scma_accessor_copy_constructor_deleted)
{
    FT_ASSERT_EQ(false,
        static_cast<bool>(std::is_copy_constructible<scma_handle_accessor<int> >::value));
    return (1);
}

FT_TEST(test_scma_accessor_move_constructor_deleted)
{
    FT_ASSERT_EQ(false,
        static_cast<bool>(std::is_move_constructible<scma_handle_accessor<int> >::value));
    return (1);
}

// SAC-G01D
FT_TEST(test_scma_accessor_destroyed_read_struct_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.read_struct(value);
    }, FT_TRUE));
    return (1);
}

// SAC-G02D
FT_TEST(test_scma_accessor_destroyed_write_struct_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.write_struct(value);
    }, FT_TRUE));
    return (1);
}

// SAC-G03D
FT_TEST(test_scma_accessor_destroyed_read_at_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.read_at(value, 0U);
    }, FT_TRUE));
    return (1);
}

// SAC-G04D
FT_TEST(test_scma_accessor_destroyed_write_at_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.write_at(value, 0U);
    }, FT_TRUE));
    return (1);
}

// SAC-G05D
FT_TEST(test_scma_accessor_destroyed_get_count_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.get_count();
    }, FT_TRUE));
    return (1);
}

// SAC-G06D
FT_TEST(test_scma_accessor_destroyed_dereference_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator*();
    }, FT_TRUE));
    return (1);
}

// SAC-G07D
FT_TEST(test_scma_accessor_destroyed_const_dereference_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator*();
    }, FT_TRUE));
    return (1);
}

// SAC-G08D
FT_TEST(test_scma_accessor_destroyed_arrow_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator->();
    }, FT_TRUE));
    return (1);
}

// SAC-G09D
FT_TEST(test_scma_accessor_destroyed_const_arrow_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator->();
    }, FT_TRUE));
    return (1);
}

// SAC-G10D
FT_TEST(test_scma_accessor_destroyed_subscript_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator[](0U);
    }, FT_TRUE));
    return (1);
}

// SAC-G11D
FT_TEST(test_scma_accessor_destroyed_const_subscript_aborts)
{
    FT_ASSERT_EQ(1, scma_accessor_expect_sigabrt_in_state([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator[](0U);
    }, FT_TRUE));
    return (1);
}
