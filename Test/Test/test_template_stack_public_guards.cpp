#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/stack.hpp"

FT_TEST(test_template_stack_stk_g01u_enable_thread_safety_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g01d_enable_thread_safety_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g02u_is_thread_safe_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g02d_is_thread_safe_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g03u_lock_uninitialised)
{
    ft_stack<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g03d_lock_destroyed)
{
    ft_stack<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g04u_unlock_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g04d_unlock_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g05u_push_uninitialised)
{
    ft_stack<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g05d_push_destroyed)
{
    ft_stack<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g06u_push_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g06d_push_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g07u_pop_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g07d_pop_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g08u_top_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g08d_top_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g09u_top_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_stack<int32_t> &>(owner).top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g09d_top_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_stack<int32_t> &>(owner).top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g10u_size_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g10d_size_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g11u_empty_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g11d_empty_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g12u_clear_uninitialised)
{
    ft_stack<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_stack_stk_g12d_clear_destroyed)
{
    ft_stack<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}
