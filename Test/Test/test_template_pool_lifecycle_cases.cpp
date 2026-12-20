#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/pool.hpp"

FT_TEST(test_template_pool_pol_g01u_resize)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(4);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g01d_resize)
{
    Pool<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(4);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g02u_acquire)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.acquire(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g02d_acquire)
{
    Pool<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.acquire(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g03u_enable_thread_safety)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g03d_enable_thread_safety)
{
    Pool<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g04u_is_thread_safe)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g04d_is_thread_safe)
{
    Pool<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g05u_lock)
{
    Pool<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g06u_get_error)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_g07u_get_error_str)
{
    Pool<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_l01_initialize_twice)
{
    Pool<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_pool_pol_l09_move_source)
{
    Pool<int32_t> owner;
    Pool<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
