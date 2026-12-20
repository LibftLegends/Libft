#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/optional.hpp"

FT_TEST(test_template_optional_opt_g01u_has_value_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g01d_has_value_destroyed)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g02u_value_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g02d_value_destroyed)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g03u_value_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_optional<int32_t> &>(owner).value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g03d_value_destroyed)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_optional<int32_t> &>(owner).value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g04u_reset_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g04d_reset_destroyed)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g12u_get_error_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_g13u_get_error_str_uninitialised)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
