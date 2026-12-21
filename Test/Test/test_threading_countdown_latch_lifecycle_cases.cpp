#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/concurrency.hpp"

FT_TEST(test_threading_countdown_latch_cl_l13_reuse)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.count_down());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3));
    FT_ASSERT_EQ(3U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o01_wait)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.wait());
    FT_ASSERT_EQ(0U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o02_count_down)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.count_down());
    FT_ASSERT_EQ(1U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o03_count_down)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.count_down());
    FT_ASSERT_EQ(0U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o04_wait_for)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.wait_for(0));
    FT_ASSERT_EQ(0U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o05_wait)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0));
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_cancellation_token token = source.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.wait(token));
    FT_ASSERT_EQ(0U, owner.get_count());
    return (1);
}

FT_TEST(test_threading_countdown_latch_cl_o08_invalid_token)
{
    ft_countdown_latch owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0));
    ft_cancellation_token token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.wait(token));
    return (1);
}
