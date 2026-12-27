#include "../test_internal.hpp"
#include "../../Modules/Buffer/byte_buffer.hpp"
#include "../../Modules/Buffer/byte_buffer_internal.hpp"
#include "../../Modules/Buffer/buffer_endian.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"

struct buffer_lock_record
{
    const pt_recursive_mutex *mutex;
    int32_t result;
    ft_size_t depth;
};

static thread_local buffer_lock_record g_buffer_attempts[2];
static thread_local uint32_t g_buffer_attempt_count;

static void buffer_record_lock(const pt_recursive_mutex *mutex, int32_t result)
{
    if (g_buffer_attempt_count < 2U)
    {
        buffer_lock_record &entry = g_buffer_attempts[g_buffer_attempt_count];
        entry.mutex = mutex;
        entry.result = result;
        entry.depth = 0U;
        if (mutex != ft_nullptr)
            entry.depth = mutex->_lock_depth.load();
    }
    g_buffer_attempt_count++;
    return ;
}

// BUF-XF-01
FT_TEST(test_buffer_lock_failure_reserve)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.reserve(32U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-02
FT_TEST(test_buffer_lock_failure_append)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.append("x", 1U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-03
FT_TEST(test_buffer_lock_failure_read)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    uint8_t result_bytes[8] = {0xC5U};
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.read(result_bytes, 1U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-04
FT_TEST(test_buffer_lock_failure_consume)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.consume(1U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-05
FT_TEST(test_buffer_lock_failure_set_read_position)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.set_read_position(4U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-06
FT_TEST(test_buffer_lock_failure_overwrite_u32_le)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.overwrite_u32_le(1U, 7U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-07
FT_TEST(test_buffer_lock_failure_find)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const ft_size_t result = buffer.find("cd", 2U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-08
FT_TEST(test_buffer_lock_failure_peek)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    uint8_t result_bytes[8] = {0xC5U};
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.peek(1U, result_bytes, 1U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-09
FT_TEST(test_buffer_lock_failure_skip)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.skip(1U);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-10
FT_TEST(test_buffer_lock_failure_view)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const uint8_t *view = storage;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.view(1U, 2U, &view);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(view == ft_nullptr);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-11
FT_TEST(test_buffer_lock_failure_shrink_to_fit)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.shrink_to_fit();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-12
FT_TEST(test_buffer_lock_failure_slice)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(12U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set_read_position(1U));
    const uint8_t *old_storage = output.data();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.slice(1U, 3U, output);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(output.data() == old_storage);
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(12U, output.capacity());
    FT_ASSERT_EQ(1U, output.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "old", 3U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-13
FT_TEST(test_buffer_lock_failure_append_buffer)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.append_buffer(buffer);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-15
FT_TEST(test_buffer_lock_failure_prepend_buffer)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.prepend_buffer(buffer);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-16
FT_TEST(test_buffer_lock_failure_clear)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.clear();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-XF-17
FT_TEST(test_buffer_lock_failure_reset_read_position)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.reset_read_position();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-P1a
FT_TEST(test_buffer_append_lock_first)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = buffer.append_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(1U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(0U, g_buffer_attempts[0].depth);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}

// BUF-OP-P1b
FT_TEST(test_buffer_append_lock_after_no_mutex)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = other._mutex;
    const int32_t result = buffer.append_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(2U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(0U, g_buffer_attempts[0].depth);
    FT_ASSERT(g_buffer_attempts[1].mutex == other._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[1].result);
    FT_ASSERT_EQ(0U, other._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}

// BUF-OP-P1c
FT_TEST(test_buffer_append_lock_second_releases_first)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = other._mutex;
    const int32_t result = buffer.append_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(2U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(1U, g_buffer_attempts[0].depth);
    FT_ASSERT(g_buffer_attempts[1].mutex == other._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[1].result);
    FT_ASSERT_EQ(0U, other._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}

// BUF-OP-P2a
FT_TEST(test_buffer_prepend_lock_first)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = buffer.prepend_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(1U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(0U, g_buffer_attempts[0].depth);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}

// BUF-OP-P2b
FT_TEST(test_buffer_prepend_lock_after_no_mutex)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = other._mutex;
    const int32_t result = buffer.prepend_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(2U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(0U, g_buffer_attempts[0].depth);
    FT_ASSERT(g_buffer_attempts[1].mutex == other._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[1].result);
    FT_ASSERT_EQ(0U, other._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}

// BUF-OP-P2c
FT_TEST(test_buffer_prepend_lock_second_releases_first)
{
    ft_byte_buffer pair[2];
    ft_byte_buffer &buffer = pair[0];
    ft_byte_buffer &other = pair[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.append("abcd", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_read_position(1U));
    const uint8_t *other_storage = other.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    g_buffer_attempt_count = 0U;
    buffer_lock_observer = buffer_record_lock;
    pt_recursive_mutex_fail_lock_for_test = other._mutex;
    const int32_t result = buffer.prepend_buffer(other);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    buffer_lock_observer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, buffer.get_error());
    FT_ASSERT_EQ(2U, g_buffer_attempt_count);
    FT_ASSERT(g_buffer_attempts[0].mutex == buffer._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_buffer_attempts[0].result);
    FT_ASSERT_EQ(1U, g_buffer_attempts[0].depth);
    FT_ASSERT(g_buffer_attempts[1].mutex == other._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, g_buffer_attempts[1].result);
    FT_ASSERT_EQ(0U, other._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(other.data() == other_storage);
    FT_ASSERT_EQ(4U, other.size());
    FT_ASSERT_EQ(4U, other.capacity());
    FT_ASSERT_EQ(1U, other.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(other.data(), "abcd", 4U));
    return (1);
}
