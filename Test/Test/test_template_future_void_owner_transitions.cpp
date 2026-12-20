#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/future.hpp"

FT_TEST(test_template_future_void_vfu_l01_initialize_twice)
{
    ft_future<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_future_void_vfu_l03_destroy_fresh_then_initialize)
{
    ft_future<void> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_future_void_vfu_l07_uninitialised_source)
{
    ft_future<void> owner;
    ft_future<void> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_future_void_vfu_l08_uninitialised_self)
{
    ft_future<void> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}
