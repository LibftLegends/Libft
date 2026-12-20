#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/variant.hpp"

FT_TEST(test_template_variant_var_l01_initialize_twice)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_l02_initialize_live_with_argument)
{
    ft_variant<int32_t, double> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_l03_destroy_fresh_then_initialize)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_variant_var_l05_reinitialize_after_population)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.emplace<int32_t>(7);
    FT_ASSERT_EQ(FT_TRUE, owner.holds_alternative<int32_t>());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.holds_alternative<int32_t>());
    return (1);
}

FT_TEST(test_template_variant_var_l16_uninitialised_source)
{
    ft_variant<int32_t, double> owner;
    ft_variant<int32_t, double> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_variant_var_l17_uninitialised_self)
{
    ft_variant<int32_t, double> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}
