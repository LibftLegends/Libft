#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "test_cancellation_probe.hpp"

FT_TEST(test_threading_cancellation_source_can_sog05_u_get_token)
{
    ft_cancellation_source owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_token();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_sog05_d_get_token)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_token();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_sog06_u_request_cancel)
{
    ft_cancellation_source owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.request_cancel();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_sog06_d_request_cancel)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.request_cancel();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_sog07_u_is_cancellation_requested)
{
    ft_cancellation_source owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_cancellation_requested();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_sog07_d_is_cancellation_requested)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_cancellation_requested();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_som_u_invalid_source)
{
    ft_cancellation_source owner;
    ft_cancellation_source source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_som_i_invalid_source)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_source source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_som_d_invalid_source)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_cancellation_source source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol01_duplicate_initialize)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol12_invalid_self)
{
    ft_cancellation_source owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol02_destroy_fresh)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol03_destroy_twice)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol06_reuse)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_token token = owner.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    FT_ASSERT_EQ(FT_FALSE, token.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol11_self_move)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_token token = owner.get_token();
    FT_ASSERT_EQ(FT_TRUE, token.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_TRUE, token.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_ol13_reuse_moved_source)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    ft_cancellation_source destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, destination.is_cancellation_requested());
    FT_ASSERT_EQ(FT_FALSE, owner.is_cancellation_requested());
    return (1);
}

FT_TEST(test_threading_cancellation_source_can_o10_cancel_twice)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1, calls);
    return (1);
}
