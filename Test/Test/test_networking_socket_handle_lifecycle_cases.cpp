#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Networking/socket_handle.hpp"

FT_TEST(test_networking_socket_handle_net_src_41_uninitialised_source)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_handle_net_src_42_uninitialised_source)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_handle_net_src_43_propagate_destroyed)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_handle_net_src_44_uninitialised_source)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_handle_net_src_45_propagate_destroyed)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_02_u_close)
{
    ft_socket_handle owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_02_d_close)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_03_u_is_valid)
{
    ft_socket_handle owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_valid();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_03_d_is_valid)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_valid();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_04_u_get)
{
    ft_socket_handle owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_handle_net_fd_04_d_get)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get();
        return ;
    }));
    return (1);
}
