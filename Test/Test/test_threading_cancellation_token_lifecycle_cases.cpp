#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/cancellation.hpp"

FT_TEST(test_threading_cancellation_token_can_o11_default_validity)
{
    ft_cancellation_token token;
    FT_ASSERT_EQ(FT_FALSE, token.is_valid());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o12_default_cancelled)
{
    ft_cancellation_token token;
    FT_ASSERT_EQ(FT_FALSE, token.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o13_default_registration)
{
    ft_cancellation_token token;
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, token.register_callback(callback));
    FT_ASSERT_EQ(0, calls);
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o14_copy)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_token token = owner.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    ft_cancellation_token other(token);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    FT_ASSERT_EQ(FT_TRUE, other.is_valid());
    FT_ASSERT_EQ(FT_TRUE, other.is_cancellation_requested());
    FT_ASSERT_EQ(FT_TRUE, token.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o15_copy)
{
    ft_cancellation_token token;
    ft_cancellation_token other(token);
    FT_ASSERT_EQ(FT_FALSE, token.is_valid());
    FT_ASSERT_EQ(FT_FALSE, other.is_valid());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o16_move)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_token token = owner.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    ft_cancellation_token other(ft_move(token));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_FALSE, token.is_valid());
    FT_ASSERT_EQ(FT_TRUE, other.is_valid());
    FT_ASSERT_EQ(FT_TRUE, other.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o17_move)
{
    ft_cancellation_token token;
    ft_cancellation_token other(ft_move(token));
    FT_ASSERT_EQ(FT_FALSE, token.is_valid());
    FT_ASSERT_EQ(FT_FALSE, other.is_valid());
    return (1);
}

FT_TEST(test_threading_cancellation_token_can_o18_register_before_cancel)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_token token = owner.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.register_callback(callback));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1, calls);
    return (1);
}
