#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include <csetjmp>
#include <csignal>
#include <cstring>
#include <new>
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/SCMA/SCMA.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static sigjmp_buf g_scma_accessor_uninitialised_jump;

static void __attribute__((unused)) scma_accessor_uninitialised_handler(int /*signal*/)
{
    siglongjmp(g_scma_accessor_uninitialised_jump, 1);
}

static int scma_expect_sigabrt_uninitialised(void (*operation)(scma_handle_accessor<int>&))
{
    struct sigaction action;
    struct sigaction backup;
    alignas(scma_handle_accessor<int>) unsigned char storage[
        sizeof(scma_handle_accessor<int>)];
    scma_handle_accessor<int> *accessor_pointer;
    volatile sig_atomic_t result;
    int capture_result;
    int restore_result;
    int32_t saved_stderr;
    int32_t pipe_read_descriptor;
    int32_t pipe_write_descriptor;
    char output_buffer[8192];

    accessor_pointer = new (storage) scma_handle_accessor<int>();
    result = 0;
    memset(&action, 0, sizeof(action));
    action.sa_handler = scma_accessor_uninitialised_handler;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGABRT, &action, &backup) != 0)
    {
        accessor_pointer->~scma_handle_accessor<int>();
        return (0);
    }
    if (test_capture_abort_output_begin(saved_stderr,
            pipe_read_descriptor, pipe_write_descriptor) == 0)
    {
        (void)sigaction(SIGABRT, &backup, ft_nullptr);
        accessor_pointer->~scma_handle_accessor<int>();
        return (0);
    }
    if (sigsetjmp(g_scma_accessor_uninitialised_jump, 1) == 0)
        operation(*accessor_pointer);
    else
        result = 1;
    capture_result = test_capture_abort_output_end(saved_stderr,
        pipe_read_descriptor, pipe_write_descriptor, output_buffer,
        sizeof(output_buffer));
    restore_result = sigaction(SIGABRT, &backup, ft_nullptr);
    accessor_pointer->~scma_handle_accessor<int>();
    if (capture_result == 0 || restore_result != 0)
        return (0);
    return (result);
}

static void scma_call_is_initialised(scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_initialised();
    return ;
}

static void scma_call_bind(scma_handle_accessor<int> &accessor)
{
    scma_handle handle;

    handle.index = 0;
    handle.generation = 0;
    (void)accessor.bind(handle);
    return ;
}

static void scma_call_is_bound(scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_bound();
    return ;
}

static void scma_call_get_handle(scma_handle_accessor<int> &accessor)
{
    (void)accessor.get_handle();
    return ;
}

static void scma_call_get_error(scma_handle_accessor<int> &accessor)
{
    (void)accessor.get_error();
    return ;
}

static void scma_call_get_error_str(scma_handle_accessor<int> &accessor)
{
    (void)accessor.get_error_str();
    return ;
}

static void scma_call_enable_thread_safety(scma_handle_accessor<int> &accessor)
{
    (void)accessor.enable_thread_safety();
    return ;
}

static void scma_call_disable_thread_safety(scma_handle_accessor<int> &accessor)
{
    (void)accessor.disable_thread_safety();
    return ;
}

static void scma_call_is_thread_safe(scma_handle_accessor<int> &accessor)
{
    (void)accessor.is_thread_safe();
    return ;
}

static void scma_call_noop(scma_handle_accessor<int> &accessor)
{
    (void)accessor;
    return ;
}
FT_TEST(test_scma_accessor_uninitialised_is_initialised_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_is_initialised));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_bind_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_bind));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_is_bound_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_is_bound));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_get_handle_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_get_handle));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_get_error_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_get_error));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_get_error_str_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(scma_call_get_error_str));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_enable_thread_safety_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(
        scma_call_enable_thread_safety));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_disable_thread_safety_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(
        scma_call_disable_thread_safety));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_is_thread_safe_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised(
        scma_call_is_thread_safe));
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_destroy_returns_success)
{
    scma_handle_accessor<int> accessor;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.destroy());
    return (1);
}

FT_TEST(test_scma_accessor_uninitialised_destructor_tolerates_object)
{
    FT_ASSERT_EQ(0, scma_expect_sigabrt_uninitialised(scma_call_noop));
    return (1);
}

static void scma_destructor_with_lock_failure_operation()
{
    alignas(scma_handle_accessor<int>) unsigned char storage[
        sizeof(scma_handle_accessor<int>)];
    scma_handle_accessor<int> *accessor_pointer;

    accessor_pointer = new (storage) scma_handle_accessor<int>();
    (void)accessor_pointer->initialize();
    pt_recursive_mutex_lock_override_error_code.store(
        FT_ERR_SYS_MUTEX_LOCK_FAILED, std::memory_order_release);
    accessor_pointer->~scma_handle_accessor<int>();
    pt_recursive_mutex_lock_override_error_code.store(
        FT_ERR_SUCCESS, std::memory_order_release);
    return ;
}

static int scma_expect_sigabrt_destructor_with_lock_failure(void)
{
    int operation_result;

    pt_recursive_mutex_lock_override_error_code.store(
        FT_ERR_SUCCESS, std::memory_order_release);
    operation_result = test_expect_sigabrt_signal(
        scma_destructor_with_lock_failure_operation);
    pt_recursive_mutex_lock_override_error_code.store(
        FT_ERR_SUCCESS, std::memory_order_release);
    return (operation_result);
}

FT_TEST(test_scma_accessor_destructor_survives_mutex_lock_failure)
{
    FT_ASSERT_EQ(0, scma_expect_sigabrt_destructor_with_lock_failure());
    return (1);
}

// SAC-G01U
FT_TEST(test_scma_accessor_uninitialised_read_struct_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.read_struct(value);
    }));
    return (1);
}

// SAC-G02U
FT_TEST(test_scma_accessor_uninitialised_write_struct_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.write_struct(value);
    }));
    return (1);
}

// SAC-G03U
FT_TEST(test_scma_accessor_uninitialised_read_at_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.read_at(value, 0U);
    }));
    return (1);
}

// SAC-G04U
FT_TEST(test_scma_accessor_uninitialised_write_at_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        int value = 17;
        (void)accessor.write_at(value, 0U);
    }));
    return (1);
}

// SAC-G05U
FT_TEST(test_scma_accessor_uninitialised_get_count_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.get_count();
    }));
    return (1);
}

// SAC-G06U
FT_TEST(test_scma_accessor_uninitialised_dereference_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator*();
    }));
    return (1);
}

// SAC-G07U
FT_TEST(test_scma_accessor_uninitialised_const_dereference_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator*();
    }));
    return (1);
}

// SAC-G08U
FT_TEST(test_scma_accessor_uninitialised_arrow_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator->();
    }));
    return (1);
}

// SAC-G09U
FT_TEST(test_scma_accessor_uninitialised_const_arrow_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator->();
    }));
    return (1);
}

// SAC-G10U
FT_TEST(test_scma_accessor_uninitialised_subscript_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.operator[](0U);
    }));
    return (1);
}

// SAC-G11U
FT_TEST(test_scma_accessor_uninitialised_const_subscript_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        const scma_handle_accessor<int> &view = accessor;
        (void)view.operator[](0U);
    }));
    return (1);
}

// SACC-L43
FT_TEST(test_scma_accessor_uninitialised_self_move_aborts)
{
    FT_ASSERT_EQ(1, scma_expect_sigabrt_uninitialised([](scma_handle_accessor<int> &accessor)
    {
        (void)accessor.move(accessor);
    }));
    return (1);
}
