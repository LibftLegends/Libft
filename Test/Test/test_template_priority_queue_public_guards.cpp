#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/priority_queue.hpp"

FT_TEST(test_template_priority_queue_pqu_g01u_enable_thread_safety_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g01d_enable_thread_safety_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g02u_is_thread_safe_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g02d_is_thread_safe_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g03u_lock_uninitialised)
{
    ft_priority_queue<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g03d_lock_destroyed)
{
    ft_priority_queue<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g04u_unlock_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g04d_unlock_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g05u_push_uninitialised)
{
    ft_priority_queue<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g05d_push_destroyed)
{
    ft_priority_queue<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g06u_push_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g06d_push_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g07u_pop_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g07d_pop_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g08u_erase_if_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_if([](int32_t) -> ft_bool { return (FT_TRUE); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g08d_erase_if_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_if([](int32_t) -> ft_bool { return (FT_TRUE); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g09u_update_elements_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.update_elements([](int32_t &) -> ft_bool { return (FT_FALSE); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g09d_update_elements_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.update_elements([](int32_t &) -> ft_bool { return (FT_FALSE); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g10u_top_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g10d_top_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g11u_top_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_priority_queue<int32_t> &>(owner).top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g11d_top_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_priority_queue<int32_t> &>(owner).top();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g12u_size_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g12d_size_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g13u_capacity_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g13d_capacity_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g14u_reserve_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reserve(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g14d_reserve_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reserve(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g15u_empty_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g15d_empty_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g16u_clear_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g16d_clear_destroyed)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g17u_get_error_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_g18u_get_error_str_uninitialised)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
