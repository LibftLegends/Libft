#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Buffer/byte_buffer.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_buffer_buf_lc_04_copy_uninitialised_source)
{
    ft_byte_buffer owner;
    ft_byte_buffer source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_lc_11_rvalue_uninitialised_source)
{
    ft_byte_buffer owner;
    ft_byte_buffer source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_fnd_06l_1_move_uninitialised_source)
{
    ft_byte_buffer owner;
    ft_byte_buffer source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_lc_09_initialize_twice_with_capacity)
{
    ft_byte_buffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(8, FT_TRUE));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(4, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_buffer_buf_lc_12_fresh_default)
{
    ft_byte_buffer owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, owner.is_fixed_capacity());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(0U, owner.read_position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_u8(7));
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(7U, owner.data()[0]);
    return (1);
}
