#include "test_networking_nat_fixture.hpp"

// NET-NR01-U
FT_TEST(test_networking_nat_r01_add_local_candidate_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::add_local_candidate",
        "networking_nat_traversal::add_local_candidate", [&]() { (void)owner.add_local_candidate(mock.local); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR01-D
FT_TEST(test_networking_nat_r01_add_local_candidate_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::add_local_candidate",
        "networking_nat_traversal::add_local_candidate", [&]() { (void)owner.add_local_candidate(mock.local); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR02-U
FT_TEST(test_networking_nat_r02_gather_candidates_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::gather_candidates",
        "networking_nat_traversal::gather_candidates", [&]() { (void)owner.gather_candidates(mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR02-D
FT_TEST(test_networking_nat_r02_gather_candidates_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::gather_candidates",
        "networking_nat_traversal::gather_candidates", [&]() { (void)owner.gather_candidates(mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR03-U
FT_TEST(test_networking_nat_r03_set_peer_ticket_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket ticket;
    FT_ASSERT(mock.populate(ticket));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(ticket, 1U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR03-D
FT_TEST(test_networking_nat_r03_set_peer_ticket_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_nat_peer_ticket ticket;
    FT_ASSERT(mock.populate(ticket));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(ticket, 1U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR04-U
FT_TEST(test_networking_nat_r04_set_peer_ticket_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket ticket;
    FT_ASSERT(mock.populate(ticket));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(ticket, 1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR04-D
FT_TEST(test_networking_nat_r04_set_peer_ticket_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    networking_nat_peer_ticket ticket;
    FT_ASSERT(mock.populate(ticket));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(ticket, 1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR05-U
FT_TEST(test_networking_nat_r05_begin_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::begin",
        "networking_nat_traversal::begin", [&]() { (void)owner.begin(1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR05-D
FT_TEST(test_networking_nat_r05_begin_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::begin",
        "networking_nat_traversal::begin", [&]() { (void)owner.begin(1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR06-U
FT_TEST(test_networking_nat_r06_probe_next_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::probe_next",
        "networking_nat_traversal::probe_next", [&]() { (void)owner.probe_next(5U, 1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR06-D
FT_TEST(test_networking_nat_r06_probe_next_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::probe_next",
        "networking_nat_traversal::probe_next", [&]() { (void)owner.probe_next(5U, 1U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR07-U
FT_TEST(test_networking_nat_r07_probe_batch_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    uint32_t sent = 99U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::probe_batch",
        "networking_nat_traversal::probe_batch", [&]() { (void)owner.probe_batch(5U, 1U, 2U, mock, sent); },
        [&]() { return (mock.calls == 0U && sent == 99U); }));
    return (1);
}

// NET-NR07-D
FT_TEST(test_networking_nat_r07_probe_batch_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t sent = 99U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::probe_batch",
        "networking_nat_traversal::probe_batch", [&]() { (void)owner.probe_batch(5U, 1U, 2U, mock, sent); },
        [&]() { return (mock.calls == 0U && sent == 99U); }));
    return (1);
}

// NET-NR08-U
FT_TEST(test_networking_nat_r08_fallback_to_relay_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::fallback_to_relay",
        "networking_nat_traversal::fallback_to_relay", [&]() { (void)owner.fallback_to_relay(60U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR08-D
FT_TEST(test_networking_nat_r08_fallback_to_relay_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::fallback_to_relay",
        "networking_nat_traversal::fallback_to_relay", [&]() { (void)owner.fallback_to_relay(60U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR09-U
FT_TEST(test_networking_nat_r09_mark_direct_path_lost_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::mark_direct_path_lost",
        "networking_nat_traversal::mark_direct_path_lost", [&]() { (void)owner.mark_direct_path_lost(2U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR09-D
FT_TEST(test_networking_nat_r09_mark_direct_path_lost_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::mark_direct_path_lost",
        "networking_nat_traversal::mark_direct_path_lost", [&]() { (void)owner.mark_direct_path_lost(2U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR10-U
FT_TEST(test_networking_nat_r10_mark_relay_path_lost_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::mark_relay_path_lost",
        "networking_nat_traversal::mark_relay_path_lost", [&]() { (void)owner.mark_relay_path_lost(2U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR10-D
FT_TEST(test_networking_nat_r10_mark_relay_path_lost_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::mark_relay_path_lost",
        "networking_nat_traversal::mark_relay_path_lost", [&]() { (void)owner.mark_relay_path_lost(2U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR11-U
FT_TEST(test_networking_nat_r11_send_keepalive_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::send_keepalive",
        "networking_nat_traversal::send_keepalive", [&]() { (void)owner.send_keepalive(mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR11-D
FT_TEST(test_networking_nat_r11_send_keepalive_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::send_keepalive",
        "networking_nat_traversal::send_keepalive", [&]() { (void)owner.send_keepalive(mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR12-U
FT_TEST(test_networking_nat_r12_mark_probe_success_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::mark_probe_success",
        "networking_nat_traversal::mark_probe_success", [&]() { (void)owner.mark_probe_success(mock.local.endpoint, mock.remote.endpoint, 21U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR12-D
FT_TEST(test_networking_nat_r12_mark_probe_success_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::mark_probe_success",
        "networking_nat_traversal::mark_probe_success", [&]() { (void)owner.mark_probe_success(mock.local.endpoint, mock.remote.endpoint, 21U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR13-U
FT_TEST(test_networking_nat_r13_get_selected_pair_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::get_selected_pair",
        "networking_nat_traversal::get_selected_pair", [&]() { (void)owner.get_selected_pair(mock.local, mock.remote); },
        [&]() { return (mock.calls == 0U && mock.local.priority == 100U && mock.remote.priority == 200U); }));
    return (1);
}

// NET-NR13-D
FT_TEST(test_networking_nat_r13_get_selected_pair_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::get_selected_pair",
        "networking_nat_traversal::get_selected_pair", [&]() { (void)owner.get_selected_pair(mock.local, mock.remote); },
        [&]() { return (mock.calls == 0U && mock.local.priority == 100U && mock.remote.priority == 200U); }));
    return (1);
}

// NET-NR14-U
FT_TEST(test_networking_nat_r14_needs_relay_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::needs_relay",
        "networking_nat_traversal::needs_relay", [&]() { (void)owner.needs_relay(71U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR14-D
FT_TEST(test_networking_nat_r14_needs_relay_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::needs_relay",
        "networking_nat_traversal::needs_relay", [&]() { (void)owner.needs_relay(71U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR15-U
FT_TEST(test_networking_nat_r15_has_direct_path_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::has_direct_path",
        "networking_nat_traversal::has_direct_path", [&]() { (void)owner.has_direct_path(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR15-D
FT_TEST(test_networking_nat_r15_has_direct_path_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::has_direct_path",
        "networking_nat_traversal::has_direct_path", [&]() { (void)owner.has_direct_path(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR16-U
FT_TEST(test_networking_nat_r16_using_relay_uninitialised)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::using_relay",
        "networking_nat_traversal::using_relay", [&]() { (void)owner.using_relay(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NR16-D
FT_TEST(test_networking_nat_r16_using_relay_destroyed)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::using_relay",
        "networking_nat_traversal::using_relay", [&]() { (void)owner.using_relay(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NA01-U
FT_TEST(test_networking_nat_a01_send_datagram_uninitialised)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    uint8_t test_octet = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_relay_datagram_io::send_datagram",
        "networking_nat_relay_datagram_io::send_datagram", [&]() { (void)owner.send_datagram(mock.remote.endpoint, &test_octet, 1U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NA01-D
FT_TEST(test_networking_nat_a01_send_datagram_destroyed)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t test_octet = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_relay_datagram_io::send_datagram",
        "networking_nat_relay_datagram_io::send_datagram", [&]() { (void)owner.send_datagram(mock.remote.endpoint, &test_octet, 1U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NA02-U
FT_TEST(test_networking_nat_a02_receive_datagram_uninitialised)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    uint8_t test_octet = 17U;
    ft_size_t size = 29U;
    const auto before = mock.local.endpoint;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_relay_datagram_io::receive_datagram",
        "networking_nat_relay_datagram_io::receive_datagram", [&]() { (void)owner.receive_datagram(mock.local.endpoint, &test_octet, 1U, &size); },
        [&]() { return (mock.calls == 0U && size == 29U && test_octet == 17U
            && std::memcmp(&before.address, &mock.local.endpoint.address, before.length) == 0); }));
    return (1);
}

// NET-NA02-D
FT_TEST(test_networking_nat_a02_receive_datagram_destroyed)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t test_octet = 17U;
    ft_size_t size = 29U;
    const auto before = mock.local.endpoint;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_relay_datagram_io::receive_datagram",
        "networking_nat_relay_datagram_io::receive_datagram", [&]() { (void)owner.receive_datagram(mock.local.endpoint, &test_octet, 1U, &size); },
        [&]() { return (mock.calls == 0U && size == 29U && test_octet == 17U
            && std::memcmp(&before.address, &mock.local.endpoint.address, before.length) == 0); }));
    return (1);
}

// NET-NA03-U
FT_TEST(test_networking_nat_a03_now_milliseconds_uninitialised)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_relay_datagram_io::now_milliseconds",
        "networking_nat_relay_datagram_io::now_milliseconds", [&]() { (void)owner.now_milliseconds(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NA03-D
FT_TEST(test_networking_nat_a03_now_milliseconds_destroyed)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_relay_datagram_io::now_milliseconds",
        "networking_nat_relay_datagram_io::now_milliseconds", [&]() { (void)owner.now_milliseconds(); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}
