#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/string_view.hpp"

FT_TEST(test_template_string_view_tv_g01_u_data_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g01_d_data_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g02_u_size_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g02_d_size_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g03_u_empty_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g03_d_empty_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g04_u_operator_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator[](0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g04_d_operator_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator[](0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g05_u_compare_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.compare(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g05_d_compare_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.compare(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g06_u_substr_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.substr(0, 1, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g06_d_substr_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.substr(0, 1, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g07_u_substr_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.substr(0, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g07_d_substr_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.substr(0, peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g08_u_enable_thread_safety_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g08_d_enable_thread_safety_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g09_u_is_thread_safe_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g09_d_is_thread_safe_destroyed)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g10_u_lock_uninitialised)
{
    ft_string_view<char> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g10_d_lock_destroyed)
{
    ft_string_view<char> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g11_u_get_error_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g12_u_get_error_str_uninitialised)
{
    ft_string_view<char> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g13_u_compare_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.compare(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g13_d_compare_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.compare(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g14_u_substr_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.substr(0, 1, owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g14_d_substr_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.substr(0, 1, owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g15_u_substr_uninitialised)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.substr(0, owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_string_view_tv_g15_d_substr_destroyed)
{
    ft_string_view<char> owner;
    ft_string_view<char> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.substr(0, owner);
        return ;
    }));
    return (1);
}
