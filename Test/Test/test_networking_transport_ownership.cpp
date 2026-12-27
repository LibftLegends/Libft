#include "test_networking_transport_fixture.hpp"
#include "test_networking_web_loopback.hpp"

// NET-LX01
FT_TEST(test_networking_owner_lx1_cleanup_t)
{
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-LX02
FT_TEST(test_networking_owner_lx2_cleanup_t)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX03
FT_TEST(test_networking_owner_lx3_cleanup_c)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-LX04
FT_TEST(test_networking_owner_lx4_cleanup_c)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX05
FT_TEST(test_networking_owner_lx5_cleanup_h)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-LX06
FT_TEST(test_networking_owner_lx6_cleanup_h)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX07
FT_TEST(test_networking_owner_lx7_cleanup_s)
{
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-LX08
FT_TEST(test_networking_owner_lx8_cleanup_s)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT(owner.test_secret_state_is_wiped());
    return (1);
}

// NET-LX09
FT_TEST(test_networking_owner_lx9_cleanup_u)
{
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-LX10
FT_TEST(test_networking_owner_lx10_cleanup_u)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX11
FT_TEST(test_networking_owner_lx11_cleanup_m)
{
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX12
FT_TEST(test_networking_owner_lx12_cleanup_m)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX27
FT_TEST(test_networking_owner_lx27_source_state_m)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    networking_simulated_datagram_io source;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 73U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_script_action(1U,
        networking_simulator_script_action::SCRIPT_DELAY, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &test_octet, 1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_simulated_datagram_io::move",
        "networking_simulated_datagram_io::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED && transport_state_probe::underlying(owner) == &io && transport_state_probe::pending(owner) == 1U); }));
    return (1);
}

// NET-LX28
FT_TEST(test_networking_owner_lx28_source_state_m)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_simulated_datagram_io target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX36
FT_TEST(test_networking_owner_lx36_source_state_t)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_transport source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_transport::move",
        "networking_message_transport::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-LX37
FT_TEST(test_networking_owner_lx37_source_state_c)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    networking_message_connection source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_message_connection::move",
        "networking_message_connection::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-LX38
FT_TEST(test_networking_owner_lx38_source_state_h)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    networking_handshake source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::move",
        "networking_handshake::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-LX39
FT_TEST(test_networking_owner_lx39_source_state_s)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    networking_secure_channel source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::move",
        "networking_secure_channel::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-LX40
FT_TEST(test_networking_owner_lx40_source_state_u)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    networking_udp_datagram_io source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_udp_datagram_io::move",
        "networking_udp_datagram_io::move", [&]() { (void)owner.move(source); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-LX41
FT_TEST(test_networking_owner_lx41_source_state_t)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_transport target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX42
FT_TEST(test_networking_owner_lx42_source_state_c)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_message_connection target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX43
FT_TEST(test_networking_owner_lx43_source_state_h)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_handshake target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX44
FT_TEST(test_networking_owner_lx44_source_state_s)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_secure_channel target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX45
FT_TEST(test_networking_owner_lx45_source_state_u)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_udp_datagram_io target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    return (1);
}

// NET-LX13
FT_TEST(test_networking_owner_lx13_hello_exchange)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(owner));
    networking_handshake peer;
    ft_vector<uint8_t> local;
    ft_vector<uint8_t> remote;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 29U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remote.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_local_hello(local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(remote));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_peer_hello(remote.begin(), remote.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.accept_peer_hello(local.begin(), local.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.derive_keys());
    FT_ASSERT_EQ(29U, owner.get_peer_connection_id());
    uint8_t finished[32] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.create_finished(finished));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.verify_finished(finished));
    return (1);
}

// NET-LX17
FT_TEST(test_networking_owner_lx17_hello_exchange)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    networking_handshake target;
    networking_handshake peer;
    ft_vector<uint8_t> local;
    ft_vector<uint8_t> remote;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 29U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remote.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_local_hello(local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(remote));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_peer_hello(remote.begin(), remote.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.accept_peer_hello(local.begin(), local.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(owner.test_secret_state_is_wiped());
    FT_ASSERT_EQ(29U, target.get_peer_connection_id());
    uint8_t finished[32] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.create_finished(finished));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.verify_finished(finished));
    return (1);
}

// NET-LX18
FT_TEST(test_networking_owner_lx18_hello_exchange)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    networking_handshake target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    networking_handshake peer;
    ft_vector<uint8_t> local;
    ft_vector<uint8_t> remote;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 29U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remote.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_local_hello(local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(remote));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_peer_hello(remote.begin(), remote.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.accept_peer_hello(local.begin(), local.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(owner.test_secret_state_is_wiped());
    FT_ASSERT_EQ(29U, target.get_peer_connection_id());
    uint8_t finished[32] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.create_finished(finished));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.verify_finished(finished));
    return (1);
}

