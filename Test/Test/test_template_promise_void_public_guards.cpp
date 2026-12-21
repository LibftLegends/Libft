#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/promise.hpp"

FT_TEST(test_template_promise_void_vpr_g01_set_value_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_value();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g02_get_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g03_is_ready_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_ready();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g04_enable_thread_safety_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g05_is_thread_safe_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g06_lock_destroyed)
{
    ft_promise<void> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_promise_void_vpr_g07_unlock_destroyed)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}
