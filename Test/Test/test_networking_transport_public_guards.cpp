#include "test_networking_transport_fixture.hpp"

namespace
{
class local_ticket_check : public networking_message_peer_ticket_verifier
{
    public:
        ft_size_t calls = 0;

        ft_bool verify(const networking_message_peer_connect_ticket &) noexcept override
        {
            ++calls;
            return (FT_TRUE);
        }
};
}

// NET-LP01-U
FT_TEST(test_networking_lp01_u_accept)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::accept",
        "networking_message_transport::", [&]() { (void)owner.accept(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP01-D
FT_TEST(test_networking_lp01_d_accept)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::accept",
        "networking_message_transport::", [&]() { (void)owner.accept(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP02-U
FT_TEST(test_networking_lp02_u_reject)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::reject",
        "networking_message_transport::", [&]() { (void)owner.reject(1U, networking_message_close_reason::APPLICATION); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP02-D
FT_TEST(test_networking_lp02_d_reject)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::reject",
        "networking_message_transport::", [&]() { (void)owner.reject(1U, networking_message_close_reason::APPLICATION); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP03-U
FT_TEST(test_networking_lp03_u_connect_peer)
{
    networking_message_transport owner;
    networking_message_peer_connect_ticket ticket;
    ticket.peer_id = 4U;
    ticket.attempt_id = 7U;
    ticket.tie_breaker = 11U;
    ticket.expires_at = UINT64_MAX;
    ticket.signature_length = 1U;
    ticket.signature[0] = 3U;
    ticket.candidate_count = 1U;
    networking_test_prepare_endpoint(ticket.candidates[0]);
    networking_message_connection handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::connect_peer",
        "networking_message_transport::", [&]() { (void)owner.connect_peer(ticket, handle); },
        [&]() { return (!transport_state_probe::binding(handle) && transport_state_probe::id(handle) == 0U); }));
    return (1);
}

// NET-LP03-D
FT_TEST(test_networking_lp03_d_connect_peer)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_peer_connect_ticket ticket;
    ticket.peer_id = 4U;
    ticket.attempt_id = 7U;
    ticket.tie_breaker = 11U;
    ticket.expires_at = UINT64_MAX;
    ticket.signature_length = 1U;
    ticket.signature[0] = 3U;
    ticket.candidate_count = 1U;
    networking_test_prepare_endpoint(ticket.candidates[0]);
    networking_message_connection handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::connect_peer",
        "networking_message_transport::", [&]() { (void)owner.connect_peer(ticket, handle); },
        [&]() { return (!transport_state_probe::binding(handle) && transport_state_probe::id(handle) == 0U); }));
    return (1);
}

// NET-LP04-U
FT_TEST(test_networking_lp04_u_connect_peer)
{
    networking_message_transport owner;
    networking_message_peer_connect_ticket ticket;
    ticket.peer_id = 4U;
    ticket.attempt_id = 7U;
    ticket.tie_breaker = 11U;
    ticket.expires_at = UINT64_MAX;
    ticket.signature_length = 1U;
    ticket.signature[0] = 3U;
    ticket.candidate_count = 1U;
    networking_test_prepare_endpoint(ticket.candidates[0]);
    networking_message_connection handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    local_ticket_check verifier;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::connect_peer",
        "networking_message_transport::", [&]() { (void)owner.connect_peer(ticket, verifier, handle); },
        [&]() { return (!transport_state_probe::binding(handle) && transport_state_probe::id(handle) == 0U && verifier.calls == 0U); }));
    return (1);
}

// NET-LP04-D
FT_TEST(test_networking_lp04_d_connect_peer)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_peer_connect_ticket ticket;
    ticket.peer_id = 4U;
    ticket.attempt_id = 7U;
    ticket.tie_breaker = 11U;
    ticket.expires_at = UINT64_MAX;
    ticket.signature_length = 1U;
    ticket.signature[0] = 3U;
    ticket.candidate_count = 1U;
    networking_test_prepare_endpoint(ticket.candidates[0]);
    networking_message_connection handle;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
    local_ticket_check verifier;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::connect_peer",
        "networking_message_transport::", [&]() { (void)owner.connect_peer(ticket, verifier, handle); },
        [&]() { return (!transport_state_probe::binding(handle) && transport_state_probe::id(handle) == 0U && verifier.calls == 0U); }));
    return (1);
}

// NET-LP05-U
FT_TEST(test_networking_lp05_u_dispatch_callbacks)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::dispatch_callbacks",
        "networking_message_transport::", [&]() { (void)owner.dispatch_callbacks(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP05-D
FT_TEST(test_networking_lp05_d_dispatch_callbacks)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::dispatch_callbacks",
        "networking_message_transport::", [&]() { (void)owner.dispatch_callbacks(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP06-U
FT_TEST(test_networking_lp06_u_export_observability)
{
    networking_message_transport owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::export_observability",
        "networking_message_transport::", [&]() { (void)owner.export_observability(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP06-D
FT_TEST(test_networking_lp06_d_export_observability)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_transport::export_observability",
        "networking_message_transport::", [&]() { (void)owner.export_observability(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP07-U
FT_TEST(test_networking_binding_7_uninitialised)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_connection connection;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::bind",
        "networking_message_transport::", [&]() { connection.bind(&owner, 1U); },
        [&]() { return (!transport_state_probe::binding(connection) && transport_state_probe::id(connection) == 0U); }));
    return (1);
}

// NET-LP07-D
FT_TEST(test_networking_binding_7_destroyed)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_connection connection;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::bind",
        "networking_message_transport::", [&]() { connection.bind(&owner, 1U); },
        [&]() { return (!transport_state_probe::binding(connection) && transport_state_probe::id(connection) == 0U); }));
    return (1);
}

// NET-LP08-U
FT_TEST(test_networking_binding_8_uninitialised)
{
    networking_message_transport owner;
    networking_message_connection connection;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::bind",
        "networking_message_transport::", [&]() { connection.bind(&owner, 1U); },
        [&]() { return (!transport_state_probe::binding(connection) && transport_state_probe::id(connection) == 0U); }));
    return (1);
}

// NET-LP08-D
FT_TEST(test_networking_binding_8_destroyed)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_connection connection;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, connection.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_message_connection::bind",
        "networking_message_transport::", [&]() { connection.bind(&owner, 1U); },
        [&]() { return (!transport_state_probe::binding(connection) && transport_state_probe::id(connection) == 0U); }));
    return (1);
}

// NET-LP09-U
FT_TEST(test_networking_udp_adapter_config_uninitialised)
{
    SocketConfig config;
    networking_udp_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_udp_datagram_io::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LP09-D
FT_TEST(test_networking_udp_adapter_config_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    networking_udp_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_udp_datagram_io::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-LP10-U
FT_TEST(test_networking_lp10_u_advance)
{
    networking_simulated_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::advance",
        "networking_simulated_datagram_io::", [&]() { owner.advance(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP10-D
FT_TEST(test_networking_lp10_d_advance)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_simulated_datagram_io::advance",
        "networking_simulated_datagram_io::", [&]() { owner.advance(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LP11
FT_TEST(test_networking_lp11_initialize)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_secure_channel::initialize",
        "networking_secure_channel::", [&]() { (void)owner.initialize(key, sizeof(key), iv, sizeof(iv)); },
        [&]() { return (FT_TRUE); }));
    return (1);
}