// NET-LX33
FT_TEST(test_networking_owner_lx33_hello_exchange)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    networking_handshake &target = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    networking_handshake peer;
    ft_vector<uint8_t> local;
    ft_vector<uint8_t> remote;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 29U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, remote.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_local_hello(local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(remote));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_peer_hello(remote.begin(), remote.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.accept_peer_hello(local.begin(), local.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_keys());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.derive_keys());
    FT_ASSERT_EQ(29U, target.get_peer_connection_id());
    uint8_t finished[32] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.create_finished(finished));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.verify_finished(finished));
    return (1);
}

// NET-LX14
FT_TEST(test_networking_owner_lx14_channel_state)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(owner));
    uint8_t tag[16] = {};
    const uint8_t sample[] = {7U, 11U};
    ft_vector<uint8_t> encoded;
    ft_vector<uint8_t> decoded;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, decoded.initialize());
    FT_ASSERT(owner.seal(1U, ft_nullptr, 0U, sample, sizeof(sample), encoded, tag));
    FT_ASSERT(owner.open(1U, ft_nullptr, 0U, encoded.begin(), encoded.size(), tag, decoded));
    FT_ASSERT_EQ(sizeof(sample), decoded.size());
    FT_ASSERT_EQ(0, std::memcmp(sample, decoded.begin(), sizeof(sample)));
    return (1);
}

// NET-LX19
FT_TEST(test_networking_owner_lx19_channel_state)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    networking_secure_channel target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_key_epoch(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.commit_received_packet(7U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(owner.test_secret_state_is_wiped());
    FT_ASSERT_EQ(1U, target.get_send_key_epoch());
    FT_ASSERT_EQ(1U, target.get_receive_key_epoch());
    FT_ASSERT(target.is_replay_at_epoch(7U, 1U));
    FT_ASSERT(!target.is_replay_at_epoch(8U, 1U));
    return (1);
}

// NET-LX20
FT_TEST(test_networking_owner_lx20_channel_state)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    networking_secure_channel target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_key_epoch(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.commit_received_packet(7U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(owner.test_secret_state_is_wiped());
    FT_ASSERT_EQ(1U, target.get_send_key_epoch());
    FT_ASSERT_EQ(1U, target.get_receive_key_epoch());
    FT_ASSERT(target.is_replay_at_epoch(7U, 1U));
    FT_ASSERT(!target.is_replay_at_epoch(8U, 1U));
    return (1);
}

// NET-LX32
FT_TEST(test_networking_owner_lx32_channel_state)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    networking_secure_channel &target = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(owner));
    uint8_t tag[16] = {};
    const uint8_t sample[] = {7U, 11U};
    ft_vector<uint8_t> encoded;
    ft_vector<uint8_t> decoded;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoded.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, decoded.initialize());
    FT_ASSERT(owner.seal(1U, ft_nullptr, 0U, sample, sizeof(sample), encoded, tag));
    FT_ASSERT(owner.open(1U, ft_nullptr, 0U, encoded.begin(), encoded.size(), tag, decoded));
    FT_ASSERT_EQ(sizeof(sample), decoded.size());
    FT_ASSERT_EQ(0, std::memcmp(sample, decoded.begin(), sizeof(sample)));
    return (1);
}

// NET-LX15
FT_TEST(test_networking_owner_lx15_transport_registry)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_transport target;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection original;
    networking_message_connection restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open_connection(endpoint, original));
    const auto id = original.get_id();
    const auto generation = target._generation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(target._generation > generation);
    FT_ASSERT_EQ(1U, target._connections.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.get_connection(id, restored));
    FT_ASSERT_EQ(id, restored.get_id());
    FT_ASSERT_EQ(target._generation, transport_state_probe::generation(restored));
    FT_ASSERT(transport_state_probe::binding(restored) == &target);
    FT_ASSERT_EQ(networking_message_connection_state::CONNECTED, restored.get_state());
    return (1);
}

// NET-LX16
FT_TEST(test_networking_owner_lx16_transport_registry)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_transport target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(config, io));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection original;
    networking_message_connection restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open_connection(endpoint, original));
    const auto id = original.get_id();
    const auto generation = target._generation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT(target._generation > generation);
    FT_ASSERT_EQ(1U, target._connections.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.get_connection(id, restored));
    FT_ASSERT_EQ(id, restored.get_id());
    FT_ASSERT_EQ(target._generation, transport_state_probe::generation(restored));
    FT_ASSERT(transport_state_probe::binding(restored) == &target);
    FT_ASSERT_EQ(networking_message_connection_state::CONNECTED, restored.get_state());
    return (1);
}

