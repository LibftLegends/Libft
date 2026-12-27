#include "test_networking_nat_fixture.hpp"

// NET-NO01
FT_TEST(test_networking_nat_failed_gather_releases_staging)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    const auto baseline = heap.control.allocation_slots;
    mock.result = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.gather_candidates(mock));
    FT_ASSERT_EQ(3U, mock.calls);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT(mock.intact(owner));
    return (1);
}

// NET-NO02
FT_TEST(test_networking_nat_failed_relay_open_preserves_pair)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.mark_direct_path_lost(2U));
    mock.result = FT_ERR_SOCKET_CONNECT_FAILED;
    FT_ASSERT_EQ(FT_ERR_SOCKET_CONNECT_FAILED, owner.fallback_to_relay(60U, mock));
    FT_ASSERT_EQ(3U, mock.calls);
    FT_ASSERT(!owner.using_relay());
    FT_ASSERT(nat_state_probe::retained(owner, mock.local, mock.remote));
    return (1);
}

// NET-NO03
FT_TEST(test_networking_nat_keepalive_retry)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    mock.result = FT_ERR_SOCKET_SEND_FAILED;
    FT_ASSERT_EQ(FT_ERR_SOCKET_SEND_FAILED, owner.send_keepalive(mock));
    FT_ASSERT(mock.intact(owner));
    mock.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_keepalive(mock));
    FT_ASSERT_EQ(4U, mock.calls);
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NO04
FT_TEST(test_networking_nat_relay_send_retry)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    uint8_t test_octet = 81U;
    mock.result = FT_ERR_SOCKET_SEND_FAILED;
    FT_ASSERT_EQ(FT_ERR_SOCKET_SEND_FAILED, owner.send_datagram(mock.local.endpoint, &test_octet, 1U));
    FT_ASSERT_EQ(0U, mock.closes);
    mock.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(mock.local.endpoint, &test_octet, 1U));
    FT_ASSERT_EQ(2U, mock.calls);
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NO05
FT_TEST(test_networking_nat_relay_receive_error_outputs)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    uint8_t test_octet = 81U;
    auto from = mock.remote.endpoint;
    ft_size_t count = 99U;
    mock.result = FT_ERR_SOCKET_RECEIVE_FAILED;
    FT_ASSERT_EQ(FT_ERR_SOCKET_RECEIVE_FAILED, owner.receive_datagram(from, &test_octet, 1U, &count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(mock.remote.endpoint.length, from.length);
    FT_ASSERT_EQ(0, std::memcmp(&from.address, &mock.remote.endpoint.address, from.length));
    return (1);
}

// NET-NO06
FT_TEST(test_networking_nat_relay_close_failure_once)
{
    nat_recorder mock;
    {
        networking_nat_relay_datagram_io owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
        mock.result = FT_ERR_INTERNAL;
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(1U, mock.closes);
    return (1);
}

// NET-NO07
FT_TEST(test_networking_nat_probe_batch_resumes_failed_pair)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket input;
    FT_ASSERT(mock.populate(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    uint16_t port = 3000U;
    while (port < 3003U)
    {
        nat_recorder::endpoint(mock.local.endpoint, port);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_local_candidate(mock.local));
        ++port;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_peer_ticket(input, 0U, mock));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin(1U, mock));
    mock.fail_on = 3U;
    uint32_t sent = 99U;
    FT_ASSERT_EQ(FT_ERR_SOCKET_SEND_FAILED, owner.probe_batch(3U, 0U, 2U, mock, sent));
    FT_ASSERT_EQ(1U, sent);
    const auto failed = mock.last;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.probe_batch(4U, 0U, 1U, mock, sent));
    FT_ASSERT_EQ(1U, sent);
    FT_ASSERT_EQ(4U, mock.probes);
    FT_ASSERT_EQ(0, std::memcmp(&failed.address, &mock.last.address, failed.length));
    return (1);
}
