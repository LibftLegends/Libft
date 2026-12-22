#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/iterator.hpp"

FT_TEST(test_template_iterator_itr_g01u_increment)
{
    Iterator<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)++owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g01d_increment)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)++owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g02u_compare_left)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner != peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g02d_compare_left)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner != peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g03u_compare_right)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer != owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g03d_compare_right)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer != owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g04u_dereference)
{
    Iterator<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)*owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g04d_dereference)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)*owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g05u_arrow)
{
    Iterator<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g05d_arrow)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g06u_enable_thread_safety)
{
    Iterator<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g06d_enable_thread_safety)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g07u_lock)
{
    Iterator<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_g07d_lock)
{
    Iterator<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_l01_initialize_twice)
{
    Iterator<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_l02_initialize_live_with_argument)
{
    Iterator<int32_t> owner;
    int32_t value = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(&value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_iterator_itr_l03_destroy_fresh_then_initialize)
{
    Iterator<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_iterator_itr_l10_uninitialised_source)
{
    Iterator<int32_t> owner;
    Iterator<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
