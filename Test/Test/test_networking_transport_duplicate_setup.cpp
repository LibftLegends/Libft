#include "test_networking_transport_fixture.hpp"

// NET-T01
FT_TEST(test_networking_t01_initialize)
{
    networking_test_memory_datagram_io io;
    networking_message_transport_config config;
    config.enable_encryption = FT_FALSE;
    config.enable_authenticated_handshake = FT_FALSE;
    networking_message_transport owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config, io));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_message_transport::initialize",
        "networking_message_transport::", [&]() { (void)owner.initialize(config, io); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-T02
FT_TEST(test_networking_t02_initialize)
{
    networking_message_connection owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_message_connection::initialize",
        "networking_message_connection::", [&]() { (void)owner.initialize(); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-T03
FT_TEST(test_networking_t03_initialize)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_handshake::initialize",
        "networking_handshake::", [&]() { (void)owner.initialize(networking_handshake_role::CLIENT, 7U); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-T04
FT_TEST(test_networking_t04_initialize_directional)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_secure_channel::initialize_directional",
        "networking_secure_channel::", [&]() { (void)owner.initialize_directional(key, key, iv, iv); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-T05
FT_TEST(test_networking_t05_initialize)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    networking_udp_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_udp_datagram_io::initialize",
        "networking_udp_datagram_io::", [&]() { (void)owner.initialize(config); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-T06
FT_TEST(test_networking_t06_initialize)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_simulated_datagram_io::initialize",
        "networking_simulated_datagram_io::", [&]() { (void)owner.initialize(io, config); },
        [&]() { return (transport_state_probe::state(owner) == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}
