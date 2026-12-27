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

// BMR-C01
static constexpr ft_bool buffer_stores_guarded_word()
{
    uint8_t bytes[] = {0xA1U, 0U, 0U, 0xB2U};
    buffer_store_le<uint16_t>(bytes + 1U, 0x1234U);
    return (bytes[0] == 0xA1U && bytes[1] == 0x34U
        && bytes[2] == 0x12U && bytes[3] == 0xB2U);
}

static_assert(buffer_stores_guarded_word());

// BMR-C02
static constexpr uint8_t BUFFER_WORD_BYTES[] = {0x34U, 0x12U};
static_assert(buffer_load_le<uint16_t>(BUFFER_WORD_BYTES) == 0x1234U);

// BSR-01
FT_TEST(test_buffer_append_u16_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x12U, 0x34U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u16_be(UINT16_C(0x1234)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-07
FT_TEST(test_buffer_read_u16_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x12U, 0x34U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint16_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u16_be(&value));
    FT_ASSERT_EQ(UINT16_C(0x1234), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-02
FT_TEST(test_buffer_append_u16_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x34U, 0x12U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u16_le(UINT16_C(0x1234)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-08
FT_TEST(test_buffer_read_u16_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x34U, 0x12U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint16_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u16_le(&value));
    FT_ASSERT_EQ(UINT16_C(0x1234), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-03
FT_TEST(test_buffer_append_u32_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x12U, 0x34U, 0x56U, 0x78U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u32_be(UINT32_C(0x12345678)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-09
FT_TEST(test_buffer_read_u32_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x12U, 0x34U, 0x56U, 0x78U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint32_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u32_be(&value));
    FT_ASSERT_EQ(UINT32_C(0x12345678), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-04
FT_TEST(test_buffer_append_u32_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x78U, 0x56U, 0x34U, 0x12U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u32_le(UINT32_C(0x12345678)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-10
FT_TEST(test_buffer_read_u32_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x78U, 0x56U, 0x34U, 0x12U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint32_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u32_le(&value));
    FT_ASSERT_EQ(UINT32_C(0x12345678), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-05
FT_TEST(test_buffer_append_u64_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xABU, 0xCDU, 0xEFU};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u64_be(UINT64_C(0x0123456789ABCDEF)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-11
FT_TEST(test_buffer_read_u64_be_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xABU, 0xCDU, 0xEFU};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u64_be(&value));
    FT_ASSERT_EQ(UINT64_C(0x0123456789ABCDEF), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-06
FT_TEST(test_buffer_append_u64_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xEFU, 0xCDU, 0xABU, 0x89U, 0x67U, 0x45U, 0x23U, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u64_le(UINT64_C(0x0123456789ABCDEF)));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-12
FT_TEST(test_buffer_read_u64_le_literal)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xEFU, 0xCDU, 0xABU, 0x89U, 0x67U, 0x45U, 0x23U, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_u64_le(&value));
    FT_ASSERT_EQ(UINT64_C(0x0123456789ABCDEF), value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-13
FT_TEST(test_buffer_append_varuint64_zero)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varuint64(0U));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-14
FT_TEST(test_buffer_read_varuint64_zero)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(0U, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-15
FT_TEST(test_buffer_append_varuint64_maximum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varuint64(UINT64_MAX));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-16
FT_TEST(test_buffer_read_varuint64_maximum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x01U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    uint64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(UINT64_MAX, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-17
FT_TEST(test_buffer_append_varint64_minimum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x7FU};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varint64(INT64_MIN));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-18
FT_TEST(test_buffer_read_varint64_minimum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x7FU};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    int64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varint64(&value));
    FT_ASSERT_EQ(INT64_MIN, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-19
FT_TEST(test_buffer_append_varint64_maximum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varint64(INT64_MAX));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-20
FT_TEST(test_buffer_read_varint64_maximum)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    int64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varint64(&value));
    FT_ASSERT_EQ(INT64_MAX, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-21
FT_TEST(test_buffer_append_varint64_positive_boundary)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xC0U, 0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varint64(64));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-22
FT_TEST(test_buffer_read_varint64_positive_boundary)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0xC0U, 0x00U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    int64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varint64(&value));
    FT_ASSERT_EQ(64, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-23
FT_TEST(test_buffer_append_varint64_sign_extension)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x40U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_varint64(-64));
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data() + 1U, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-24
FT_TEST(test_buffer_read_varint64_sign_extension)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t bytes[] = {0x40U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0xA5U));
    int64_t value = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varint64(&value));
    FT_ASSERT_EQ(-64, value);
    FT_ASSERT_EQ(sizeof(bytes) + 1U, buffer.read_position());
    FT_ASSERT_EQ(1U, buffer.remaining());
    FT_ASSERT_EQ(0xA5U, buffer.data()[buffer.read_position()]);
    return (1);
}

// BSR-25
FT_TEST(test_buffer_read_u8_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u8(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-26
FT_TEST(test_buffer_read_u16_be_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u16_be(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-27
FT_TEST(test_buffer_read_u16_le_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u16_le(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-28
FT_TEST(test_buffer_read_u32_be_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u32_be(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-29
FT_TEST(test_buffer_read_u32_le_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u32_le(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-30
FT_TEST(test_buffer_read_u64_be_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u64_be(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-31
FT_TEST(test_buffer_read_u64_le_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_u64_le(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-32
FT_TEST(test_buffer_read_varuint64_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_varuint64(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-33
FT_TEST(test_buffer_read_varint64_null_result)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("0123456789", 10U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buffer.read_varint64(ft_nullptr));
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(10U, buffer.remaining());
    return (1);
}

// BSR-34
FT_TEST(test_buffer_varuint64_lock_failure)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.read_varuint64(&value);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(5, value);
    return (1);
}

// BSR-36
FT_TEST(test_buffer_varuint64_exhausted_allocated)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    uint64_t value = 73;
    FT_ASSERT(buffer.data() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varuint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

// BSR-35
FT_TEST(test_buffer_varint64_lock_failure)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    int64_t value = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = buffer.read_varint64(&value);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.read_varint64(&value));
    FT_ASSERT_EQ(5, value);
    return (1);
}

// BSR-37
FT_TEST(test_buffer_varint64_exhausted_allocated)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    int64_t value = 73;
    FT_ASSERT(buffer.data() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.read_varint64(&value));
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(1U, buffer.read_position());
    return (1);
}

static int32_t buffer_counting_writer(ft_byte_buffer &tail, void *context) noexcept
{
    uint32_t *calls = static_cast<uint32_t *>(context);
    *calls += 1U;
    return (tail.append_u8(0xCAU));
}

// BSR-38
FT_TEST(test_buffer_sized_append_null_writer)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t *storage = buffer.data();
    const int32_t result = ft_byte_buffer_append_sized(buffer, 1U, ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(1U, buffer.size());
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    return (1);
}

// BSR-39
FT_TEST(test_buffer_sized_append_empty)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t *storage = buffer.data();
    uint32_t calls = 0U;
    const int32_t result = ft_byte_buffer_append_sized(buffer, 0U, buffer_counting_writer, &calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(1U, buffer.size());
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    return (1);
}

// BSR-40
FT_TEST(test_buffer_sized_append_lock_failure)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t *storage = buffer.data();
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t armed = test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = ft_byte_buffer_append_sized(buffer, 32U, buffer_counting_writer, &calls);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.reallocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(1U, buffer.size());
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    return (1);
}

// BSR-41
FT_TEST(test_buffer_sized_append_overflow)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(0x5AU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(1U));
    const uint8_t *storage = buffer.data();
    uint32_t calls = 0U;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t armed = test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE);
    const int32_t result = ft_byte_buffer_append_sized(buffer, FT_SYSTEM_SIZE_MAX, buffer_counting_writer, &calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.reallocation_attempts);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(1U, buffer.size());
    FT_ASSERT_EQ(1U, buffer.read_position());
    FT_ASSERT_EQ(16U, buffer.capacity());
    FT_ASSERT_EQ(0x5AU, buffer.data()[0]);
    return (1);
}
