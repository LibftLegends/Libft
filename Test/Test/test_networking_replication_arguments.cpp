#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/networking_replication_client.hpp"
#include "../../Modules/Networking/networking_replication_retention_window.hpp"

static int32_t replication_count_calls(const ft_byte_buffer &, void *context) noexcept
{
    ++(*static_cast<uint32_t *>(context));
    return (FT_ERR_SUCCESS);
}
#include "networking_test_support.hpp"

// NET-RARG-01-U
FT_TEST(test_networking_argument_send_reliable_control_connection_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_control(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-01-D
FT_TEST(test_networking_argument_send_reliable_control_connection_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_control(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-02-U
FT_TEST(test_networking_argument_send_reliable_control_payload_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_control(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-02-D
FT_TEST(test_networking_argument_send_reliable_control_payload_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_control(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-03-U
FT_TEST(test_networking_argument_send_reliable_delta_connection_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_delta(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-03-D
FT_TEST(test_networking_argument_send_reliable_delta_connection_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_delta(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-04-U
FT_TEST(test_networking_argument_send_reliable_delta_payload_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_delta(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-04-D
FT_TEST(test_networking_argument_send_reliable_delta_payload_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_delta(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-05-U
FT_TEST(test_networking_argument_send_reliable_snapshot_connection_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_snapshot(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-05-D
FT_TEST(test_networking_argument_send_reliable_snapshot_connection_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_reliable_snapshot(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-06-U
FT_TEST(test_networking_argument_send_reliable_snapshot_payload_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_snapshot(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-06-D
FT_TEST(test_networking_argument_send_reliable_snapshot_payload_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_reliable_snapshot(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-07-U
FT_TEST(test_networking_argument_send_unreliable_sequenced_connection_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_unreliable_sequenced(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-07-D
FT_TEST(test_networking_argument_send_unreliable_sequenced_connection_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "networking_message_connection::", [&]() { (void)sender.send_unreliable_sequenced(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-08-U
FT_TEST(test_networking_argument_send_unreliable_sequenced_payload_uninitialised)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_unreliable_sequenced(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-08-D
FT_TEST(test_networking_argument_send_unreliable_sequenced_payload_destroyed)
{
    networking_test_memory_datagram_io local;
    networking_test_memory_datagram_io remote;
    networking_message_transport transport;
    networking_message_transport_config config;
    networking_message_endpoint endpoint;
    networking_message_connection connection;
    networking_replication_sender sender;
    local.connect(remote);
    remote.connect(local);
    networking_test_prepare_endpoint(endpoint);
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.initialize(config, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, transport.open_connection(endpoint, connection));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    const auto sent = local.bytes_sent();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_sender::",
        "ft_byte_buffer::", [&]() { (void)sender.send_unreliable_sequenced(connection, 2U, payload, 4U, 5U, 1U); },
        [&]() { return (local.bytes_sent() == sent); }));
    return (1);
}

// NET-RARG-09-U
FT_TEST(test_networking_argument_networking_replication_envelope_serialize_buffer_uninitialised)
{
    ft_byte_buffer buffer;
    networking_replication_envelope record;
    record.message_sequence = 19U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_envelope_serialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_envelope_serialize(record, buffer); },
        [&]() { return (record.message_sequence == 19U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-09-D
FT_TEST(test_networking_argument_networking_replication_envelope_serialize_buffer_destroyed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    networking_replication_envelope record;
    record.message_sequence = 19U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_envelope_serialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_envelope_serialize(record, buffer); },
        [&]() { return (record.message_sequence == 19U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-10-U
FT_TEST(test_networking_argument_networking_replication_envelope_deserialize_buffer_uninitialised)
{
    ft_byte_buffer buffer;
    networking_replication_envelope record;
    record.message_sequence = 19U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_envelope_deserialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_envelope_deserialize(record, buffer); },
        [&]() { return (record.message_sequence == 19U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-10-D
FT_TEST(test_networking_argument_networking_replication_envelope_deserialize_buffer_destroyed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    networking_replication_envelope record;
    record.message_sequence = 19U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_envelope_deserialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_envelope_deserialize(record, buffer); },
        [&]() { return (record.message_sequence == 19U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-11-U
FT_TEST(test_networking_argument_networking_replication_decode_message_message_uninitialised)
{
    networking_received_message message;
    networking_replication_envelope envelope;
    envelope.message_sequence = 22U;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_decode_message",
        "ft_vector::", [&]() { (void)networking_replication_decode_message(message, envelope, payload); },
        [&]() { return (envelope.message_sequence == 22U && payload.size() == 1U && payload.data()[0] == 7U); }));
    return (1);
}

// NET-RARG-11-D
FT_TEST(test_networking_argument_networking_replication_decode_message_message_destroyed)
{
    networking_received_message message;
    networking_replication_envelope envelope;
    envelope.message_sequence = 22U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_decode_message",
        "ft_vector::", [&]() { (void)networking_replication_decode_message(message, envelope, payload); },
        [&]() { return (envelope.message_sequence == 22U && payload.size() == 1U && payload.data()[0] == 7U); }));
    return (1);
}

// NET-RARG-12-U
FT_TEST(test_networking_argument_networking_replication_decode_message_destination_payload_uninitialised)
{
    networking_received_message message;
    networking_replication_envelope envelope;
    envelope.message_sequence = 22U;
    ft_byte_buffer payload;
    ft_byte_buffer encoded;
    networking_replication_envelope wire;
    wire.message_sequence = 1U;
    wire.session_id = 5U;
    wire.server_instance_id = 4U;
    wire.payload_size = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_envelope_serialize(wire, encoded));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.append(encoded.data(), encoded.size()));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_decode_message",
        "ft_byte_buffer::", [&]() { (void)networking_replication_decode_message(message, envelope, payload); },
        [&]() { return (envelope.message_sequence == 22U); }));
    return (1);
}

// NET-RARG-12-D
FT_TEST(test_networking_argument_networking_replication_decode_message_destination_payload_destroyed)
{
    networking_received_message message;
    networking_replication_envelope envelope;
    envelope.message_sequence = 22U;
    ft_byte_buffer payload;
    ft_byte_buffer encoded;
    networking_replication_envelope wire;
    wire.message_sequence = 1U;
    wire.session_id = 5U;
    wire.server_instance_id = 4U;
    wire.payload_size = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_envelope_serialize(wire, encoded));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.append(encoded.data(), encoded.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_decode_message",
        "ft_byte_buffer::", [&]() { (void)networking_replication_decode_message(message, envelope, payload); },
        [&]() { return (envelope.message_sequence == 22U); }));
    return (1);
}

// NET-RARG-13-U
FT_TEST(test_networking_argument_networking_replication_hash_payload_payload_uninitialised)
{
    ft_byte_buffer payload;
    uint8_t digest[32] = {};
    uint8_t prior[32] = {};
    std::memset(digest, 91, sizeof(digest));
    std::memcpy(prior, digest, sizeof(prior));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_hash_payload",
        "ft_byte_buffer::", [&]() { (void)networking_replication_hash_payload(payload, digest); },
        [&]() { return (std::memcmp(prior, digest, sizeof(digest)) == 0); }));
    return (1);
}

// NET-RARG-13-D
FT_TEST(test_networking_argument_networking_replication_hash_payload_payload_destroyed)
{
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    uint8_t digest[32] = {};
    uint8_t prior[32] = {};
    std::memset(digest, 91, sizeof(digest));
    std::memcpy(prior, digest, sizeof(prior));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_hash_payload",
        "ft_byte_buffer::", [&]() { (void)networking_replication_hash_payload(payload, digest); },
        [&]() { return (std::memcmp(prior, digest, sizeof(digest)) == 0); }));
    return (1);
}

// NET-RARG-14-U
FT_TEST(test_networking_argument_networking_replication_peer_cursor_serialize_buffer_uninitialised)
{
    ft_byte_buffer buffer;
    networking_replication_peer_cursor record;
    record.subscription_id = 17U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_peer_cursor_serialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_peer_cursor_serialize(record, buffer); },
        [&]() { return (record.subscription_id == 17U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-14-D
FT_TEST(test_networking_argument_networking_replication_peer_cursor_serialize_buffer_destroyed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    networking_replication_peer_cursor record;
    record.subscription_id = 17U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_peer_cursor_serialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_peer_cursor_serialize(record, buffer); },
        [&]() { return (record.subscription_id == 17U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-15-U
FT_TEST(test_networking_argument_networking_replication_peer_cursor_deserialize_buffer_uninitialised)
{
    ft_byte_buffer buffer;
    networking_replication_peer_cursor record;
    record.subscription_id = 17U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_peer_cursor_deserialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_peer_cursor_deserialize(record, buffer); },
        [&]() { return (record.subscription_id == 17U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-15-D
FT_TEST(test_networking_argument_networking_replication_peer_cursor_deserialize_buffer_destroyed)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    networking_replication_peer_cursor record;
    record.subscription_id = 17U;
    record.server_instance_id = 4U;
    record.session_id = 5U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_peer_cursor_deserialize",
        "ft_byte_buffer::", [&]() { (void)networking_replication_peer_cursor_deserialize(record, buffer); },
        [&]() { return (record.subscription_id == 17U && record.server_instance_id == 4U && record.session_id == 5U); }));
    return (1);
}

// NET-RARG-16-U
FT_TEST(test_networking_argument_apply_snapshot_payload_uninitialised)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_snapshot",
        "ft_byte_buffer::", [&]() { (void)client.apply_snapshot(11U, 21U, 2U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}

// NET-RARG-16-D
FT_TEST(test_networking_argument_apply_snapshot_payload_destroyed)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_snapshot",
        "ft_byte_buffer::", [&]() { (void)client.apply_snapshot(11U, 21U, 2U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}

// NET-RARG-17-U
FT_TEST(test_networking_argument_apply_block_delta_payload_uninitialised)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_block_delta",
        "ft_byte_buffer::", [&]() { (void)client.apply_block_delta(10U, 11U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}

// NET-RARG-17-D
FT_TEST(test_networking_argument_apply_block_delta_payload_destroyed)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_block_delta",
        "ft_byte_buffer::", [&]() { (void)client.apply_block_delta(10U, 11U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}

// NET-RARG-18-U
FT_TEST(test_networking_argument_apply_light_delta_payload_uninitialised)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_light_delta",
        "ft_byte_buffer::", [&]() { (void)client.apply_light_delta(20U, 21U, 10U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}

// NET-RARG-18-D
FT_TEST(test_networking_argument_apply_light_delta_payload_destroyed)
{
    networking_replication_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, seed, 1U));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_light_delta",
        "ft_byte_buffer::", [&]() { (void)client.apply_light_delta(20U, 21U, 10U, payload, 1U); },
        [&]() { return (calls == 1U && client._revision_tracker._block_revision == 10U
            && client._revision_tracker._light_revision == 20U
            && client._revision_tracker._snapshot_generation == 1U
            && client._apply_budget.messages_used == 1U); }));
    return (1);
}
