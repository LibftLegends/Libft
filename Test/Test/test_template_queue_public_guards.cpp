#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/queue.hpp"

FT_TEST(test_template_queue_que_g01_enable_thread_safety_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g02_disable_thread_safety_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g03_is_thread_safe_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g04_lock_destroyed)
{
    ft_queue<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g05_unlock_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g06_enqueue_destroyed)
{
    ft_queue<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enqueue(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g07_enqueue_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enqueue(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g08_dequeue_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dequeue();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g09_front_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g10_front_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_queue<int32_t> &>(owner).front();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g11_front_proxy_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.front_proxy();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g12_size_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g13_empty_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_queue_que_g14_clear_destroyed)
{
    ft_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}
