#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/circular_buffer.hpp"

FT_TEST(test_template_circular_buffer_cbuf_g01u_push_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g01d_push_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g02u_push_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g02d_push_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g03u_pop_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g03d_pop_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g04u_is_full_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_full();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g04d_is_full_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_full();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g05u_is_empty_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g05d_is_empty_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g06u_size_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g06d_size_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g07u_capacity_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g07d_capacity_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g08u_enable_thread_safety_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g08d_enable_thread_safety_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g09u_is_thread_safe_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g09d_is_thread_safe_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g10u_lock_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g10d_lock_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g11u_clear_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g11d_clear_destroyed)
{
    ft_circular_buffer<int32_t> owner(4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g12u_get_error_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_circular_buffer_cbuf_g13u_get_error_str_uninitialised)
{
    ft_circular_buffer<int32_t> owner(4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
