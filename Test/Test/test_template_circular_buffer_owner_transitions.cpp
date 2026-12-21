#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/circular_buffer.hpp"

FT_TEST(test_template_circular_buffer_cbuf_l01_initialize_twice)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_l02_destroy_fresh_then_initialize)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_l04_reinitialize_after_population)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(7);
    FT_ASSERT_EQ(FT_FALSE, owner.is_empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.is_empty());
    FT_ASSERT_EQ(4U, owner.capacity());
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_l13_uninitialised_source)
{
    ft_circular_buffer<int32_t> owner(4);
    ft_circular_buffer<int32_t> source(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
