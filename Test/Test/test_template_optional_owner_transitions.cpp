#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/optional.hpp"

FT_TEST(test_template_optional_opt_l01_initialize_twice)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_l02_initialize_live_with_argument)
{
    ft_optional<int32_t> owner;
    int32_t value = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_l03_initialize_live_with_rvalue)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_l04_destroy_fresh_then_initialize)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_optional_opt_l06_reinitialize_after_population)
{
    ft_optional<int32_t> owner;

    (void)owner.initialize(7);
    FT_ASSERT_EQ(FT_TRUE, owner.has_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.has_value());
    return (1);
}

FT_TEST(test_template_optional_opt_l17_uninitialised_source)
{
    ft_optional<int32_t> owner;
    ft_optional<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_optional_opt_l18_uninitialised_self)
{
    ft_optional<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}
