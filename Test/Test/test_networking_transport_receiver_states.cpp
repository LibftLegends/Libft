#include "test_networking_transport_fixture.hpp"

// NET-LT01-U
FT_TEST(test_networking_lt01_u_listen)
{
    networking_message_transport owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::listen",
        "networking_message_transport::", [&]() { (void)owner.listen(endpoint); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT01-D
FT_TEST(test_networking_lt01_d_listen)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::listen",
        "networking_message_transport::", [&]() { (void)owner.listen(endpoint); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT02-U
FT_TEST(test_networking_lt02_u_connect)
{
    networking_message_transport owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::connect",
        "networking_message_transport::", [&]() { (void)owner.connect(endpoint, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT02-D
FT_TEST(test_networking_lt02_d_connect)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::connect",
        "networking_message_transport::", [&]() { (void)owner.connect(endpoint, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT03-U
FT_TEST(test_networking_lt03_u_open_connection)
{
    networking_message_transport owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::open_connection",
        "networking_message_transport::", [&]() { (void)owner.open_connection(endpoint, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT03-D
FT_TEST(test_networking_lt03_d_open_connection)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::open_connection",
        "networking_message_transport::", [&]() { (void)owner.open_connection(endpoint, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT04-U
FT_TEST(test_networking_lt04_u_poll)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::poll",
        "networking_message_transport::", [&]() { (void)owner.poll(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT04-D
FT_TEST(test_networking_lt04_d_poll)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::poll",
        "networking_message_transport::", [&]() { (void)owner.poll(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT05-U
FT_TEST(test_networking_lt05_u_poll)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::poll",
        "networking_message_transport::", [&]() { (void)owner.poll(1); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT05-D
FT_TEST(test_networking_lt05_d_poll)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::poll",
        "networking_message_transport::", [&]() { (void)owner.poll(1); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT06-U
FT_TEST(test_networking_lt06_u_set_event_callback)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::set_event_callback",
        "networking_message_transport::", [&]() { (void)owner.set_event_callback(ft_nullptr, ft_nullptr); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT06-D
FT_TEST(test_networking_lt06_d_set_event_callback)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::set_event_callback",
        "networking_message_transport::", [&]() { (void)owner.set_event_callback(ft_nullptr, ft_nullptr); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT07-U
FT_TEST(test_networking_lt07_u_receive_message)
{
    networking_message_transport owner;
    networking_received_message message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    message.sequence = 42U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::receive_message",
        "networking_message_transport::", [&]() { (void)owner.receive_message(message); },
        [&]() { return (message.sequence == 42U); }));
    return (1);
}

// NET-LT07-D
FT_TEST(test_networking_lt07_d_receive_message)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_received_message message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    message.sequence = 42U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::receive_message",
        "networking_message_transport::", [&]() { (void)owner.receive_message(message); },
        [&]() { return (message.sequence == 42U); }));
    return (1);
}

// NET-LT08-U
FT_TEST(test_networking_lt08_u_receive_messages)
{
    networking_message_transport owner;
    networking_received_message message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    message.sequence = 42U;
    ft_size_t count = 11U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::receive_messages",
        "networking_message_transport::", [&]() { (void)owner.receive_messages(&message, 1U, count); },
        [&]() { return (message.sequence == 42U && count == 11U); }));
    return (1);
}

// NET-LT08-D
FT_TEST(test_networking_lt08_d_receive_messages)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_received_message message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    message.sequence = 42U;
    ft_size_t count = 11U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::receive_messages",
        "networking_message_transport::", [&]() { (void)owner.receive_messages(&message, 1U, count); },
        [&]() { return (message.sequence == 42U && count == 11U); }));
    return (1);
}

// NET-LT09-U
FT_TEST(test_networking_lt09_u_receive_event)
{
    networking_message_transport owner;
    networking_message_event event;
    event.connection_id = 71U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::receive_event",
        "networking_message_transport::", [&]() { (void)owner.receive_event(event); },
        [&]() { return (event.connection_id == 71U); }));
    return (1);
}

// NET-LT09-D
FT_TEST(test_networking_lt09_d_receive_event)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_event event;
    event.connection_id = 71U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::receive_event",
        "networking_message_transport::", [&]() { (void)owner.receive_event(event); },
        [&]() { return (event.connection_id == 71U); }));
    return (1);
}

// NET-LT10-U
FT_TEST(test_networking_lt10_u_start_worker)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::start_worker",
        "networking_message_transport::", [&]() { (void)owner.start_worker(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT10-D
FT_TEST(test_networking_lt10_d_start_worker)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::start_worker",
        "networking_message_transport::", [&]() { (void)owner.start_worker(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LT11-U
FT_TEST(test_networking_lt11_u_get_connection)
{
    networking_message_transport owner;
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::get_connection",
        "networking_message_transport::", [&]() { (void)owner.get_connection(1U, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT11-D
FT_TEST(test_networking_lt11_d_get_connection)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_connection handle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::get_connection",
        "networking_message_transport::", [&]() { (void)owner.get_connection(1U, handle); },
        [&]() { return (transport_state_probe::state(handle) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LT12-U
FT_TEST(test_networking_lt12_u_get_statistics)
{
    networking_message_transport owner;
    networking_message_statistics stats;
    stats.bytes_sent = 19U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::get_statistics",
        "networking_message_transport::", [&]() { (void)owner.get_statistics(1U, stats); },
        [&]() { return (stats.bytes_sent == 19U); }));
    return (1);
}

// NET-LT12-D
FT_TEST(test_networking_lt12_d_get_statistics)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_statistics stats;
    stats.bytes_sent = 19U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::get_statistics",
        "networking_message_transport::", [&]() { (void)owner.get_statistics(1U, stats); },
        [&]() { return (stats.bytes_sent == 19U); }));
    return (1);
}

// NET-LC01-U
FT_TEST(test_networking_lc01_u_send_message)
{
    networking_message_connection owner;
    networking_message_send_options options;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::send_message",
        "networking_message_connection::", [&]() { (void)owner.send_message("x", 1U, options); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC01-D
FT_TEST(test_networking_lc01_d_send_message)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_send_options options;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::send_message",
        "networking_message_connection::", [&]() { (void)owner.send_message("x", 1U, options); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC02-U
FT_TEST(test_networking_lc02_u_close)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::close",
        "networking_message_connection::", [&]() { (void)owner.close(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC02-D
FT_TEST(test_networking_lc02_d_close)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::close",
        "networking_message_connection::", [&]() { (void)owner.close(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC03-U
FT_TEST(test_networking_lc03_u_close)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::close",
        "networking_message_connection::", [&]() { (void)owner.close(networking_message_close_reason::APPLICATION, ft_nullptr); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC03-D
FT_TEST(test_networking_lc03_d_close)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::close",
        "networking_message_connection::", [&]() { (void)owner.close(networking_message_close_reason::APPLICATION, ft_nullptr); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC04-U
FT_TEST(test_networking_lc04_u_abort)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::abort",
        "networking_message_connection::", [&]() { (void)owner.abort(networking_message_close_reason::APPLICATION); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC04-D
FT_TEST(test_networking_lc04_d_abort)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::abort",
        "networking_message_connection::", [&]() { (void)owner.abort(networking_message_close_reason::APPLICATION); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC05-U
FT_TEST(test_networking_lc05_u_update_key_epoch)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::update_key_epoch",
        "networking_message_connection::", [&]() { (void)owner.update_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC05-D
FT_TEST(test_networking_lc05_d_update_key_epoch)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::update_key_epoch",
        "networking_message_connection::", [&]() { (void)owner.update_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC06-U
FT_TEST(test_networking_lc06_u_request_key_update)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::request_key_update",
        "networking_message_connection::", [&]() { (void)owner.request_key_update(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC06-D
FT_TEST(test_networking_lc06_d_request_key_update)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::request_key_update",
        "networking_message_connection::", [&]() { (void)owner.request_key_update(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC07-U
FT_TEST(test_networking_lc07_u_configure_lane)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::configure_lane",
        "networking_message_connection::", [&]() { (void)owner.configure_lane(1U, 1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC07-D
FT_TEST(test_networking_lc07_d_configure_lane)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::configure_lane",
        "networking_message_connection::", [&]() { (void)owner.configure_lane(1U, 1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC08-U
FT_TEST(test_networking_lc08_u_set_queue_limits)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::set_queue_limits",
        "networking_message_connection::", [&]() { (void)owner.set_queue_limits(1024U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC08-D
FT_TEST(test_networking_lc08_d_set_queue_limits)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::set_queue_limits",
        "networking_message_connection::", [&]() { (void)owner.set_queue_limits(1024U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC09-U
FT_TEST(test_networking_lc09_u_flush)
{
    networking_message_connection owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::flush",
        "networking_message_connection::", [&]() { (void)owner.flush(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC09-D
FT_TEST(test_networking_lc09_d_flush)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::flush",
        "networking_message_connection::", [&]() { (void)owner.flush(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LC10-U
FT_TEST(test_networking_lc10_u_get_statistics)
{
    networking_message_connection owner;
    networking_message_statistics stats;
    stats.bytes_sent = 19U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::get_statistics",
        "networking_message_connection::", [&]() { (void)owner.get_statistics(stats); },
        [&]() { return (stats.bytes_sent == 19U); }));
    return (1);
}

// NET-LC10-D
FT_TEST(test_networking_lc10_d_get_statistics)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_statistics stats;
    stats.bytes_sent = 19U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::get_statistics",
        "networking_message_connection::", [&]() { (void)owner.get_statistics(stats); },
        [&]() { return (stats.bytes_sent == 19U); }));
    return (1);
}

// NET-LC11-U
FT_TEST(test_networking_lc11_u_get_remote_identity)
{
    networking_message_connection owner;
    networking_message_peer_identity identity;
    identity.public_key[0] = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::get_remote_identity",
        "networking_message_connection::", [&]() { (void)owner.get_remote_identity(identity); },
        [&]() { return (identity.public_key[0] == 17U); }));
    return (1);
}

// NET-LC11-D
FT_TEST(test_networking_lc11_d_get_remote_identity)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_peer_identity identity;
    identity.public_key[0] = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::get_remote_identity",
        "networking_message_connection::", [&]() { (void)owner.get_remote_identity(identity); },
        [&]() { return (identity.public_key[0] == 17U); }));
    return (1);
}

// NET-LU01-U
FT_TEST(test_networking_lu01_u_send_datagram)
{
    networking_udp_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_udp_datagram_io::send_datagram",
        "networking_udp_datagram_io::", [&]() { (void)owner.send_datagram(endpoint, &test_octet, 1U); },
        [&]() { return (test_octet == 51U); }));
    return (1);
}

// NET-LU01-D
FT_TEST(test_networking_lu01_d_send_datagram)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_udp_datagram_io::send_datagram",
        "networking_udp_datagram_io::", [&]() { (void)owner.send_datagram(endpoint, &test_octet, 1U); },
        [&]() { return (test_octet == 51U); }));
    return (1);
}

// NET-LU02-U
FT_TEST(test_networking_lu02_u_receive_datagram)
{
    networking_udp_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    ft_size_t size = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_udp_datagram_io::receive_datagram",
        "networking_udp_datagram_io::", [&]() { (void)owner.receive_datagram(endpoint, &test_octet, 1U, &size); },
        [&]() { return (test_octet == 51U && size == 17U); }));
    return (1);
}

// NET-LU02-D
FT_TEST(test_networking_lu02_d_receive_datagram)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    ft_size_t size = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_udp_datagram_io::receive_datagram",
        "networking_udp_datagram_io::", [&]() { (void)owner.receive_datagram(endpoint, &test_octet, 1U, &size); },
        [&]() { return (test_octet == 51U && size == 17U); }));
    return (1);
}

// NET-LU03-U
FT_TEST(test_networking_lu03_u_wait_readable)
{
    networking_udp_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_udp_datagram_io::wait_readable",
        "networking_udp_datagram_io::", [&]() { (void)owner.wait_readable(0); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LU03-D
FT_TEST(test_networking_lu03_d_wait_readable)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_udp_datagram_io::wait_readable",
        "networking_udp_datagram_io::", [&]() { (void)owner.wait_readable(0); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LU04-U
FT_TEST(test_networking_udp_worker_descriptor_uninitialised)
{
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(-1, owner.worker_read_descriptor());
    return (1);
}

// NET-LU04-D
FT_TEST(test_networking_udp_worker_descriptor_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(-1, owner.worker_read_descriptor());
    return (1);
}

// NET-LM01-U
FT_TEST(test_networking_lm01_u_clear_script)
{
    networking_simulated_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::clear_script",
        "networking_simulated_datagram_io::", [&]() { (void)owner.clear_script(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LM01-D
FT_TEST(test_networking_lm01_d_clear_script)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_simulated_datagram_io::clear_script",
        "networking_simulated_datagram_io::", [&]() { (void)owner.clear_script(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LM02-U
FT_TEST(test_networking_lm02_u_add_script_action)
{
    networking_simulated_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::add_script_action",
        "networking_simulated_datagram_io::", [&]() { (void)owner.add_script_action(1U, networking_simulator_script_action::SCRIPT_DROP, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LM02-D
FT_TEST(test_networking_lm02_d_add_script_action)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_simulated_datagram_io::add_script_action",
        "networking_simulated_datagram_io::", [&]() { (void)owner.add_script_action(1U, networking_simulator_script_action::SCRIPT_DROP, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LM03-U
FT_TEST(test_networking_lm03_u_send_datagram)
{
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::send_datagram",
        "networking_simulated_datagram_io::", [&]() { (void)owner.send_datagram(endpoint, &test_octet, 1U); },
        [&]() { return (test_octet == 51U); }));
    return (1);
}

// NET-LM03-D
FT_TEST(test_networking_lm03_d_send_datagram)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_simulated_datagram_io::send_datagram",
        "networking_simulated_datagram_io::", [&]() { (void)owner.send_datagram(endpoint, &test_octet, 1U); },
        [&]() { return (test_octet == 51U); }));
    return (1);
}

// NET-LM04-U
FT_TEST(test_networking_lm04_u_receive_datagram)
{
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    ft_size_t size = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::receive_datagram",
        "networking_simulated_datagram_io::", [&]() { (void)owner.receive_datagram(endpoint, &test_octet, 1U, &size); },
        [&]() { return (test_octet == 51U && size == 17U); }));
    return (1);
}

// NET-LM04-D
FT_TEST(test_networking_lm04_d_receive_datagram)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 51U;
    ft_size_t size = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_simulated_datagram_io::receive_datagram",
        "networking_simulated_datagram_io::", [&]() { (void)owner.receive_datagram(endpoint, &test_octet, 1U, &size); },
        [&]() { return (test_octet == 51U && size == 17U); }));
    return (1);
}
