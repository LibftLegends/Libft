#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/set.hpp"

FT_TEST(test_template_set_set_g01u_enable_thread_safety_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g01d_enable_thread_safety_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g02u_is_thread_safe_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g02d_is_thread_safe_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g03u_lock_uninitialised)
{
    ft_set<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g03d_lock_destroyed)
{
    ft_set<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g04u_unlock_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g04d_unlock_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g05u_insert_uninitialised)
{
    ft_set<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.insert(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g05d_insert_destroyed)
{
    ft_set<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.insert(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g06u_insert_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.insert(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g06d_insert_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.insert(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g07u_find_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g07d_find_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g08u_find_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_set<int32_t> &>(owner).find(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g08d_find_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_set<int32_t> &>(owner).find(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g09u_remove_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g09d_remove_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g10u_size_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g10d_size_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g11u_empty_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g11d_empty_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g12u_clear_uninitialised)
{
    ft_set<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_set_set_g12d_clear_destroyed)
{
    ft_set<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}
