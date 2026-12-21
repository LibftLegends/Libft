#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/tuple.hpp"

FT_TEST(test_template_tuple_tup_g01u_get_0_)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<0>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g01d_get_0_)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<0>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g02u_get_0_)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_tuple<int32_t, double> &>(owner).get<0>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g02d_get_0_)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_tuple<int32_t, double> &>(owner).get<0>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g03u_get_int32_t_)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g03d_get_int32_t_)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g04u_get_int32_t_)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_tuple<int32_t, double> &>(owner).get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g04d_get_int32_t_)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_tuple<int32_t, double> &>(owner).get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g05u_reset)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g05d_reset)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g06u_enable_thread_safety)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g06d_enable_thread_safety)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g07u_is_thread_safe)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g07d_is_thread_safe)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g08u_lock)
{
    ft_tuple<int32_t, double> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g08d_lock)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g09u_unlock)
{
    ft_tuple<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_g09d_unlock)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_l01_initialize_twice)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_l13_move_source)
{
    ft_tuple<int32_t, double> owner;
    ft_tuple<int32_t, double> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_tuple_tup_l02_initialize_after_reset)
{
    ft_tuple<int32_t, double> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.reset();

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}
