#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "test_cancellation_probe.hpp"

FT_TEST(test_threading_cancellation_state_can_stg01_u_register_callback)
{
    ft_cancellation_state owner;
    ft_function<void()> valid_callback([]() { return ; });

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_callback(valid_callback);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg01_d_register_callback)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_function<void()> valid_callback([]() { return ; });

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_callback(valid_callback);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg02_u_request_cancel)
{
    ft_cancellation_state owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.request_cancel();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg02_d_request_cancel)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.request_cancel();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg03_u_is_cancelled)
{
    ft_cancellation_state owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_cancelled();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg03_d_is_cancelled)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_cancelled();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg04_u_enable_thread_safety)
{
    ft_cancellation_state owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stg04_d_enable_thread_safety)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stm_u_invalid_source)
{
    ft_cancellation_state owner;
    ft_cancellation_state source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stm_i_invalid_source)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_cancellation_state source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_stm_d_invalid_source)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_cancellation_state source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl01_duplicate_initialize)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl11_invalid_self)
{
    ft_cancellation_state owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl02_destroy_fresh)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl03_destroy_twice)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl06_reuse)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_cancelled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(2, calls);
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl12_enable_twice)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_TRUE, owner.is_cancelled());
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_sl13_disable_twice)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_TRUE, owner.is_cancelled());
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_o01_empty_callback)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<void()> empty;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_callback(empty));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_o02_empty_callback)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<void()> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_callback(empty));
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_o03_cancel_twice)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1, calls);
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_o04_callback_order)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t order = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(ft_function<void()>([&order]()
    {
        order = order * 10 + 1;
        return ;
    })));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(ft_function<void()>([&order]()
    {
        order = order * 10 + 2;
        return ;
    })));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(ft_function<void()>([&order]()
    {
        order = order * 10 + 3;
        return ;
    })));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(123, order);
    return (1);
}

FT_TEST(test_threading_cancellation_state_can_o05_cancel_empty)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_TRUE, owner.is_cancelled());
    return (1);
}
