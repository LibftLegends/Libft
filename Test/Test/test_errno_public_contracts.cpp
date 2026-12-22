#include "../test_internal.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <string>
#include <type_traits>

// ERC-C01 through ERC-C05
static_assert(std::is_same_v<std::underlying_type_t<PTErrorCode>, int32_t>);
static_assert(ERRNO_OFFSET == 2000);
static_assert(FT_ERR_NO_MEMORY == -1);
static_assert(FT_ERR_SYSTEM == -2);
static_assert(FT_ERR_SSL_SYSCALL_ERROR == -15);

// ERR-MAC-01
FT_TEST(test_errno_is_success)
{
    FT_ASSERT(!FT_ERR_IS_SUCCESS(FT_ERR_NO_MEMORY));
    FT_ASSERT(FT_ERR_IS_SUCCESS(FT_ERR_SUCCESS));
    FT_ASSERT(!FT_ERR_IS_SUCCESS(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// ERR-MAC-02
FT_TEST(test_errno_has_error)
{
    FT_ASSERT(FT_ERR_HAS_ERROR(FT_ERR_NO_MEMORY));
    FT_ASSERT(!FT_ERR_HAS_ERROR(FT_ERR_SUCCESS));
    FT_ASSERT(FT_ERR_HAS_ERROR(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// ERR-MAC-03
FT_TEST(test_errno_is_critical)
{
    FT_ASSERT(FT_ERR_IS_CRITICAL(FT_ERR_NO_MEMORY));
    FT_ASSERT(!FT_ERR_IS_CRITICAL(FT_ERR_SUCCESS));
    FT_ASSERT(!FT_ERR_IS_CRITICAL(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// ERR-MAC-04
FT_TEST(test_errno_is_recoverable)
{
    FT_ASSERT(!FT_ERR_IS_RECOVERABLE(FT_ERR_NO_MEMORY));
    FT_ASSERT(!FT_ERR_IS_RECOVERABLE(FT_ERR_SUCCESS));
    FT_ASSERT(FT_ERR_IS_RECOVERABLE(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// ERR-MAC-05a
FT_TEST(test_errno_legacy_success)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_SYS_ERR_SUCCESS);
    return (1);
}

// ERR-MAC-05b
FT_TEST(test_errno_legacy_no_memory)
{
    FT_ASSERT_EQ(FT_ERR_SYS_NO_MEMORY, FT_SYS_ERR_NO_MEMORY);
    return (1);
}

// ERR-MAC-06
FT_TEST(test_errno_class_states)
{
    FT_ASSERT_EQ(0U, FT_CLASS_STATE_UNINITIALISED);
    FT_ASSERT_EQ(1U, FT_CLASS_STATE_DESTROYED);
    FT_ASSERT_EQ(2U, FT_CLASS_STATE_INITIALISED);
    return (1);
}

// ERR-REG-01
FT_TEST(test_errno_message_database_unavailable)
{
    const char *message = ft_strerror(FT_ERR_DATABASE_UNAVAILABLE);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Database unavailable"));
    return (1);
}

// ERR-REG-02
FT_TEST(test_errno_message_sys_internal)
{
    const char *message = ft_strerror(FT_ERR_SYS_INTERNAL);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Internal system error"));
    return (1);
}

// ERR-REG-03
FT_TEST(test_errno_message_sys_mutex_unlock_failed)
{
    const char *message = ft_strerror(FT_ERR_SYS_MUTEX_UNLOCK_FAILED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Mutex unlock failed"));
    return (1);
}

// ERR-REG-04
FT_TEST(test_errno_message_sys_mutex_not_owner)
{
    const char *message = ft_strerror(FT_ERR_SYS_MUTEX_NOT_OWNER);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Thread is not the owner of the mutex"));
    return (1);
}

// ERR-REG-05
FT_TEST(test_errno_message_sys_mutex_already_locked)
{
    const char *message = ft_strerror(FT_ERR_SYS_MUTEX_ALREADY_LOCKED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Mutex already locked"));
    return (1);
}

// ERR-REG-06
FT_TEST(test_errno_message_sys_mutex_lock_failed)
{
    const char *message = ft_strerror(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Mutex lock failed"));
    return (1);
}

// ERR-REG-07
FT_TEST(test_errno_message_sys_invalid_state)
{
    const char *message = ft_strerror(FT_ERR_SYS_INVALID_STATE);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Invalid internal state"));
    return (1);
}

// ERR-REG-08
FT_TEST(test_errno_message_sys_no_memory)
{
    const char *message = ft_strerror(FT_ERR_SYS_NO_MEMORY);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "System memory allocation failed"));
    return (1);
}

// ERR-REG-09
FT_TEST(test_errno_message_file_open_failed)
{
    const char *message = ft_strerror(FT_ERR_FILE_OPEN_FAILED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "File open failed"));
    return (1);
}

// ERR-REG-10
FT_TEST(test_errno_message_network_connect_failed)
{
    const char *message = ft_strerror(FT_ERR_NETWORK_CONNECT_FAILED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Network connection failed"));
    return (1);
}

// ERR-REG-11
FT_TEST(test_errno_message_thread_busy)
{
    const char *message = ft_strerror(FT_ERR_THREAD_BUSY);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Thread is currently busy"));
    return (1);
}

// ERR-REG-12
FT_TEST(test_errno_message_crypto_invalid_padding)
{
    const char *message = ft_strerror(FT_ERR_CRYPTO_INVALID_PADDING);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Invalid cryptographic padding"));
    return (1);
}

// ERR-REG-13
FT_TEST(test_errno_message_timeout)
{
    const char *message = ft_strerror(FT_ERR_TIMEOUT);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Operation timed out"));
    return (1);
}

// ERR-REG-14
FT_TEST(test_errno_message_not_initialised)
{
    const char *message = ft_strerror(FT_ERR_NOT_INITIALISED);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Object not initialised"));
    return (1);
}

// ERR-REG-15
FT_TEST(test_errno_message_system)
{
    const char *message = ft_strerror(FT_ERR_SYSTEM);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "System error encountered"));
    return (1);
}

// ERC-O01
FT_TEST(test_errno_offset_boundary)
{
    const char *message = ft_strerror(ERRNO_OFFSET);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(message, "Unrecognized error code"));
    return (1);
}

// FND-03f.1
FT_TEST(test_errno_maximum_fallback)
{
    const char *native = cmp_system_strerror(FT_INT32_MAX);
    std::string expected = "Unrecognized error code";
    if (native != ft_nullptr)
        expected = native;
    const char *message = ft_strerror(FT_INT32_MAX);
    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT(expected == message);
    return (1);
}

// ERR-LC-02
FT_TEST(test_errno_uninitialised_guard_accepts_initialised)
{
    errno_abort_if_uninitialised(FT_CLASS_STATE_INITIALISED, "audit::initialised");
    return (1);
}
