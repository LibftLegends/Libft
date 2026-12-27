#include "test_networking_web_loopback.hpp"

// NW-STATE-WSC-T01
FT_TEST(test_networking_wsc_copy_fresh_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::initialize",
        "ft_websocket_client::move", [&]() { (void)target.initialize(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSC-T02
FT_TEST(test_networking_wsc_rvalue_fresh_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::initialize",
        "ft_websocket_client::move", [&]() { (void)target.initialize(ft_move(source)); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSC-T03
FT_TEST(test_networking_wsc_move_fresh_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::initialize",
        "ft_websocket_client::move", [&]() { (void)target.move(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSC-T04
FT_TEST(test_networking_wsc_copy_destroyed_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T05
FT_TEST(test_networking_wsc_copy_destroyed_to_d)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T06
FT_TEST(test_networking_wsc_copy_destroyed_to_i)
{
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T07
FT_TEST(test_networking_wsc_rvalue_destroyed_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T08
FT_TEST(test_networking_wsc_rvalue_destroyed_to_d)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T09
FT_TEST(test_networking_wsc_rvalue_destroyed_to_i)
{
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T10
FT_TEST(test_networking_wsc_move_destroyed_to_u)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T11
FT_TEST(test_networking_wsc_move_destroyed_to_d)
{
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T12
FT_TEST(test_networking_wsc_move_destroyed_to_i)
{
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    return (1);
}

// NW-STATE-WSC-T13
FT_TEST(test_networking_wsc_copy_self)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T14
FT_TEST(test_networking_wsc_rvalue_self)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T15
FT_TEST(test_networking_wsc_move_self)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T16
FT_TEST(test_networking_wsc_copy_active_to_u)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T17
FT_TEST(test_networking_wsc_copy_active_to_d)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T18
FT_TEST(test_networking_wsc_copy_active_to_i)
{
    web_loopback source_link;
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, source._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T19
FT_TEST(test_networking_wsc_rvalue_active_to_u)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T20
FT_TEST(test_networking_wsc_rvalue_active_to_d)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T21
FT_TEST(test_networking_wsc_rvalue_active_to_i)
{
    web_loopback source_link;
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T22
FT_TEST(test_networking_wsc_move_active_to_u)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T23
FT_TEST(test_networking_wsc_move_active_to_d)
{
    web_loopback source_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSC-T24
FT_TEST(test_networking_wsc_move_active_to_i)
{
    web_loopback source_link;
    web_loopback target_link;
    ft_websocket_client source;
    ft_websocket_client target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source_link.attach(source));
    const int32_t original = source._socket._socket_fd;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT(target_link.attach(target));
    const int32_t previous = target._socket._socket_fd;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._socket._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket._socket_fd);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(1, nw_send(original, "x", 1U, 0));
    return (1);
}

// NW-STATE-WSS-T01
FT_TEST(test_networking_wss_copy_fresh_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::initialize",
        "ft_websocket_server::move", [&]() { (void)target.initialize(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSS-T02
FT_TEST(test_networking_wss_rvalue_fresh_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::initialize",
        "ft_websocket_server::move", [&]() { (void)target.initialize(ft_move(source)); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSS-T03
FT_TEST(test_networking_wss_move_fresh_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::initialize",
        "ft_websocket_server::move", [&]() { (void)target.move(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSS-T04
FT_TEST(test_networking_wss_copy_destroyed_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T05
FT_TEST(test_networking_wss_copy_destroyed_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T06
FT_TEST(test_networking_wss_copy_destroyed_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T07
FT_TEST(test_networking_wss_rvalue_destroyed_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T08
FT_TEST(test_networking_wss_rvalue_destroyed_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T09
FT_TEST(test_networking_wss_rvalue_destroyed_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T10
FT_TEST(test_networking_wss_move_destroyed_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T11
FT_TEST(test_networking_wss_move_destroyed_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T12
FT_TEST(test_networking_wss_move_destroyed_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    return (1);
}

// NW-STATE-WSS-T13
FT_TEST(test_networking_wss_copy_self)
{
    ft_websocket_server source;
    ft_websocket_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T14
FT_TEST(test_networking_wss_rvalue_self)
{
    ft_websocket_server source;
    ft_websocket_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T15
FT_TEST(test_networking_wss_move_self)
{
    ft_websocket_server source;
    ft_websocket_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T16
FT_TEST(test_networking_wss_copy_active_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T17
FT_TEST(test_networking_wss_copy_active_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T18
FT_TEST(test_networking_wss_copy_active_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket == ft_nullptr);
    FT_ASSERT(source._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, source._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T19
FT_TEST(test_networking_wss_rvalue_active_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T20
FT_TEST(test_networking_wss_rvalue_active_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T21
FT_TEST(test_networking_wss_rvalue_active_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T22
FT_TEST(test_networking_wss_move_active_to_u)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T23
FT_TEST(test_networking_wss_move_active_to_d)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-WSS-T24
FT_TEST(test_networking_wss_move_active_to_i)
{
    ft_websocket_server source;
    ft_websocket_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(source._server_socket != ft_nullptr);
    const int32_t original = source._server_socket->get_file_descriptor();
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(target._server_socket != ft_nullptr);
    const int32_t previous = target._server_socket->get_file_descriptor();
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket == ft_nullptr);
    FT_ASSERT(target._server_socket != ft_nullptr);
    FT_ASSERT_EQ(original, target._server_socket->get_file_descriptor());
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T01
FT_TEST(test_networking_http_copy_fresh_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_server::initialize",
        "ft_http_server::move", [&]() { (void)target.initialize(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-HTTP-T02
FT_TEST(test_networking_http_rvalue_fresh_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_server::initialize",
        "ft_http_server::move", [&]() { (void)target.initialize(ft_move(source)); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-HTTP-T03
FT_TEST(test_networking_http_move_fresh_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_server::initialize",
        "ft_http_server::move", [&]() { (void)target.move(source); },
        [&]() { return (target._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-HTTP-T04
FT_TEST(test_networking_http_copy_destroyed_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T05
FT_TEST(test_networking_http_copy_destroyed_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T06
FT_TEST(test_networking_http_copy_destroyed_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T07
FT_TEST(test_networking_http_rvalue_destroyed_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T08
FT_TEST(test_networking_http_rvalue_destroyed_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T09
FT_TEST(test_networking_http_rvalue_destroyed_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T10
FT_TEST(test_networking_http_move_destroyed_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T11
FT_TEST(test_networking_http_move_destroyed_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T12
FT_TEST(test_networking_http_move_destroyed_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-STATE-HTTP-T13
FT_TEST(test_networking_http_copy_self)
{
    ft_http_server source;
    ft_http_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T14
FT_TEST(test_networking_http_rvalue_self)
{
    ft_http_server source;
    ft_http_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T15
FT_TEST(test_networking_http_move_self)
{
    ft_http_server source;
    ft_http_server &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T16
FT_TEST(test_networking_http_copy_active_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T17
FT_TEST(test_networking_http_copy_active_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T18
FT_TEST(test_networking_http_copy_active_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, source._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T19
FT_TEST(test_networking_http_rvalue_active_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T20
FT_TEST(test_networking_http_rvalue_active_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T21
FT_TEST(test_networking_http_rvalue_active_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T22
FT_TEST(test_networking_http_move_active_to_u)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T23
FT_TEST(test_networking_http_move_active_to_d)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}

// NW-STATE-HTTP-T24
FT_TEST(test_networking_http_move_active_to_i)
{
    ft_http_server source;
    ft_http_server target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t original = source._server_socket._socket_file_descriptor;
    uint16_t original_port = 0;
    FT_ASSERT(web_loopback::bound(original, original_port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    const int32_t previous = target._server_socket._socket_file_descriptor;
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    uint16_t discarded = 0;
    FT_ASSERT(!web_loopback::bound(previous, discarded));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._server_socket._socket_file_descriptor);
    uint16_t active_port = 0;
    FT_ASSERT(web_loopback::bound(original, active_port));
    FT_ASSERT_EQ(original_port, active_port);
    FT_ASSERT_EQ(0, nw_listen(original, 2));
    return (1);
}
