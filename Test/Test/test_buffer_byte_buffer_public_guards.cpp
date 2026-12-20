#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Buffer/byte_buffer.hpp"

FT_TEST(test_buffer_buf_g01_u_reserve)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reserve(8);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g01_d_reserve)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reserve(8);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g02_u_clear)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g02_d_clear)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g03_u_set_read_position)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_read_position(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g03_d_set_read_position)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_read_position(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g04_u_consume)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g04_d_consume)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.consume(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g05_u_append_buffer)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_buffer(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g05_d_append_buffer)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_buffer(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g06_u_prepend_buffer)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.prepend_buffer(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g06_d_prepend_buffer)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.prepend_buffer(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g07_u_read)
{
    ft_byte_buffer owner;
    uint8_t output_byte = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read(&output_byte, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g07_d_read)
{
    ft_byte_buffer owner;
    uint8_t output_byte = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read(&output_byte, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g08_u_shrink_to_fit)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shrink_to_fit();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g08_d_shrink_to_fit)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shrink_to_fit();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g09_u_view)
{
    ft_byte_buffer owner;
    const uint8_t *view = ft_nullptr;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.view(0, 1, &view);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g09_d_view)
{
    ft_byte_buffer owner;
    const uint8_t *view = ft_nullptr;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.view(0, 1, &view);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g10_u_overwrite_u32_le)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.overwrite_u32_le(0, 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g10_d_overwrite_u32_le)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.overwrite_u32_le(0, 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g11_u_read_varuint64)
{
    ft_byte_buffer owner;
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_varuint64(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g11_d_read_varuint64)
{
    ft_byte_buffer owner;
    uint64_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_varuint64(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g12_u_read_varint64)
{
    ft_byte_buffer owner;
    int64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_varint64(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g12_d_read_varint64)
{
    ft_byte_buffer owner;
    int64_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_varint64(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g13_u_find)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g13_d_find)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g14_u_peek)
{
    ft_byte_buffer owner;
    uint8_t output_byte = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek(0, &output_byte, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g14_d_peek)
{
    ft_byte_buffer owner;
    uint8_t output_byte = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek(0, &output_byte, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g15_u_skip)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.skip(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g15_d_skip)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.skip(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g16_u_slice)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.slice(0, 1, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g16_d_slice)
{
    ft_byte_buffer owner;
    ft_byte_buffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.slice(0, 1, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g17_u_data)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g17_d_data)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g18_u_size)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g18_d_size)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g19_u_capacity)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g19_d_capacity)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g20_u_read_position)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_position();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g20_d_read_position)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_position();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g21_u_remaining)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remaining();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g21_d_remaining)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remaining();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g22_u_is_fixed_capacity)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_fixed_capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g22_d_is_fixed_capacity)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_fixed_capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g23_u_enable_thread_safety)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g23_d_enable_thread_safety)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g24_u_is_thread_safe)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g24_d_is_thread_safe)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g25_u_ft_byte_buffer_append_sized)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)ft_byte_buffer_append_sized(owner, 1, [](ft_byte_buffer &tail, void *) noexcept
        {
            return (tail.append_u8(1));
        }, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g25_d_ft_byte_buffer_append_sized)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)ft_byte_buffer_append_sized(owner, 1, [](ft_byte_buffer &tail, void *) noexcept
        {
            return (tail.append_u8(1));
        }, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g28_u_reset_read_position)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_read_position();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g28_d_reset_read_position)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reset_read_position();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g29_u_append_u8)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u8(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g29_d_append_u8)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u8(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g30_u_append_u16_be)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u16_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g30_d_append_u16_be)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u16_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g31_u_append_u16_le)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u16_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g31_d_append_u16_le)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u16_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g32_u_append_u32_be)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u32_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g32_d_append_u32_be)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u32_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g33_u_append_u32_le)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u32_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g33_d_append_u32_le)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u32_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g34_u_append_u64_be)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u64_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g34_d_append_u64_be)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u64_be(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g35_u_append_u64_le)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u64_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g35_d_append_u64_le)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_u64_le(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g36_u_append_varuint64)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_varuint64(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g36_d_append_varuint64)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_varuint64(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g37_u_append_varint64)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_varint64(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g37_d_append_varint64)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append_varint64(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g38_u_read_u8)
{
    ft_byte_buffer owner;
    uint8_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u8(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g38_d_read_u8)
{
    ft_byte_buffer owner;
    uint8_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u8(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g39_u_read_u16_be)
{
    ft_byte_buffer owner;
    uint16_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u16_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g39_d_read_u16_be)
{
    ft_byte_buffer owner;
    uint16_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u16_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g40_u_read_u16_le)
{
    ft_byte_buffer owner;
    uint16_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u16_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g40_d_read_u16_le)
{
    ft_byte_buffer owner;
    uint16_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u16_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g41_u_read_u32_be)
{
    ft_byte_buffer owner;
    uint32_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u32_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g41_d_read_u32_be)
{
    ft_byte_buffer owner;
    uint32_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u32_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g42_u_read_u32_le)
{
    ft_byte_buffer owner;
    uint32_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u32_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g42_d_read_u32_le)
{
    ft_byte_buffer owner;
    uint32_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u32_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g43_u_read_u64_be)
{
    ft_byte_buffer owner;
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u64_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g43_d_read_u64_be)
{
    ft_byte_buffer owner;
    uint64_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u64_be(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g44_u_read_u64_le)
{
    ft_byte_buffer owner;
    uint64_t result = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u64_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g44_d_read_u64_le)
{
    ft_byte_buffer owner;
    uint64_t result = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_u64_le(&result);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g26_u_get_error)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_g27_u_get_error_str)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
