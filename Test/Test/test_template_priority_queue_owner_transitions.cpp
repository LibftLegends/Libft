#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/priority_queue.hpp"

FT_TEST(test_template_priority_queue_pqu_l01_initialize_twice)
{
    ft_priority_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_l02_destroy_fresh_then_initialize)
{
    ft_priority_queue<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_l04_reinitialize_after_population)
{
    ft_priority_queue<int32_t> owner(4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.push(7);
    FT_ASSERT_EQ(FT_FALSE, owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    FT_ASSERT_EQ(4U, owner.capacity());
    return (1);
}

FT_TEST(test_template_priority_queue_pqu_l13_uninitialised_source)
{
    ft_priority_queue<int32_t> owner;
    ft_priority_queue<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
