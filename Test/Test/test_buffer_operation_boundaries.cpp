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
#include "test_lifecycle_guard_fixture.hpp"

// BUF-OP-01a
FT_TEST(test_buffer_reserve_grows)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.reserve(15U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-01b
FT_TEST(test_buffer_reserve_within_capacity)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.reserve(7U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-02
FT_TEST(test_buffer_reserve_fixed_rejected)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_FULL, buffer.reserve(9U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-04
FT_TEST(test_buffer_position_past_size)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.set_read_position(9U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-05
FT_TEST(test_buffer_consume_past_remaining)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.consume(7U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-06
FT_TEST(test_buffer_append_null)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.append(ft_nullptr, 1U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-07
FT_TEST(test_buffer_append_null_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(ft_nullptr, 0U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-08
FT_TEST(test_buffer_append_overflow)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.append("x", FT_SYSTEM_SIZE_MAX));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-14
FT_TEST(test_buffer_read_null)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read(ft_nullptr, 1U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-15
FT_TEST(test_buffer_read_null_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read(ft_nullptr, 0U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-16
FT_TEST(test_buffer_read_too_long)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    uint8_t result_bytes[8] = {0xC5U};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read(result_bytes, 7U));
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-17
FT_TEST(test_buffer_view_null)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.view(0U, 1U, ft_nullptr));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-18
FT_TEST(test_buffer_view_beyond)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    const uint8_t *view = storage;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.view(9U, 0U, &view));
    FT_ASSERT(view == ft_nullptr);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-20
FT_TEST(test_buffer_view_end_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    const uint8_t *view = storage;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.view(8U, 0U, &view));
    FT_ASSERT(view == storage + 8U);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-24
FT_TEST(test_buffer_peek_null_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.peek(0U, ft_nullptr, 0U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-25
FT_TEST(test_buffer_peek_beyond)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    uint8_t result_bytes[8] = {0xC5U};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.peek(7U, result_bytes, 0U));
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-26
FT_TEST(test_buffer_peek_too_long)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    uint8_t result_bytes[8] = {0xC5U};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.peek(5U, result_bytes, 2U));
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-27
FT_TEST(test_buffer_peek_end_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    uint8_t result_bytes[8] = {0xC5U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.peek(6U, result_bytes, 0U));
    FT_ASSERT_EQ(0xC5U, result_bytes[0]);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-28
FT_TEST(test_buffer_skip_too_far)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.skip(7U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-29
FT_TEST(test_buffer_slice_self)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.slice(1U, 2U, buffer));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-09
FT_TEST(test_buffer_append_fresh_source)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)buffer.append_buffer(source);
        return ;
    }));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-10
FT_TEST(test_buffer_append_destroyed_source)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_buffer(source));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-11
FT_TEST(test_buffer_prepend_fresh_source)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)buffer.prepend_buffer(source);
        return ;
    }));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-12
FT_TEST(test_buffer_prepend_destroyed_source)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.prepend_buffer(source));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-23
FT_TEST(test_buffer_find_null_needle)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, buffer.find(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.get_error());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-QE-01
FT_TEST(test_buffer_missing_needle_error_string)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, buffer.find("xyz", 3U));
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_NOT_FOUND), buffer.get_error_str()));
    return (1);
}

// BUF-OP-31a
FT_TEST(test_buffer_slice_into_fresh)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.slice(2U, 3U, output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, output.is_fixed_capacity());
    FT_ASSERT_EQ(0U, output.read_position());
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "cde", 3U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-31b
FT_TEST(test_buffer_slice_into_destroyed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.slice(2U, 3U, output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, output.is_fixed_capacity());
    FT_ASSERT_EQ(0U, output.read_position());
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "cde", 3U));
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-OP-32
FT_TEST(test_buffer_shrink_empty_frees_storage)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT(buffer.data() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.shrink_to_fit());
    FT_ASSERT(buffer.data() == ft_nullptr);
    FT_ASSERT_EQ(0U, buffer.capacity());
    FT_ASSERT_EQ(0U, buffer.read_position());
    return (1);
}

// BMR-01
FT_TEST(test_buffer_slice_empty_at_end)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(12U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.slice(8U, 0U, output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, output.is_fixed_capacity());
    FT_ASSERT_EQ(0U, output.read_position());
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ(0U, output.capacity());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BMR-04
FT_TEST(test_buffer_shrink_fixed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.shrink_to_fit());
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_TRUE, buffer.is_fixed_capacity());
    FT_ASSERT_EQ(FT_ERR_FULL, buffer.append_u8(9U));
    return (1);
}

// FND-08a.1
FT_TEST(test_buffer_truncated_u8)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint8_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u8(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.2
FT_TEST(test_buffer_truncated_u16_be)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint16_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u16_be(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.3
FT_TEST(test_buffer_truncated_u16_le)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint16_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u16_le(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.4
FT_TEST(test_buffer_truncated_u32_be)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint32_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u32_be(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.5
FT_TEST(test_buffer_truncated_u32_le)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint32_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u32_le(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.6
FT_TEST(test_buffer_truncated_u64_be)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint64_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u64_be(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08a.7
FT_TEST(test_buffer_truncated_u64_le)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("01234567", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint64_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_u64_le(&value));
    FT_ASSERT_EQ(77U, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08b.1
FT_TEST(test_buffer_varuint64_unterminated)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    uint64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// FND-08b.2
FT_TEST(test_buffer_varuint64_too_long)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    uint64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BUF-OP-22a
FT_TEST(test_buffer_varint64_unterminated)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    int64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BUF-OP-22b
FT_TEST(test_buffer_varint64_too_long)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    int64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}
