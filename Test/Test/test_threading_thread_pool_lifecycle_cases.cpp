#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/thread_pool.hpp"

FT_TEST(test_threading_thread_pool_tp_g14c_get_error_str)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g14d_get_error)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g15_move)
{
    ft_thread_pool owner(1, 4);
    ft_thread_pool source(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g17a_submit)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.submit([]() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g17b_submit)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.submit([]() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g20a_wait)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.wait();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g20b_wait)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.wait();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g21a_enable_thread_safety)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g21b_enable_thread_safety)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g22a_disable_thread_safety)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g22b_disable_thread_safety)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g23a_is_thread_safe)
{
    ft_thread_pool owner(1, 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g23b_is_thread_safe)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g24a_lock)
{
    ft_thread_pool owner(1, 4);
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g24b_lock)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g25a_unlock)
{
    ft_thread_pool owner(1, 4);
    owner.unlock(FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_threading_thread_pool_tp_g25b_unlock)
{
    ft_thread_pool owner(1, 4);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    owner.unlock(FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}
