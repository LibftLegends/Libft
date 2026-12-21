#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/deque.hpp"

FT_TEST(test_template_deque_deq_g01u_enable_thread_safety_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g01d_enable_thread_safety_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g02u_disable_thread_safety_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g02d_disable_thread_safety_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g03u_is_thread_safe_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g03d_is_thread_safe_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g04u_lock_uninitialised)
{
    ft_deque<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g04d_lock_destroyed)
{
    ft_deque<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g05u_push_front_uninitialised)
{
    ft_deque<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_front(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g05d_push_front_destroyed)
{
    ft_deque<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_front(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g06u_push_front_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_front(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g06d_push_front_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_front(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g07u_push_back_uninitialised)
{
    ft_deque<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_back(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g07d_push_back_destroyed)
{
    ft_deque<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_back(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g08u_push_back_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_back(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g08d_push_back_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.push_back(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g09u_pop_front_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g09d_pop_front_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g10u_pop_back_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g10d_pop_back_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g11u_front_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g11d_front_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g12u_front_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_deque<int32_t> &>(owner).front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g12d_front_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_deque<int32_t> &>(owner).front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g13u_back_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g13d_back_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g14u_back_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_deque<int32_t> &>(owner).back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g14d_back_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_deque<int32_t> &>(owner).back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g15u_size_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g15d_size_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g16u_empty_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g16d_empty_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g17u_clear_uninitialised)
{
    ft_deque<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_deque_deq_g17d_clear_destroyed)
{
    ft_deque<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}
