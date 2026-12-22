#include "../test_internal.hpp"
#ifndef LIBFT_INTERNAL_HEADERS
#define LIBFT_INTERNAL_HEADERS
#endif
#include "../../Modules/Errno/errno_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static void errno_abort_uninitialised_state()
{
    errno_abort_if_uninitialised_or_destroyed(
        FT_CLASS_STATE_UNINITIALISED, "test_method");
    return ;
}

static void errno_abort_if_uninitialised_state()
{
    errno_abort_if_uninitialised(
        FT_CLASS_STATE_UNINITIALISED, "test_method");
    return ;
}

static void errno_abort_destroyed_state()
{
    errno_abort_if_uninitialised_or_destroyed(
        FT_CLASS_STATE_DESTROYED, "test_method");
    return ;
}

static void errno_abort_with_reason()
{
    errno_abort_lifecycle(FT_CLASS_STATE_UNINITIALISED,
        "test_method", "test reason");
    return ;
}

FT_TEST(test_errno_lifecycle_guard_aborts_for_uninitialised_state)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(errno_abort_uninitialised_state));
    return (1);
}

FT_TEST(test_errno_lifecycle_uninitialised_only_guard_aborts_for_uninitialised_state)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        errno_abort_if_uninitialised_state));
    return (1);
}

FT_TEST(test_errno_lifecycle_guard_aborts_for_destroyed_state)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(errno_abort_destroyed_state));
    return (1);
}

FT_TEST(test_errno_lifecycle_abort_with_reason_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(errno_abort_with_reason));
    return (1);
}

FT_TEST(test_errno_lifecycle_guard_accepts_initialised_state)
{
    errno_abort_if_uninitialised_or_destroyed(
        FT_CLASS_STATE_INITIALISED, "test_method");
    return (1);
}

FT_TEST(test_errno_lifecycle_uninitialised_only_guard_accepts_destroyed_state)
{
    errno_abort_if_uninitialised(
        FT_CLASS_STATE_DESTROYED, "test_method");
    return (1);
}
