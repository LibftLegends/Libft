#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Networking/networking.hpp"

FT_TEST(test_networking_socket_config_net_src_11_uninitialised_source)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_config_net_src_12_uninitialised_source)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_config_net_src_13_propagate_destroyed)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_config_net_src_14_uninitialised_source)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_config_net_src_15_propagate_destroyed)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
