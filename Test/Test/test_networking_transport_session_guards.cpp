#include "test_networking_transport_fixture.hpp"

// NET-LH01-U
FT_TEST(test_networking_lh01_u_clear_traffic_secrets)
{
    networking_handshake owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::clear_traffic_secrets",
        "networking_handshake::", [&]() { (void)owner.clear_traffic_secrets(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH01-D
FT_TEST(test_networking_lh01_d_clear_traffic_secrets)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::clear_traffic_secrets",
        "networking_handshake::", [&]() { (void)owner.clear_traffic_secrets(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH02-U
FT_TEST(test_networking_lh02_u_become_server_for_simultaneous_open)
{
    networking_handshake owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::become_server_for_simultaneous_open",
        "networking_handshake::", [&]() { (void)owner.become_server_for_simultaneous_open(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH02-D
FT_TEST(test_networking_lh02_d_become_server_for_simultaneous_open)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::become_server_for_simultaneous_open",
        "networking_handshake::", [&]() { (void)owner.become_server_for_simultaneous_open(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH03-U
FT_TEST(test_networking_lh03_u_get_local_hello)
{
    networking_handshake owner;
    ft_vector<uint8_t> hello;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.push_back(81U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::get_local_hello",
        "networking_handshake::", [&]() { (void)owner.get_local_hello(hello); },
        [&]() { return (hello.size() == 1U && hello[0] == 81U); }));
    return (1);
}

// NET-LH03-D
FT_TEST(test_networking_lh03_d_get_local_hello)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> hello;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.push_back(81U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::get_local_hello",
        "networking_handshake::", [&]() { (void)owner.get_local_hello(hello); },
        [&]() { return (hello.size() == 1U && hello[0] == 81U); }));
    return (1);
}

// NET-LH04-U
FT_TEST(test_networking_lh04_u_accept_peer_hello)
{
    networking_handshake owner;
    ft_vector<uint8_t> hello;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.initialize());
    networking_handshake peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(hello));
    FT_ASSERT(hello.size() > 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::accept_peer_hello",
        "networking_handshake::", [&]() { (void)owner.accept_peer_hello(hello.begin(), hello.size()); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH04-D
FT_TEST(test_networking_lh04_d_accept_peer_hello)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> hello;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hello.initialize());
    networking_handshake peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(networking_handshake_role::SERVER, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_local_hello(hello));
    FT_ASSERT(hello.size() > 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::accept_peer_hello",
        "networking_handshake::", [&]() { (void)owner.accept_peer_hello(hello.begin(), hello.size()); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH05-U
FT_TEST(test_networking_lh05_u_derive_keys)
{
    networking_handshake owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::derive_keys",
        "networking_handshake::", [&]() { (void)owner.derive_keys(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH05-D
FT_TEST(test_networking_lh05_d_derive_keys)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::derive_keys",
        "networking_handshake::", [&]() { (void)owner.derive_keys(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LH06-U
FT_TEST(test_networking_lh06_u_create_finished)
{
    networking_handshake owner;
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::create_finished",
        "networking_handshake::", [&]() { (void)owner.create_finished(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH06-D
FT_TEST(test_networking_lh06_d_create_finished)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::create_finished",
        "networking_handshake::", [&]() { (void)owner.create_finished(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH07-U
FT_TEST(test_networking_lh07_u_verify_finished)
{
    networking_handshake owner;
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::verify_finished",
        "networking_handshake::", [&]() { (void)owner.verify_finished(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH07-D
FT_TEST(test_networking_lh07_d_verify_finished)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::verify_finished",
        "networking_handshake::", [&]() { (void)owner.verify_finished(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH08-U
FT_TEST(test_networking_lh08_u_get_traffic_keys)
{
    networking_handshake owner;
    uint8_t bytes[32] = {81U};
    uint8_t receive[32] = {82U};
    uint8_t send_iv[12] = {83U};
    uint8_t receive_iv[12] = {84U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::get_traffic_keys",
        "networking_handshake::", [&]() { (void)owner.get_traffic_keys(bytes, receive, send_iv, receive_iv); },
        [&]() { return (bytes[0] == 81U && receive[0] == 82U && send_iv[0] == 83U && receive_iv[0] == 84U); }));
    return (1);
}

// NET-LH08-D
FT_TEST(test_networking_lh08_d_get_traffic_keys)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t bytes[32] = {81U};
    uint8_t receive[32] = {82U};
    uint8_t send_iv[12] = {83U};
    uint8_t receive_iv[12] = {84U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::get_traffic_keys",
        "networking_handshake::", [&]() { (void)owner.get_traffic_keys(bytes, receive, send_iv, receive_iv); },
        [&]() { return (bytes[0] == 81U && receive[0] == 82U && send_iv[0] == 83U && receive_iv[0] == 84U); }));
    return (1);
}

// NET-LH09-U
FT_TEST(test_networking_lh09_u_set_retry_cookie)
{
    networking_handshake owner;
    uint8_t bytes[40] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::set_retry_cookie",
        "networking_handshake::", [&]() { (void)owner.set_retry_cookie(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH09-D
FT_TEST(test_networking_lh09_d_set_retry_cookie)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t bytes[40] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::set_retry_cookie",
        "networking_handshake::", [&]() { (void)owner.set_retry_cookie(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH10-U
FT_TEST(test_networking_lh10_u_get_peer_public_key)
{
    networking_handshake owner;
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_handshake::get_peer_public_key",
        "networking_handshake::", [&]() { (void)owner.get_peer_public_key(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LH10-D
FT_TEST(test_networking_lh10_d_get_peer_public_key)
{
    networking_handshake owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(networking_handshake_role::CLIENT, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t bytes[32] = {81U};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_handshake::get_peer_public_key",
        "networking_handshake::", [&]() { (void)owner.get_peer_public_key(bytes); },
        [&]() { return (bytes[0] == 81U); }));
    return (1);
}

// NET-LS01-U
FT_TEST(test_networking_ls01_u_update_key_epoch)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::update_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS01-D
FT_TEST(test_networking_ls01_d_update_key_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::update_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS02-U
FT_TEST(test_networking_ls02_u_update_send_key_epoch)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::update_send_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_send_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS02-D
FT_TEST(test_networking_ls02_d_update_send_key_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::update_send_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_send_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS03-U
FT_TEST(test_networking_ls03_u_update_receive_key_epoch)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::update_receive_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_receive_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS03-D
FT_TEST(test_networking_ls03_d_update_receive_key_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::update_receive_key_epoch",
        "networking_secure_channel::", [&]() { (void)owner.update_receive_key_epoch(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS04-U
FT_TEST(test_networking_ls04_u_clear_previous_receive_key)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::clear_previous_receive_key",
        "networking_secure_channel::", [&]() { (void)owner.clear_previous_receive_key(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS04-D
FT_TEST(test_networking_ls04_d_clear_previous_receive_key)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::clear_previous_receive_key",
        "networking_secure_channel::", [&]() { (void)owner.clear_previous_receive_key(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS05-U
FT_TEST(test_networking_ls05_u_seal)
{
    networking_secure_channel owner;
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    uint8_t test_octet = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::seal",
        "networking_secure_channel::", [&]() { (void)owner.seal(1U, ft_nullptr, 0U, &test_octet, 1U, out, tag); },
        [&]() { return (out.size() == 1U && out[0] == 73U && tag[0] == 81U); }));
    return (1);
}

// NET-LS05-D
FT_TEST(test_networking_ls05_d_seal)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    uint8_t test_octet = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::seal",
        "networking_secure_channel::", [&]() { (void)owner.seal(1U, ft_nullptr, 0U, &test_octet, 1U, out, tag); },
        [&]() { return (out.size() == 1U && out[0] == 73U && tag[0] == 81U); }));
    return (1);
}

// NET-LS06-U
FT_TEST(test_networking_ls06_u_open)
{
    networking_secure_channel owner;
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(key, sizeof(key), iv, sizeof(iv)));
    ft_vector<uint8_t> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT(peer.seal(1U, ft_nullptr, 0U, ft_nullptr, 0U, empty, tag));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::open",
        "networking_secure_channel::", [&]() { (void)owner.open(1U, ft_nullptr, 0U, ft_nullptr, 0U, tag, out); },
        [&]() { return (out.size() == 1U && out[0] == 73U); }));
    return (1);
}

// NET-LS06-D
FT_TEST(test_networking_ls06_d_open)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    networking_secure_channel peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(key, sizeof(key), iv, sizeof(iv)));
    ft_vector<uint8_t> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT(peer.seal(1U, ft_nullptr, 0U, ft_nullptr, 0U, empty, tag));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::open",
        "networking_secure_channel::", [&]() { (void)owner.open(1U, ft_nullptr, 0U, ft_nullptr, 0U, tag, out); },
        [&]() { return (out.size() == 1U && out[0] == 73U); }));
    return (1);
}

// NET-LS07-U
FT_TEST(test_networking_ls07_u_open_at_epoch)
{
    networking_secure_channel owner;
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(key, sizeof(key), iv, sizeof(iv)));
    ft_vector<uint8_t> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT(peer.seal(1U, ft_nullptr, 0U, ft_nullptr, 0U, empty, tag));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::open_at_epoch",
        "networking_secure_channel::", [&]() { (void)owner.open_at_epoch(1U, 0U, ft_nullptr, 0U, ft_nullptr, 0U, tag, out); },
        [&]() { return (out.size() == 1U && out[0] == 73U); }));
    return (1);
}

// NET-LS07-D
FT_TEST(test_networking_ls07_d_open_at_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(73U));
    uint8_t tag[16] = {81U};
    networking_secure_channel peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(key, sizeof(key), iv, sizeof(iv)));
    ft_vector<uint8_t> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT(peer.seal(1U, ft_nullptr, 0U, ft_nullptr, 0U, empty, tag));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::open_at_epoch",
        "networking_secure_channel::", [&]() { (void)owner.open_at_epoch(1U, 0U, ft_nullptr, 0U, ft_nullptr, 0U, tag, out); },
        [&]() { return (out.size() == 1U && out[0] == 73U); }));
    return (1);
}

// NET-LS08-U
FT_TEST(test_networking_ls08_u_commit_received_packet)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::commit_received_packet",
        "networking_secure_channel::", [&]() { (void)owner.commit_received_packet(1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS08-D
FT_TEST(test_networking_ls08_d_commit_received_packet)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::commit_received_packet",
        "networking_secure_channel::", [&]() { (void)owner.commit_received_packet(1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS09-U
FT_TEST(test_networking_ls09_u_has_receive_epoch)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::has_receive_epoch",
        "networking_secure_channel::", [&]() { (void)owner.has_receive_epoch(0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS09-D
FT_TEST(test_networking_ls09_d_has_receive_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::has_receive_epoch",
        "networking_secure_channel::", [&]() { (void)owner.has_receive_epoch(0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS10-U
FT_TEST(test_networking_ls10_u_is_replay)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::is_replay",
        "networking_secure_channel::", [&]() { (void)owner.is_replay(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS10-D
FT_TEST(test_networking_ls10_d_is_replay)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::is_replay",
        "networking_secure_channel::", [&]() { (void)owner.is_replay(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS11-U
FT_TEST(test_networking_ls11_u_is_replay_at_epoch)
{
    networking_secure_channel owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_secure_channel::is_replay_at_epoch",
        "networking_secure_channel::", [&]() { (void)owner.is_replay_at_epoch(1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-LS11-D
FT_TEST(test_networking_ls11_d_is_replay_at_epoch)
{
    uint8_t key[32] = {1U};
    uint8_t iv[12] = {2U};
    networking_secure_channel owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, sizeof(key), iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_secure_channel::is_replay_at_epoch",
        "networking_secure_channel::", [&]() { (void)owner.is_replay_at_epoch(1U, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}
