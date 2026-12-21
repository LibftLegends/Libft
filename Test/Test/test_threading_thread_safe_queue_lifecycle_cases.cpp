#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/concurrency.hpp"

FT_TEST(test_threading_thread_safe_queue_tq_l14_destroy_fresh)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_l15_destroy_twice)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_l17_reuse)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o01_null_output)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.try_pop(ft_nullptr));
    FT_ASSERT_EQ(1U, owner.size());
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o02_null_output)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.blocking_pop(ft_nullptr));
    FT_ASSERT_EQ(1U, owner.size());
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o03_null_output)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.blocking_pop_for(ft_nullptr, 1));
    FT_ASSERT_EQ(1U, owner.size());
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o04_null_output)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_cancellation_token token = source.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.blocking_pop(ft_nullptr, token));
    FT_ASSERT_EQ(1U, owner.size());
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o05_const_push)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t value = 7;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(value));
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.try_pop(&result));
    FT_ASSERT_EQ(7, result);
    FT_ASSERT_EQ(7, value);
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o06_pop)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    int32_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.blocking_pop_for(&result, 0));
    FT_ASSERT_EQ(7, result);
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    return (1);
}

FT_TEST(test_threading_thread_safe_queue_tq_o10_pop)
{
    ft_thread_safe_queue<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push(7));
    int32_t result = 0;
    ft_cancellation_token token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.blocking_pop(&result, token));
    FT_ASSERT_EQ(7, result);
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    return (1);
}
