#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/promise.hpp"

FT_TEST(test_template_promise_value_vap_g01_set_value_destroyed)
{
    ft_promise<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_value(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g02_set_value_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_value(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g03_get_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g04_is_ready_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_ready();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g05_enable_thread_safety_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g06_is_thread_safe_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g07_lock_destroyed)
{
    ft_promise<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_value_vap_g08_unlock_destroyed)
{
    ft_promise<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}