// NET-LX21
FT_TEST(test_networking_owner_lx21_bound_connection)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open_connection(endpoint, source));
    const auto id = source.get_id();
    const auto generation = transport_state_probe::generation(source);
    networking_message_connection target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(id, target.get_id());
    FT_ASSERT(transport_state_probe::binding(target) == &owner);
    FT_ASSERT_EQ(generation, transport_state_probe::generation(target));
    FT_ASSERT_EQ(networking_message_connection_state::CONNECTED, target.get_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(source));
    FT_ASSERT(!transport_state_probe::binding(source));
    FT_ASSERT_EQ(0U, transport_state_probe::id(source));
    FT_ASSERT_EQ(0U, transport_state_probe::generation(source));
    return (1);
}

// NET-LX30
FT_TEST(test_networking_owner_lx30_bound_connection)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open_connection(endpoint, source));
    const auto id = source.get_id();
    const auto generation = transport_state_probe::generation(source);
    networking_message_connection target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(id, target.get_id());
    FT_ASSERT(transport_state_probe::binding(target) == &owner);
    FT_ASSERT_EQ(generation, transport_state_probe::generation(target));
    FT_ASSERT_EQ(networking_message_connection_state::CONNECTED, target.get_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(source));
    FT_ASSERT(!transport_state_probe::binding(source));
    FT_ASSERT_EQ(0U, transport_state_probe::id(source));
    FT_ASSERT_EQ(0U, transport_state_probe::generation(source));
    return (1);
}

// NET-LX35
FT_TEST(test_networking_owner_lx35_bound_connection)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_message_connection source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.open_connection(endpoint, source));
    const auto id = source.get_id();
    const auto generation = transport_state_probe::generation(source);
    networking_message_connection &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(id, target.get_id());
    FT_ASSERT(transport_state_probe::binding(target) == &owner);
    FT_ASSERT_EQ(generation, transport_state_probe::generation(target));
    FT_ASSERT_EQ(networking_message_connection_state::CONNECTED, target.get_state());
    return (1);
}

// NET-LX22
FT_TEST(test_networking_owner_lx22_udp_transfer)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    networking_udp_datagram_io target;
    const auto descriptor = transport_state_probe::descriptor(owner);
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(descriptor, transport_state_probe::descriptor(target));
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(descriptor, port));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(-1, transport_state_probe::descriptor(owner));
    return (1);
}

// NET-LX23
FT_TEST(test_networking_owner_lx23_udp_transfer)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    networking_udp_datagram_io target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    const auto descriptor = transport_state_probe::descriptor(owner);
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(descriptor, transport_state_probe::descriptor(target));
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(descriptor, port));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(-1, transport_state_probe::descriptor(owner));
    return (1);
}

// NET-LX31
FT_TEST(test_networking_owner_lx31_udp_transfer)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    networking_udp_datagram_io target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(config));
    const auto descriptor = transport_state_probe::descriptor(owner);
    FT_ASSERT(descriptor >= 0);
    const auto previous = transport_state_probe::descriptor(target);
    FT_ASSERT(previous >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(descriptor, transport_state_probe::descriptor(target));
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(descriptor, port));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT_EQ(-1, transport_state_probe::descriptor(owner));
    FT_ASSERT(!web_loopback::bound(previous, port));
    return (1);
}

// NET-LX34
FT_TEST(test_networking_owner_lx34_udp_transfer)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    networking_udp_datagram_io &target = owner;
    const auto descriptor = transport_state_probe::descriptor(owner);
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, transport_state_probe::state(target));
    FT_ASSERT_EQ(descriptor, transport_state_probe::descriptor(target));
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(descriptor, port));
    return (1);
}

// NET-LX26
FT_TEST(test_networking_owner_lx26_pending_order)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    networking_simulated_datagram_io target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    networking_test_memory_datagram_io peer;
    io.connect(peer);
    peer.connect(io);
    uint8_t first = 41U;
    uint8_t second = 59U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_script_action(1U,
        networking_simulator_script_action::SCRIPT_DELAY, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_script_action(2U,
        networking_simulator_script_action::SCRIPT_DELAY, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &first, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &second, 1U));
    FT_ASSERT_EQ(2U, transport_state_probe::pending(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(owner));
    FT_ASSERT(transport_state_probe::underlying(target) == &io);
    FT_ASSERT_EQ(2U, transport_state_probe::pending(target));
    target.advance(10U);
    uint8_t output = 0;
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_EMPTY, target.receive_datagram(endpoint, &output, 1U, &count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.receive_datagram(endpoint, &output, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(first, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.receive_datagram(endpoint, &output, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(second, output);
    FT_ASSERT_EQ(0U, transport_state_probe::pending(target));
    return (1);
}
