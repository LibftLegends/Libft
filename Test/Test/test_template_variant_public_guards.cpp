#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/variant.hpp"

FT_TEST(test_template_variant_var_g01u_emplace_int32_t_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.emplace<int32_t>(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g01d_emplace_int32_t_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.emplace<int32_t>(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g02u_holds_alternative_int32_t_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.holds_alternative<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g02d_holds_alternative_int32_t_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.holds_alternative<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g03u_get_int32_t_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g03d_get_int32_t_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g04u_get_int32_t_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_variant<int32_t, double> &>(owner).get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g04d_get_int32_t_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_variant<int32_t, double> &>(owner).get<int32_t>();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g05u_visit_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.visit([](auto &) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g05d_visit_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.visit([](auto &) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g06u_reset_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g06d_reset_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g07u_enable_thread_safety_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g07d_enable_thread_safety_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g08u_disable_thread_safety_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g08d_disable_thread_safety_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g09u_is_thread_safe_uninitialised)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g09d_is_thread_safe_destroyed)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g10u_lock_uninitialised)
{
    ft_variant<int32_t, double> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_g10d_lock_destroyed)
{
    ft_variant<int32_t, double> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}
