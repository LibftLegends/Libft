#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/future.hpp"

FT_TEST(test_template_future_value_vaf_l01_initialize_twice)
{
    ft_future<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_future_value_vaf_l03_destroy_fresh_then_initialize)
{
    ft_future<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_future_value_vaf_l07_uninitialised_source)
{
    ft_future<int32_t> owner;
    ft_future<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_future_value_vaf_l08_uninitialised_self)
{
    ft_future<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}
